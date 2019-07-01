#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QModelIndexList>
#include "tablemodel.h"
#include "record.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

private slots:
    void on_add_button_clicked();

    void on_edit_button_clicked();

    void on_delete_button_clicked();

    void on_calcButton_clicked();

    void on_export_button_clicked();

    void drawLineChartCost();

    void drawLineChartConsumption();

    void drawPieChartCost();

    void drawPieChartConsumption();

    void drawBarChartCost();

    void drawBarChartConsumption();

private:
    QVector<Record> getSelectedRecords(QModelIndexList selectedRows) const;
    Ui::MainWindow *ui;
    TableModel* tableModel;
    int chartSizeX;
    int chartSizeY;
};

#endif // MAINWINDOW_H
