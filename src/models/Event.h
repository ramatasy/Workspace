#pragma once
#include <QString>
#include <QDate>
#include <QTime>

class Event 
{
    private:
    QString title;
    QDate date;
    QTime startTime;
    QTime endTime;
    QString description;

    public:
    Event(QString title, QDate date, QTime startTime, QTime endTime, QString description);
    QString getTitle() const;
    QDate getDate() const;
    QTime getStartTime() const;
    QTime getEndTime() const;
    QString getDescription() const;
  

};