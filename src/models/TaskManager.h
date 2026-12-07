#pragma once 
#include "Task.h"
#include <vector>
#include <QObject>


class TaskManager : public QObject
{
    Q_OBJECT
    signals:
    void tasksChanged();

    private: 
    std::vector<Task> tasks;

    public:
    void addTask(const Task &task);
    const std::vector<Task>& getTask() const;
    bool deleteTask(int index);
    void updateTaskStatus(int index, bool status);
    int getTaskCount() const;

    int countTodaysTasks() const;
    int countHighPriorityTasks() const;
    int countDueDay() const;
    int countOverdueTasks() const;

    int countCompletedToday() const;
    int countCompletedWeek() const;
    int countRemainingToday() const;
    int countRemainingWeek() const;

    void updateTask(int index, const Task& updatedTask);

    std::vector<int> getTodaysTaskIndices() const;

    void updateTaskProject(int taskIndex, int projectId);
};