#include "tablemodel.h"
#include "serializer.h"
#include <QFile>
#include <QMessageBox>
#include <QTextStream>

TableModel::TableModel(QObject *parent)
    : QAbstractTableModel(parent)
{

}

int TableModel::rowCount(const QModelIndex &) const
{
   return Serializer::get().getRecords().length();
}

int TableModel::columnCount(const QModelIndex &) const
{
    return 9;
}

QVariant TableModel::data(const QModelIndex &index, int role) const
{
    if (role == Qt::DisplayRole) {

        switch (index.column()) {
        case 0:
            return Serializer::get().getRecords()[index.row()].marka;
        case 1:
            return Serializer::get().getRecords()[index.row()].model;
        case 2:
            return Serializer::get().getRecords()[index.row()].nrRej;
        case 3:
            return Serializer::get().getRecords()[index.row()].dystans;
        case 4:
            return Serializer::get().getRecords()[index.row()].spalanie;
        case 5:
            return Serializer::get().getRecords()[index.row()].koszt;
        case 6:
            return Serializer::get().getRecords()[index.row()].idKierowcy;
        case 7:
            return Serializer::get().getRecords()[index.row()].imie;
        case 8:
            return Serializer::get().getRecords()[index.row()].nazwisko;
        }
    }

    return QVariant();
}

QVariant TableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
        switch (section) {
        case 0:
            return QString(tr("Marka"));
        case 1:
            return QString(tr("Model"));
        case 2:
            return QString(tr("Numer rejestracyjny"));
        case 3:
            return QString(tr("Dystans"));
        case 4:
            return QString(tr("Spalanie"));
        case 5:
            return QString(tr("Koszt"));
        case 6:
            return QString(tr("ID Kierowcy"));
        case 7:
            return QString(tr("Imię"));
        case 8:
            return QString(tr("Nazwisko"));
        }
    }
    return QVariant();
}

void TableModel::refresh()
{
    beginResetModel();
    endResetModel();
}

bool TableModel::insertRows(int position, int rows, const QModelIndex &parent)
{
    beginInsertRows(parent, position, position + rows - 1);
    endInsertRows();
    return true;
}

bool TableModel::removeRows(int position, int rows, const QModelIndex &parent)
{
    beginRemoveRows(parent, position, position + rows - 1);
    endRemoveRows();
    return true;
}

