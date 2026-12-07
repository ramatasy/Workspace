#include "Task.h"



Task::Task(QString title, QString category, QString priority, QDate dueDate, bool completed, QDate completedDate) : title(title), category(category), priority(priority), dueDate(dueDate), completed(completed), completedDate(completedDate){}

QString Task::getTitle() const
{
    return title;
}

QString Task::getCategory() const
{
    return category;
}

QString Task::getPriority() const
{
    return priority;
}

QDate Task::getDueDate() const
{
    return dueDate;
}

bool Task::getCompleted() const
{
    return completed;
}

void Task::setTitle(QString newTitle)
{
    title = newTitle;
}

void Task::setCategory(QString newCategory)
{
    category = newCategory;
}

void Task::setPriority(QString newPriority)
{
    priority = newPriority;
}

void Task::setDueDate(QDate newDueDate)
{
    dueDate = newDueDate;
}

void Task::setCompleted(bool newCompleted)
{
    if (newCompleted == true)
    {
        completed = true;
        completedDate = QDate::currentDate();
        return;
    }

    completed = false;
    completedDate = QDate();
}

QDate Task::getCompletedDate() const
{
    return completedDate;
}

int Task::getProjectId() const
{
    return projectId;
}

void Task::setProjectId(int id)
{
    projectId = id;
}