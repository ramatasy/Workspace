#include "Event.h"

Event::Event(QString title, QDate date, QTime startTime, QTime endTime, QString description) : title(title), date(date), startTime(startTime), endTime(endTime), description(description)
{

}

QString Event::getTitle() const
{
    return title;
}

QDate Event::getDate() const
{
    return date;
}

QTime Event::getStartTime() const
{
    return startTime;
}

QTime Event::getEndTime() const
{
    return endTime;
}

QString Event::getDescription() const
{
    return description;
}