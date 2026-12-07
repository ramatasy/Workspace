#include "HabitManager.h"

void HabitManager::addHabit(const Habit& h)
{
    habits.push_back(h);
    emit habitsChanged();
}

const std::vector<Habit>& HabitManager::getHabits() const
{
    return habits;
}

void HabitManager::updateHabitStatus(int index, QDate date, bool completedStatus)
{
    if (index >= 0 && index < habits.size())
    {
        habits[index].setCompleted(date, completedStatus);
        emit habitsChanged();
    }
}

int HabitManager::countCompletedWeek() const
{
    int habitsCompleted = 0;
    QDate today = QDate::currentDate();
    QDate monday = today.addDays(1- today.dayOfWeek());

    for (int m = 0; m < habits.size(); ++m)
    {
        
        for (int i = 0; i < 7; ++i)
        {
            QDate date = monday.addDays(i);
            if (habits[m].isCompleted(date))
            {
                habitsCompleted++;
            }
        }
    }

    return habitsCompleted;
}

int HabitManager::countTotalHabit() const
{
    int totalHabits = 0;
    int count = 0;

    for (int i = 0; i < habits.size(); ++i)
    {
        count++;
    }

    totalHabits = count * 7;
    return totalHabits;
}

int HabitManager::countCompletedToday() const
{
    int count = 0;
    QDate today = QDate::currentDate();
    for (int i = 0; i < habits.size(); ++i)
    {
        if (habits[i].isCompleted(today))
        {
            count++;
        }
    }
    return count;
}

void HabitManager::updateHabit(int index, const QString& newName)
{
    if (index >= 0 && index < habits.size())
    {
        habits[index].setName(newName);
        emit habitsChanged();
    }
}

bool HabitManager::deleteHabit(int index)
{
    if (index >= 0 && index < habits.size())
    {
        habits.erase(habits.begin() + index);
        emit habitsChanged();
        return true;
    }

    return false;
}