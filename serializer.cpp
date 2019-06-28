#include "serializer.h"
#include <QMessageBox>
#include <QTextStream>
#include <QDebug>

Serializer::Serializer()
  : filename("model.csv")
{
    loadRecords();
}

Serializer::Serializer(const Serializer&)
{}

void Serializer::generateDefaultData()
{
    records.push_back(Record("Toyota", "Avensis", "123123", 200, 6, 12313, 1, "Steve", "Wonders"));
    records.push_back(Record("Toyota", "Corolla", "123123", 1223, 6, 3123, 2, "Steve", "Wonders"));
    records.push_back(Record("Tesla", "Model 3", "123123", 12, 6, 323, 3, "Steve", "Wonders"));
    records.push_back(Record("Tesla", "Model X", "121213", 123, 6, 232, 4, "Steve", "Wonders"));
    saveRecords();
}

void Serializer::loadRecords()
{
    QFile file(filename);
    if(!file.open(QIODevice::ReadOnly)) {
        generateDefaultData();
        return;
    }
    QString content = file.readAll();
    QStringList elements = content.split(';');
    for (int i = 0; i < elements.size()/3; i++)
    {
        records.push_back(Record(elements[3*i], elements[3*i+1], elements[3*i+2],
                elements[3*i+3].toInt(), elements[3*i+4].toDouble(), elements[3*i+5].toDouble(),
                elements[3*i+6].toInt(), elements[3*i+7], elements[3*i+8]));
    }
}

void Serializer::saveRecords()
{
    QFile file(filename);
    if(!file.open(QIODevice::WriteOnly)) {
        QMessageBox::information(nullptr, QObject::tr("Error"), QObject::tr("Could not create file"));
    }
    QTextStream out(&file);
    for(auto record : records)
    {
        out << record.marka << ";" << record.model << ";" << record.nrRej << ";"
            << record.dystans << ";" << record.spalanie << ";" << record.koszt << ";"
            << record.idKierowcy << ";" << record.imie << ";" << record.nazwisko;
    }
    file.close();
}

QVector<Record>& Serializer::getRecords()
{
    return records;
}

void Serializer::addRecord(Record record)
{
    records.append(record);
    QFile file(filename);
    if (!file.open(QIODevice::Append)) {
        QMessageBox::information(nullptr, QObject::tr("Error"), QObject::tr("Could not open file"));
    };
    QTextStream out(&file);
    out << record.marka << ";" << record.model << ";" << record.nrRej << ";"
        << record.dystans << ";" << record.spalanie << ";" << record.koszt << ";"
        << record.idKierowcy << ";" << record.imie << ";" << record.nazwisko;
    file.close();
}

void Serializer::replaceRecord(Record record, Record newRecord)
{
    if (!(record == newRecord)) {
        for (int i = 0; i < records.length(); i++)
        {
            if (record == records[i]) {
                records.replace(i, newRecord);
                break;
            }
        }
        saveRecords();
    }
}

void Serializer::deleteRecords(QVector<Record> recordsToRemove)
{
    for (auto record : recordsToRemove)
    {
        for (int i = 0; i < records.length(); i++)
        {
            if (record == records[i]) {
                records.remove(i);
                break;
            }
        }
    }
    saveRecords();
}

