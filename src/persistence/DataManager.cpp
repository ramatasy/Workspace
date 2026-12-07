
#include "DataManager.h"
#include <QSettings>
#include <QString>
#include <QDate>
#include <QTime>

DataManager::DataManager(TaskManager& taskManager, HabitManager& habitManager, EventManager& eventManager, NoteManager& noteManager, ProjectManager& projectManager)
    : tsaveManager(taskManager), hsaveManager(habitManager), esaveManager(eventManager), nsaveManager(noteManager), psaveManager(projectManager)
{

}

void DataManager::saveTasks()
{
    QSettings settings("Workspace", "Workspace");
    settings.beginWriteArray("tasks", tsaveManager.getTaskCount());

    for (int i = 0; i < tsaveManager.getTaskCount(); ++i)
    {
        settings.setArrayIndex(i);
        settings.setValue("title", tsaveManager.getTask()[i].getTitle());
        settings.setValue("category", tsaveManager.getTask()[i].getCategory());
        settings.setValue("priority", tsaveManager.getTask()[i].getPriority());
        settings.setValue("dueDate", tsaveManager.getTask()[i].getDueDate());
        settings.setValue("completed", tsaveManager.getTask()[i].getCompleted());
        settings.setValue("completedDate", tsaveManager.getTask()[i].getCompletedDate());
        settings.setValue("projectId", tsaveManager.getTask()[i].getProjectId());
    }

    settings.endArray();
}

void DataManager::loadTasks()
{
    QSettings settings("Workspace", "Workspace");

    int count = settings.beginReadArray("tasks");

    for (int i = 0; i < count; ++i)
    {
        settings.setArrayIndex(i);

        QString title = settings.value("title").toString();
        QString category = settings.value("category").toString();
        QString priority = settings.value("priority").toString();
        QDate dueDate = settings.value("dueDate").toDate();
        QDate completedDate = settings.value("completedDate").toDate();
        bool completed = settings.value("completed").toBool();
        int projectId = settings.value("projectId", -1).toInt();

        Task task(title, category, priority, dueDate, completed, completedDate);
        task.setProjectId(projectId);
        tsaveManager.addTask(task);
    }

    settings.endArray();
}

void DataManager::saveHabits()
{
    QSettings settings("Workspace", "Workspace");
    settings.beginWriteArray("habits", hsaveManager.getHabits().size());

    for (int i = 0; i < hsaveManager.getHabits().size(); ++i)
    {
        settings.setArrayIndex(i);
        settings.setValue("name", hsaveManager.getHabits()[i].getName());

        const QSet<QDate>& dates = hsaveManager.getHabits()[i].getCompletedDates();

        settings.beginWriteArray("dates", dates.size());

        int index = 0;

        for (const QDate& date : dates)
        {
            settings.setArrayIndex(index);
            settings.setValue("date", date);
            index++;
        }

        settings.endArray();
    }

    settings.endArray();
}

void DataManager::loadHabits()
{
    QSettings settings("Workspace", "Workspace");

    int count = settings.beginReadArray("habits");

    for (int i = 0; i < count; ++i)
    {
        settings.setArrayIndex(i);

        QString name = settings.value("name").toString();

        Habit habit(name);

        int dateCount = settings.beginReadArray("dates");

        for (int j = 0; j < dateCount; ++j)
        {
            settings.setArrayIndex(j);

            QDate date = settings.value("date").toDate();

            if (date.isValid())
            {
                habit.setCompleted(date, true);
            }
        }

        settings.endArray();

        hsaveManager.addHabit(habit);
    }

    settings.endArray();
}

void DataManager::saveEvents()
{
    QSettings settings("Workspace", "Workspace");

    settings.beginWriteArray("events", esaveManager.getEvents().size());

    for (int i = 0; i < esaveManager.getEvents().size(); ++i)
    {
        settings.setArrayIndex(i);

        settings.setValue("title", esaveManager.getEvents()[i].getTitle());
        settings.setValue("date", esaveManager.getEvents()[i].getDate());
        settings.setValue("startTime", esaveManager.getEvents()[i].getStartTime());
        settings.setValue("endTime", esaveManager.getEvents()[i].getEndTime());
        settings.setValue("description", esaveManager.getEvents()[i].getDescription());
    }

    settings.endArray();
}


void DataManager::loadEvents()
{
    QSettings settings("Workspace", "Workspace");

    int count = settings.beginReadArray("events");

    for (int i = 0; i < count; ++i)
    {
        settings.setArrayIndex(i);

        QString title = settings.value("title").toString();
        QDate date = settings.value("date").toDate();
        QTime startTime = settings.value("startTime").toTime();
        QTime endTime = settings.value("endTime").toTime();
        QString description = settings.value("description").toString();

        Event event(title, date, startTime, endTime, description);

        esaveManager.addEvent(event);
    }

    settings.endArray();
}

void DataManager::saveNotes()
{
    QSettings settings("Workspace", "Workspace");

    settings.beginWriteArray("notes", nsaveManager.getNote().size());

    for (int i = 0; i < nsaveManager.getNote().size(); ++i)
    {
        settings.setArrayIndex(i);

        settings.setValue("title", nsaveManager.getNote()[i].getTitle());
        settings.setValue("content", nsaveManager.getNote()[i].getContent());
    }

    settings.endArray();
}

void DataManager::loadNotes()
{
    QSettings settings("Workspace", "Workspace");

    int count = settings.beginReadArray("notes");

    for (int i = 0; i < count; ++i)
    {
        settings.setArrayIndex(i);

        QString title = settings.value("title").toString();
        QString content = settings.value("content").toString();

        Note note(title, content);

        nsaveManager.addNote(note);
    }

    settings.endArray();
}

void DataManager::saveProjects()
{
    QSettings settings("Workspace", "Workspace");
    settings.beginWriteArray("projects", psaveManager.getProjects().size());

    for (int i = 0; i < psaveManager.getProjects().size(); ++i)
    {
        settings.setArrayIndex(i);
        settings.setValue("title", psaveManager.getProjects()[i].getTitle());
        settings.setValue("description", psaveManager.getProjects()[i].getDescription());
        settings.setValue("id", psaveManager.getProjects()[i].getId());
    }
    settings.endArray();
    settings.setValue("nextProjectId", psaveManager.getNextProjectId());
}

void DataManager::loadProjects()
{
    QSettings settings("Workspace", "Workspace");

    int count = settings.beginReadArray("projects");

    for (int i = 0; i < count; ++i)
    {
        settings.setArrayIndex(i);

        QString title = settings.value("title").toString();
        QString description = settings.value("description").toString();
        int id = settings.value("id").toInt();


        Project project(title, description, id);
        psaveManager.restoreProject(project);
    }
    settings.endArray();
    psaveManager.setNextProjectId(settings.value("nextProjectId").toInt());
}