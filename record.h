#ifndef RECORD_H
#define RECORD_H

#include <QString>

class Record
{
public:
    Record();
    Record(const QString& marka, const QString& model, const QString& nrRej, int dystans, double spalanie, double koszt,
           int idKierowcy, const QString& imie, const QString& nazwisko);
    bool operator==(const Record& record) const;
    QString marka;
    QString model;
    QString nrRej;
    int dystans;
    double spalanie;
    double koszt;
    int idKierowcy;
    QString imie;
    QString nazwisko;
};

#endif // RECORD_H
