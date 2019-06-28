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
    records.push_back(Record("J.R.R. Martin", "A Game of Thrones", "1996"));
    records.push_back(Record("J.R.R. Tolkien", "Hobbit", "1937"));
    records.push_back(Record("J.R.R. Martin", "A Game of Thrones", "1996"));
    records.push_back(Record("J.R.R. Tolkien", "Hobbit", "1937"));
    records.push_back(Record("J.R.R. Martin", "A Game of Thrones", "1996"));
    records.push_back(Record("J.R.R. Tolkien", "Hobbit", "1937"));
    records.push_back(Record("J.R.R. Martin", "A Game of Thrones", "1996"));
    records.push_back(Record("J.R.R. Tolkien", "Hobbit", "1937"));
    records.push_back(Record("J.R.R. Martin", "A Game of Thrones", "1996"));
    records.push_back(Record("J.R.R. Tolkien", "Hobbit", "1937"));
    records.push_back(Record("J.R.R. Martin", "A Game of Thrones", "1996"));
    records.push_back(Record("J.R.R. Tolkien", "Hobbit", "1937"));
    records.push_back(Record("J.R.R. Martin", "A Game of Thrones", "1996"));
    records.push_back(Record("J.R.R. Tolkien", "Hobbit", "1937"));
    records.push_back(Record("J.R.R. Martin", "A Game of Thrones", "1996"));
    records.push_back(Record("J.R.R. Tolkien", "Hobbit", "1937"));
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
        records.push_back(Record(elements[3*i], elements[3*i+1], elements[3*i+2]));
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
        out << record.getAuthor() << ";" << record.getTitle() << ";" << record.getYear() << ";";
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
    out << record.getAuthor() << ";" << record.getTitle() << ";" << record.getYear() << ";";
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

