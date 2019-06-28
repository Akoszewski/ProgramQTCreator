#ifndef RECORD_H
#define RECORD_H

#include <QString>

class Record
{
public:
    Record();
    Record(const QString& author, const QString& title, const QString& year);
    QString getAuthor() const;
    QString getTitle() const;
    QString getYear() const;
    bool operator==(const Record& record) const;
private:
    QString author;
    QString title;
    QString year;
};

#endif // RECORD_H
