#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "tablemodel.h"
#include "inputdialog.h"
#include "serializer.h"
#include <QMessageBox>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    tableModel(new TableModel)
{
    ui->setupUi(this);
    ui->tableView->setModel(tableModel);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableView->verticalHeader()->setVisible(false);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->doubleSpinBox->setValue(Serializer::get().kosztPaliwa);
    tableModel->refresh();
}

MainWindow::~MainWindow()
{
    delete ui;
}

QVector<Record> MainWindow::getSelectedRecords(QModelIndexList selectedRows) const
{
    QVector<Record> records;
    for(QModelIndex row : selectedRows)
    {
        records.append(Record(row.siblingAtColumn(0).data().toString(),
                              row.siblingAtColumn(1).data().toString(),
                              row.siblingAtColumn(2).data().toString(),
                              row.siblingAtColumn(3).data().toInt(),
                              row.siblingAtColumn(4).data().toDouble(),
                              row.siblingAtColumn(5).data().toDouble(),
                              row.siblingAtColumn(6).data().toInt(),
                              row.siblingAtColumn(7).data().toString(),
                              row.siblingAtColumn(8).data().toString()));
    }
    return records;
}

void MainWindow::on_add_button_clicked()
{
      InputDialog* dialog = new InputDialog(tr("Adding"));
      dialog->show();
      if(dialog->exec() == QDialog::Accepted) {
          QStringList formData = dialog->getFormData();
          ui->tableView->model()->insertRows(Serializer::get().getRecords().length(), 1, QModelIndex());
          Serializer::get().addRecord(Record(formData[0], formData[1], formData[2],
                                        formData[3].toInt(), formData[4].toDouble(), formData[5].toDouble(),
                                        formData[6].toInt(), formData[7], formData[8]));
      }
}

void MainWindow::on_edit_button_clicked()
{
    QItemSelectionModel* select = ui->tableView->selectionModel();
    if (!select->hasSelection()) {
        QMessageBox::information(nullptr, QObject::tr("Error"), QObject::tr("No row selected"));
        return;
    } else if (select->selectedRows().length() > 1) {
        QMessageBox::information(nullptr, QObject::tr("Error"), QObject::tr("More than one row selected"));
        return;
    }
    QVector<Record> selectedRecords = getSelectedRecords(select->selectedRows());

    InputDialog* dialog = new InputDialog(tr("Editing"));
    dialog->setFormData(selectedRecords[0]);
    dialog->show();
    if(dialog->exec() == QDialog::Accepted) {
        QStringList formData = dialog->getFormData();
        Serializer::get().replaceRecord(selectedRecords[0], Record(formData[0], formData[1], formData[2],
                formData[3].toInt(), formData[4].toDouble(), formData[5].toDouble(),
                formData[6].toInt(), formData[7], formData[8]));
    }
}

void MainWindow::on_delete_button_clicked()
{
    QItemSelectionModel* select = ui->tableView->selectionModel();
    if (!select->hasSelection()) {
        QMessageBox::information(nullptr, QObject::tr("Error"), QObject::tr("No row selected"));
        return;
    }
    QVector<Record> selectedRecords = getSelectedRecords(select->selectedRows());
    Serializer::get().deleteRecords(selectedRecords);
    for (auto row : select->selectedRows())
    {
        ui->tableView->model()->removeRow(row.row());
    }
}

void MainWindow::on_calcButton_clicked()
{
    Serializer::get().updateCosts(ui->doubleSpinBox->value());
    tableModel->refresh();
}

void MainWindow::on_export_button_clicked()
{
    Serializer::get().exportRecords();
}
