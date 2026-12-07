#include "TaskManager.h"

void TaskManager::addTask(const Task &task)
{
    tasks.push_back(task);
    emit tasksChanged();
}

const std::vector<Task>& TaskManager::getTask() const
{
    return tasks;
}

bool TaskManager::deleteTask(int index)
{
    if (index >=0 && index < tasks.size())
    {
        tasks.erase(tasks.begin()+index);
        emit tasksChanged();
        return true;
    }

    else
    {
        return false;
    }
}

void TaskManager::updateTaskStatus(int index, bool status)
{
    if (index >= 0 && index < tasks.size())
    {
        tasks[index].setCompleted(status);
        emit tasksChanged();
    }
}

int TaskManager::countTodaysTasks() const
{
    int count = 0;
    for (int i = 0; i < tasks.size(); ++i)
    {
        if (tasks[i].getDueDate() == QDate::currentDate() && tasks[i].getCompleted() == false)
        {
            count++;
        }
    }
    return count;
}

int TaskManager::countHighPriorityTasks() const
{
    int count = 0;
    for (int i = 0; i < tasks.size(); ++i)
    {
       if (tasks[i].getDueDate()== QDate::currentDate() && tasks[i].getCompleted() == false && tasks[i].getPriority() == "high")
       {
            count++;
       } 
    }
    return count;
}

int TaskManager::countDueDay() const
{
    int count = 0;
    for (int i = 0; i < tasks.size(); ++i)
    {
        if (tasks[i].getDueDate() > QDate::currentDate() && tasks[i].getDueDate() <= QDate::currentDate().addDays(7) && tasks[i].getCompleted() == false)
        {
            count++;
        }
    }
    return count;
}

std::vector<int> TaskManager::getTodaysTaskIndices() const
{
    std::vector<int> indices;
    for (int i = 0; i < tasks.size(); ++i)
    {
        if (tasks[i].getCompleted() == false && tasks[i].getDueDate() == QDate::currentDate())
        {
            indices.push_back(i);
        } 
    }

    return indices;
}

int TaskManager::countOverdueTasks() const
{
    int count = 0;
    for (int i = 0; i < tasks.size(); ++i)
    {
        if (tasks[i].getDueDate() < QDate::currentDate() && tasks[i].getCompleted() == false)
        {
            count++;
        }
    }
    return count;
}

int TaskManager::countCompletedToday() const
{
    int count = 0;
    for (int i = 0; i < tasks.size(); ++i)
    {
        if (tasks[i].getCompleted() == true && tasks[i].getCompletedDate() == QDate::currentDate())
        {
            count++;
        }
    }
    return count;
}

int TaskManager::countCompletedWeek() const
{
    int count = 0;
    QDate today = QDate::currentDate();
    QDate weekStart = today.addDays(1- today.dayOfWeek());
    QDate weekEnd = weekStart.addDays(6);

    for (int i = 0; i < tasks.size(); ++i)
    {
        if (tasks[i].getCompleted() == true && tasks[i].getCompletedDate() >= weekStart && tasks[i].getCompletedDate() <= weekEnd)
        {
            count++;
        }
    }
    return count;
}

int TaskManager::countRemainingToday() const
{
    int count = 0;
    for (int i = 0; i < tasks.size(); ++i)
    {
        if (tasks[i].getCompleted() == false && tasks[i].getDueDate() == QDate::currentDate())
        {
            count++;
        }
    }
    return count;
}

int TaskManager::countRemainingWeek() const
{
    int count = 0;
    QDate today = QDate::currentDate();
    QDate weekStart = today.addDays(1- today.dayOfWeek());
    QDate weekEnd = weekStart.addDays(6);

    for (int i = 0; i < tasks.size(); ++i)
    {
        if (tasks[i].getCompleted() == false && tasks[i].getDueDate() >= weekStart && tasks[i].getDueDate() <= weekEnd)
        {
            count++;
        }
    }
    return count;
}

int TaskManager::getTaskCount() const
{
    return tasks.size();
}

void TaskManager::updateTask(int index, const Task& updatedTask)
{
    if (index >= 0 && index < tasks.size())
    {
        tasks[index] = updatedTask;
        emit tasksChanged();
    }
}

void TaskManager::updateTaskProject(int taskIndex, int projectId)
{
    if (taskIndex >= 0 && taskIndex < tasks.size())
    {
        tasks[taskIndex].setProjectId(projectId);
        emit tasksChanged();
    }
}