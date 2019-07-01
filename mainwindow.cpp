#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "tablemodel.h"
#include "inputdialog.h"
#include "serializer.h"
#include <QMessageBox>
#include <QDebug>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QBarSeries>
#include <QtCharts/QPieSeries>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QtCharts/QBarSet>
#include<QMenuBar>

using namespace QtCharts;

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
    tableModel->refresh();  // odswierza żeby wstawiły się wstępnie obliczne koszty

    QMenu* menu = menuBar()->addMenu(tr("Wykres"));
    QAction* actionLiniowy = new QAction(tr("&Liniowy"), this);
    connect(actionLiniowy, SIGNAL(triggered()), this, SLOT(drawLineChart()));
    QAction* actionSlupkowy = new QAction(tr("&Słupkowy"), this);
    connect(actionSlupkowy, SIGNAL(triggered()), this, SLOT(drawBarChart()));
    QAction* actionKolowy = new QAction(tr("&Kołowy"), this);
    connect(actionKolowy, SIGNAL(triggered()), this, SLOT(drawPieChart()));
    menu->addAction(actionLiniowy);
    menu->addAction(actionSlupkowy);
    menu->addAction(actionKolowy);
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
        QMessageBox::information(nullptr, QObject::tr("Error"), QObject::tr("Nie zaznaczono zadnego wiersza"));
        return;
    } else if (select->selectedRows().length() > 1) {
        QMessageBox::information(nullptr, QObject::tr("Error"), QObject::tr("Zaznaczono za duzo wierszy"));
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
        QMessageBox::information(nullptr, QObject::tr("Error"), QObject::tr("Nie zaznaczono zadnego wiersza"));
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

void MainWindow::drawLineChart()
{
    QChart *chart = new QChart();
    QLineSeries* series = new QLineSeries();
    series->append(0, 6);
    series->append(2, 4);
    chart->addSeries(series);
    chart->setTitle("Wykres liniowy");

    QChartView* chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    QMainWindow* window = new QMainWindow();
    window->setCentralWidget(chartView);
    window->resize(420, 300);
    window->show();
}

void MainWindow::drawPieChart()
{
    QChart *chart = new QChart();

    QPieSeries *series = new QPieSeries();
    series->append("Jane", 1);
    series->append("Joe", 2);
    series->append("Andy", 3);
    series->append("Barbara", 4);
    series->append("Axel", 5);

    chart->addSeries(series);
    chart->setTitle("Wykres kolowy");

    QChartView* chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    QMainWindow* window = new QMainWindow();
    window->setCentralWidget(chartView);
    window->resize(420, 300);
    window->show();
}

void MainWindow::drawBarChart()
{
    QChart *chart = new QChart();
    QBarSeries* series = new QBarSeries();
    QStringList categories;
    categories << "Jan" << "Feb" << "Mar" << "Apr" << "May" << "Jun";
    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(categories);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    QBarSet *set0 = new QBarSet("Jane");
    QBarSet *set1 = new QBarSet("John");
    QBarSet *set2 = new QBarSet("Axel");
    QBarSet *set3 = new QBarSet("Mary");
    QBarSet *set4 = new QBarSet("Samantha");

    *set0 << 1 << 2 << 3 << 4 << 5 << 6;
    *set1 << 5 << 0 << 0 << 4 << 0 << 7;
    *set2 << 3 << 5 << 8 << 13 << 8 << 5;
    *set3 << 5 << 6 << 7 << 3 << 4 << 5;
    *set4 << 9 << 7 << 5 << 3 << 1 << 2;

    series->append(set0);
    series->append(set1);
    series->append(set2);
    series->append(set3);
    series->append(set4);

    QValueAxis *axisY = new QValueAxis();
    axisY->setRange(0, 15);
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);
    chart->addSeries(series);
    chart->setTitle("Wykres slupkowy");

    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);

    QChartView* chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    QMainWindow* window = new QMainWindow();
    window->setCentralWidget(chartView);
    window->resize(420, 300);
    window->show();
}
