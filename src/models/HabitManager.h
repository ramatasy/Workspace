#pragma once
#include <QObject>
#include <vector>
#include <QDate>
#include "Habit.h"

class HabitManager : public QObject 
{
    Q_OBJECT
    signals:
    void habitsChanged();

    private:
    std::vector<Habit> habits;

    public:
    void addHabit(const Habit& h);
    const std::vector<Habit>& getHabits() const;
    void updateHabitStatus(int index, QDate date, bool completedStatus);
    int countCompletedWeek() const;
    int countTotalHabit() const;
    int countCompletedToday() const;
    void updateHabit(int index, const QString& newName);
    bool deleteHabit(int index);
};