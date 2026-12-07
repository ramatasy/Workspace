#pragma once
#include "../models/TaskManager.h"
#include "../models/HabitManager.h"
#include "../models/EventManager.h"
#include "../models/NoteManager.h"
#include "../models/ProjectManager.h"

class DataManager
{
    private:
    TaskManager& tsaveManager;
    HabitManager& hsaveManager;
    EventManager& esaveManager;
    NoteManager& nsaveManager;
    ProjectManager& psaveManager;
    public:
    DataManager(TaskManager&, HabitManager&, EventManager&, NoteManager&, ProjectManager&);    
    void saveTasks();
    void loadTasks();
    void saveHabits();
    void loadHabits();
    void saveEvents();
    void loadEvents();
    void saveNotes();
    void loadNotes();
    void saveProjects();
    void loadProjects();
};