#include "record.h"

Record::Record(){}

Record::Record(const QString& author, const QString& title, const QString& year)
{
    this->author = author;
    this->title = title;
    this->year = year;
}

QString Record::getAuthor() const
{
    return author;
}

QString Record::getTitle() const
{
    return title;
}

QString Record::getYear() const
{
    return year;
}

bool Record::operator==(const Record& record) const
{
    return (this->author == record.author &&
            this->title == record.title &&
            this->year == record.year);
}
