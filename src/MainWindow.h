#pragma once
#include <QWidget>
#include "models/TaskManager.h"
#include "models/HabitManager.h"
#include "models/EventManager.h"
#include "models/NoteManager.h"
#include "models/ProjectManager.h"
#include "persistence/DataManager.h"

class QStackedWidget;

class MainWindow : public QWidget 
{
    private:
    QStackedWidget *pageStack;
    TaskManager taskManager;
    HabitManager habitManager;
    EventManager eventManager;
    NoteManager noteManager;
    ProjectManager projectManager;
    DataManager dManager;


    public:
    MainWindow();
};