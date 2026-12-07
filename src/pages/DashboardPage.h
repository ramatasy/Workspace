#pragma once
#include <QWidget>
#include <QPushButton>
#include "../models/TaskManager.h"
#include "../models/HabitManager.h"
#include "../models/EventManager.h"
#include "../models/ProjectManager.h"

class QLabel;
class QVBoxLayout;
class ProgressRing;

class DashboardPage : public QWidget
{
    private:
    TaskManager& dTaskManager;
    HabitManager& dHabitManager;
    EventManager& dEventManager;
    ProjectManager& dProjectManager;
    QLabel *tasksNumber;
    QLabel *tasksInformation;
    QLabel *deadlinesNumber;
    QLabel *completedNumber;
    QVBoxLayout *focusListLayout;
    QVBoxLayout *projectProgressLayout;
    void refreshFocusTasks();
    void refreshStatistics();
    void refreshProjectProgress();
    bool weeklyMode = false;
    QLabel *overviewTitle;
    QPushButton *dailyButton;
    QPushButton *weeklyButton;
    void refreshOverview();
    QLabel *completedOverviewLabel;
    QLabel *completedOverviewNumber;
    QLabel *remainingOverviewLabel;
    QLabel *remainingOverviewNumber;
    QLabel *habitsOverviewLabel;
    QLabel *habitsOverviewNumber;
    ProgressRing *progressRing;

    public:
    DashboardPage(TaskManager& taskManager, HabitManager& habitManager,
                  EventManager& eventManager, ProjectManager& projectManager);
};
