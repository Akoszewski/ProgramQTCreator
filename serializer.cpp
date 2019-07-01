#include "serializer.h"
#include <QMessageBox>
#include <QTextStream>
#include <QDebug>
#include <QStandardPaths>

Serializer::Serializer()
  : filename("model.csv")
  , kosztPaliwa(5)
{
    loadRecords();
}

Serializer::Serializer(const Serializer&)
{}

double Serializer::calculateCost(double spalanie, int dystans)
{
    return (spalanie*dystans)/100*kosztPaliwa;
}

double Serializer::calculateCostPerLiter(double totalCost, double spalanie, int dystans)
{
    return totalCost/((spalanie*dystans)/100);
}


void Serializer::generateDefaultData()
{
    records.push_back(Record("Toyota", "Avensis", "SH72599", 200, 6, 0, 1, "Steve", "Wonders"));
    records.push_back(Record("Toyota", "Corolla", "SH72499", 1223, 6, 0, 2, "Steve", "Smith"));
    records.push_back(Record("Nissan", "Navara", "SH72399", 12, 5, 0, 3, "Andrzej", "Kowalski"));
    records.push_back(Record("Nissan", "Micra", "SH72299", 123, 4, 0, 4, "Jan", "Nowak"));
    records.push_back(Record("Fiat", "Punto", "SH72299", 123, 6, 0, 5, "Sebastian", "Abramski"));
    updateCosts(kosztPaliwa);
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
    for (int i = 0; i < elements.size()/9; i++)
    {
        records.push_back(Record(elements[9*i], elements[9*i+1], elements[9*i+2],
                elements[9*i+3].toInt(), elements[9*i+4].toDouble(), elements[9*i+5].toDouble(),
                elements[9*i+6].toInt(), elements[9*i+7], elements[9*i+8]));
    }
    if (records.size() > 0)
    {
        kosztPaliwa = calculateCostPerLiter(records[0].koszt, records[0].spalanie, records[0].dystans);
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
            << record.idKierowcy << ";" << record.imie << ";" << record.nazwisko << ";";
    }
    file.close();
}

void Serializer::exportRecords()
{
    QString orygExportedName = "samochody";
    QString exportedName = orygExportedName;
    QString path = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "\\" + exportedName + ".csv";
    int counter = 2;
    while (QFile::exists(path))
    {

        exportedName = orygExportedName + QString::number(counter);
        path = path = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "\\" + exportedName + ".csv";
        counter++;
    }
    QFile file(path);
    if(!file.open(QIODevice::WriteOnly)) {
        QMessageBox::information(nullptr, QObject::tr("Error"), QObject::tr("Nie udalo sie utworzyc pliku"));
        return;
    }
    QTextStream out(&file);
    out << "Marka;Model;Numer rejestracyjny;Dystans;Spalanie;Koszt;ID kierowcy;Imie;Nazwisko" << endl;
    for(auto record : records)
    {
        out << record.marka << ";" << record.model << ";" << record.nrRej << ";"
            << record.dystans << ";" << record.spalanie << ";" << record.koszt << ";"
            << record.idKierowcy << ";" << record.imie << ";" << record.nazwisko << ";" << endl;
    }
    file.close();
    QMessageBox::information(nullptr, QObject::tr("Eksportowanie"),
                             QObject::tr(("Dane zostaly wyeksportowane do pliku " + exportedName + ".csv" + " w folderze Dokumenty").toLocal8Bit().data()));
}

QVector<Record>& Serializer::getRecords()
{
    return records;
}

void Serializer::addRecord(Record record)
{
    records.append(record);
    QFile file(filename);
    saveRecords();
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

void Serializer::updateCosts(double costPerLiter)
{
    kosztPaliwa = costPerLiter;
    for (int i = 0; i < records.length(); i++)
    {
        records[i].koszt = calculateCost(records[i].spalanie, records[i].dystans);
    }
    saveRecords();
}
