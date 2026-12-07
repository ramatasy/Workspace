#pragma once
#include <QDate>
#include <QString>
#include <QSet>

class Habit 
{
    private:
    QString name;
    QSet<QDate> completedDates;

    public:
    Habit(QString name);
    QString getName() const;
    bool isCompleted(QDate date) const;
    void setCompleted(QDate date, bool completed);
    const QSet<QDate>& getCompletedDates() const;

    void setName(const QString& newName);
};