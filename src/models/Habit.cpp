#include "Habit.h"

Habit::Habit(QString name) : name(name) {}

QString Habit::getName() const
{
    return name;
}

void Habit::setCompleted(QDate date, bool completed)
{
    if (completed == true)
    {
        completedDates.insert(date);
    }

    else
    {
        completedDates.remove(date);
    }
}

bool Habit::isCompleted(QDate date) const
{
    return completedDates.contains(date);
}

const QSet<QDate>& Habit::getCompletedDates() const
{
    return completedDates;
}

void Habit::setName(const QString& newName)
{
    name = newName;
}