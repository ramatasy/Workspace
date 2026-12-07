#include "MainWindow.h"
#include "Sidebar.h"
#include <QHBoxLayout>
#include <QFrame>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QLabel>
#include "pages/DashboardPage.h"
#include "pages/PlannerPage.h"
#include "pages/ProjectsPage.h"
#include "pages/SettingsPage.h"



MainWindow::MainWindow() : dManager(taskManager, habitManager, eventManager, noteManager, projectManager)
{
    dManager.loadTasks();
    dManager.loadHabits();
    dManager.loadEvents();
    dManager.loadNotes();
    dManager.loadProjects();

    QObject::connect(&taskManager, &TaskManager::tasksChanged, this, [this]()
    {
       dManager.saveTasks();
    });
    QObject::connect(&habitManager, &HabitManager::habitsChanged, this, [this]()
    {
        dManager.saveHabits();
    });
    QObject::connect(&eventManager, &EventManager::eventsChanged, this, [this]()
    {
        dManager.saveEvents();
    });
    QObject::connect(&noteManager, &NoteManager::notesChanged, this, [this]()
    {
        dManager.saveNotes();
    });
    QObject::connect(&projectManager, &ProjectManager::projectsChanged, this, [this]()
    {
        dManager.saveProjects();
    });
    setWindowTitle("Workspace");
    resize(1200, 800);
    setStyleSheet("background-color: #FFFFFF");


    QHBoxLayout *mainLayout = new QHBoxLayout (this);

    Sidebar *sidebar = new Sidebar;
    mainLayout->addWidget(sidebar);

    pageStack = new QStackedWidget;
    mainLayout->addWidget(pageStack);

    QObject::connect(sidebar, &Sidebar::pageSelected, pageStack, &QStackedWidget::setCurrentIndex);

DashboardPage *dashboardPage = new DashboardPage(taskManager, habitManager, eventManager, projectManager);    pageStack->addWidget(dashboardPage);

    PlannerPage *plannerPage = new PlannerPage(taskManager, habitManager, eventManager, noteManager);    
    pageStack->addWidget(plannerPage);

    ProjectsPage *projectsPage = new ProjectsPage(taskManager, habitManager, eventManager, projectManager);
    pageStack->addWidget(projectsPage);

    //SettingsPage *settingsPage = new SettingsPage;
   // pageStack->addWidget(settingsPage);
}
