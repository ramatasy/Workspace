#pragma once
#include <QVBoxLayout>
#include <QWidget>
#include <QLabel>
#include <QTimer>
#include "../widgets/ProgressRing.h"
#include "../models/TaskManager.h"
#include "../models/HabitManager.h"
#include "../models/EventManager.h"
#include "../models/ProjectManager.h"

class ProjectsPage : public QWidget
{
   private:
    QVBoxLayout *projectsCardLayout;
    QVBoxLayout *TimerCardLayout;
    QVBoxLayout *gTaskCardLayout;
    QLabel *tTimer;
    QTimer *focusTimer;
    int remainingSeconds = 25 * 60;
    ProgressRing *timerRing;
    TaskManager& taskManager;
    ProjectManager& projectManager;
    QVBoxLayout* projectsListLayout;
    void refreshProjects();

    public:
    ProjectsPage(TaskManager& taskManager, HabitManager& habitManager, EventManager& eventManager, ProjectManager& projectManager);
    void deleteProject(int projectId);
};