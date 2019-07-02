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
    tableModel(new TableModel),
    chartSizeX(800),
    chartSizeY(600)
{
    ui->setupUi(this);
    ui->tableView->setModel(tableModel);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableView->verticalHeader()->setVisible(false);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->doubleSpinBox->setValue(Serializer::get().kosztPaliwa);
    tableModel->refresh();  // odswierza żeby wstawiły się wstępnie obliczne koszty

    QAction* actionLiniowyKoszt = new QAction(tr("&Liniowy"), this);
    connect(actionLiniowyKoszt, SIGNAL(triggered()), this, SLOT(drawLineChartCost()));
    QAction* actionLiniowySpalanie = new QAction(tr("&Liniowy"), this);
    connect(actionLiniowySpalanie, SIGNAL(triggered()), this, SLOT(drawLineChartConsumption()));
    QAction* actionSlupkowyKoszt = new QAction(tr("&Słupkowy"), this);
    connect(actionSlupkowyKoszt, SIGNAL(triggered()), this, SLOT(drawBarChartCost()));
    QAction* actionSlupkowySpalanie = new QAction(tr("&Słupkowy"), this);
    connect(actionSlupkowySpalanie, SIGNAL(triggered()), this, SLOT(drawBarChartConsumption()));
    QAction* actionKolowyKoszt = new QAction(tr("&Kołowy"), this);
    connect(actionKolowyKoszt, SIGNAL(triggered()), this, SLOT(drawPieChartCost()));
    QAction* actionKolowySpalanie = new QAction(tr("&Kołowy"), this);
    connect(actionKolowySpalanie, SIGNAL(triggered()), this, SLOT(drawPieChartConsumption()));

    QMenu* menuKoszt = menuBar()->addMenu(tr("Wykres kosztu"));
    menuKoszt->addAction(actionLiniowyKoszt);
    menuKoszt->addAction(actionSlupkowyKoszt);
    menuKoszt->addAction(actionKolowyKoszt);

    QMenu* menuSpalanie = menuBar()->addMenu(tr("Wykres spalania"));
    menuSpalanie->addAction(actionLiniowySpalanie);
    menuSpalanie->addAction(actionSlupkowySpalanie);
    menuSpalanie->addAction(actionKolowySpalanie);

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
                                        formData[3].toInt(), formData[4].toDouble(), Serializer::get().calculateCost(formData[4].toDouble(), formData[3].toInt()),
                                        Serializer::get().getRecords().length() + 1, formData[5], formData[6]));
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
        Serializer::get().replaceRecord(selectedRecords[0], Record(Record(formData[0], formData[1], formData[2],
                formData[3].toInt(), formData[4].toDouble(), Serializer::get().calculateCost(formData[4].toDouble(), formData[3].toInt()),
                Serializer::get().getRecords().length() + 1, formData[5], formData[6])));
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
    for (auto row : select->selectedRows())
    {
        ui->tableView->model()->removeRow(row.row());
    }
    Serializer::get().deleteRecords(selectedRecords);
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

void MainWindow::drawLineChartCost()
{
    QChart *chart = new QChart();
    QLineSeries* series = new QLineSeries();
    auto records = Serializer::get().getRecords();
    for (int i = 0; i < Serializer::get().getRecords().length(); ++i)
    {
        series->append(i+1, records[i].koszt);
    }
    chart->addSeries(series);
    chart->setTitle("Wykres liniowy kosztu");
    chart->createDefaultAxes();

    QChartView* chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    QMainWindow* window = new QMainWindow();
    window->setCentralWidget(chartView);
    window->resize(chartSizeX, chartSizeY);
    window->show();
}

void MainWindow::drawLineChartConsumption()
{
    QChart *chart = new QChart();
    QLineSeries* series = new QLineSeries();
    auto records = Serializer::get().getRecords();
    for (int i = 0; i < Serializer::get().getRecords().length(); ++i)
    {
        series->append(i+1, records[i].spalanie);
    }
    chart->addSeries(series);
    chart->setTitle("Wykres liniowy spalania");
    chart->createDefaultAxes();

    QChartView* chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    QMainWindow* window = new QMainWindow();
    window->setCentralWidget(chartView);
    window->resize(chartSizeX, chartSizeY);
    window->show();
}

void MainWindow::drawPieChartCost()
{
    QChart *chart = new QChart();
    QPieSeries *series = new QPieSeries();

    auto records = Serializer::get().getRecords();
    for (int i = 0; i < Serializer::get().getRecords().length(); ++i)
    {
        series->append(records[i].imie + " " + records[i].nazwisko, records[i].koszt);
    }

    chart->addSeries(series);
    chart->setTitle("Wykres kolowy kosztu");

    QChartView* chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    QMainWindow* window = new QMainWindow();
    window->setCentralWidget(chartView);
    window->resize(chartSizeX, chartSizeY);
    window->show();
}

void MainWindow::drawPieChartConsumption()
{
    QChart *chart = new QChart();
    QPieSeries *series = new QPieSeries();

    auto records = Serializer::get().getRecords();
    for (int i = 0; i < Serializer::get().getRecords().length(); ++i)
    {
        series->append(records[i].imie + " " + records[i].nazwisko, records[i].spalanie);
    }

    chart->addSeries(series);
    chart->setTitle("Wykres kolowy spalania");

    QChartView* chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    QMainWindow* window = new QMainWindow();
    window->setCentralWidget(chartView);
    window->resize(chartSizeX, chartSizeY);
    window->show();
}

void MainWindow::drawBarChartCost()
{
    QChart *chart = new QChart();
    QBarSeries* series = new QBarSeries();

    double maxvalue = 0;
    auto records = Serializer::get().getRecords();
    for (int i = 0; i < Serializer::get().getRecords().length(); ++i)
    {
        maxvalue = (records[i].koszt > maxvalue) ? records[i].koszt : maxvalue;
        QBarSet* set = new QBarSet(records[i].imie + " " + records[i].nazwisko);
        *set << records[i].koszt;
        series->append(set);
    }

    QValueAxis *axisY = new QValueAxis();
    axisY->setRange(0, maxvalue);

    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);
    chart->addSeries(series);
    chart->setTitle("Wykres slupkowy kosztu");
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);
    QChartView* chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    QMainWindow* window = new QMainWindow();
    window->setCentralWidget(chartView);
    window->resize(chartSizeX, chartSizeY);
    window->show();
}

void MainWindow::drawBarChartConsumption()
{
    QChart *chart = new QChart();
    QBarSeries* series = new QBarSeries();

    double maxvalue = 0;
    auto records = Serializer::get().getRecords();
    for (int i = 0; i < Serializer::get().getRecords().length(); ++i)
    {
        maxvalue = (records[i].spalanie > maxvalue) ? records[i].spalanie : maxvalue;
        QBarSet* set = new QBarSet(records[i].imie + " " + records[i].nazwisko);
        *set << records[i].spalanie;
        series->append(set);
    }

    QValueAxis *axisY = new QValueAxis();
    axisY->setRange(0, maxvalue);

    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);
    chart->addSeries(series);
    chart->setTitle("Wykres slupkowy spalania");
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);
    QChartView* chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    QMainWindow* window = new QMainWindow();
    window->setCentralWidget(chartView);
    window->resize(chartSizeX, chartSizeY);
    window->show();
}
