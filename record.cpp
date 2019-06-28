#include "record.h"

Record::Record(){}

Record::Record(const QString& marka, const QString& model, const QString& nrRej, int dystans, double spalanie, double koszt,
               int idKierowcy, const QString& imie, const QString& nazwisko)
{
    this->marka = marka;
    this->model = model;
    this->nrRej = nrRej;
    this->dystans = dystans;
    this->spalanie = spalanie;
    this->koszt = koszt;
    this->idKierowcy = idKierowcy;
    this->imie = imie;
    this->nazwisko = nazwisko;
}

bool Record::operator==(const Record& record) const
{
    return (this->idKierowcy == record.idKierowcy);
}
