#pragma once
#include <QWidget>
#include <QDate>
#include <QGridLayout>
#include <QLabel>
#include <QProgressBar>
#include "../models/TaskManager.h"
#include "../models/EventManager.h"
#include "../models/HabitManager.h"
#include "../models/NoteManager.h"
#include <QGridLayout>


class QVBoxLayout;
class QHBoxLayout;

class PlannerPage : public QWidget
{
    private:
    TaskManager& Aufgabensammlung;
    HabitManager& dHabitManager;
    NoteManager& dNoteManager;
    EventManager& manager;
    void refreshTasks();
    QVBoxLayout *tasksCardLayout;
    QVBoxLayout *taskListLayout;
    QGridLayout *eventListLayout;
    void refreshEvents();
    QGridLayout *habitsGridLayout;
    void refreshHabits();
    QGridLayout *notesListLayout;
    void refreshNotes();
    QLabel *completedInfo;
    QProgressBar *habitsBar;
    int completed = 0;
    int total = 0;
    int percentage = 0;
    int progress = 0;
    
    
    public:
    PlannerPage(TaskManager&, HabitManager&, EventManager&, NoteManager&);
};

