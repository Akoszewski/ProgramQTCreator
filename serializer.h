#ifndef SERIALIZER_H
#define SERIALIZER_H

#include <QFile>
#include <QVector>
#include "record.h"

class Serializer
{
public:
    static Serializer& get()
    {
        static Serializer serializer;
        return serializer;
    }
    void loadRecords();
    void addRecord(Record record);
    void replaceRecord(Record record, Record newRecord);
    void deleteRecords(QVector<Record> recordsToRemove);
    QVector<Record>& getRecords();
    double kosztPaliwa;
    double calculateCost(double spalanie, int dystans);
    double calculateCostPerLiter(double totalCost, double spalanie, int dystans);
    void updateCosts(double costPerLiter);
    void exportRecords();
private:
    Serializer();
    Serializer(const Serializer&);
    void saveRecords();
    void generateDefaultData();
    QVector<Record> records;
    QString filename;
};

#endif // SERIALIZER_H
