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
    return 3;
}

QVariant TableModel::data(const QModelIndex &index, int role) const
{
    if (role == Qt::DisplayRole) {

        switch (index.column()) {
        case 0:
            return Serializer::get().getRecords()[index.row()].getAuthor();
        case 1:
            return Serializer::get().getRecords()[index.row()].getTitle();
        case 2:
            return Serializer::get().getRecords()[index.row()].getYear();
        }
    }

    return QVariant();
}

QVariant TableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
        switch (section) {
        case 0:
            return QString(tr("Author"));
        case 1:
            return QString(tr("Title"));
        case 2:
            return QString(tr("Year"));
        }
    }
    return QVariant();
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

