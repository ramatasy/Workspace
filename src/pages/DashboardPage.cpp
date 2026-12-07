#include "DashboardPage.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QDate>
#include <QFrame>
#include <QProgressBar>
#include <QScrollArea>
#include <QSizePolicy>
#include <QLayoutItem>
#include <QCheckBox>
#include <QStringList>
#include <QList>
#include <QMenu>
#include <QAction>
#include <QIcon>
#include <QPixmap>
#include "../models/TaskDialog.h"
#include "../models/HabitDialog.h"
#include "../models/EventDialog.h"
#include "../models/ProjectDialog.h"
#include "../widgets/ProgressRing.h"

DashboardPage::DashboardPage(TaskManager& tManager, HabitManager& hManager, EventManager& eManager, ProjectManager& pManager) : dTaskManager(tManager), dHabitManager(hManager), dEventManager(eManager), dProjectManager(pManager)
{
    QVBoxLayout *dashboardLayout = new QVBoxLayout(this);
    dashboardLayout->setContentsMargins(30, 25, 30, 30);
    dashboardLayout->setSpacing(12);
    dashboardLayout->setAlignment(Qt::AlignTop);
    // Page header
    QLabel *dashboardTitle = new QLabel("Dashboard");
    dashboardTitle->setStyleSheet("font-size: 32px; font-weight: bold; color: #394039");

    QHBoxLayout *headerLayout = new QHBoxLayout;
    QVBoxLayout *titleLayout = new QVBoxLayout;
    titleLayout->setSpacing(2);
    titleLayout->setContentsMargins(0, 0, 0, 0);
    QLabel *dateLabel = new QLabel;
    dateLabel->setText(QDate::currentDate().toString("dddd, d MMMM yyyy"));
    dateLabel->setStyleSheet("font-size: 16px; color: #8CA08C;");

    dashboardTitle->setFixedHeight(43);
    dateLabel->setFixedHeight(20);
    titleLayout->addWidget(dashboardTitle);
    titleLayout->addWidget(dateLabel);
    headerLayout->addLayout(titleLayout);
    dashboardLayout->addLayout(headerLayout);
    headerLayout->addStretch();

    //quick add
    QPushButton *quickAdd = new QPushButton("+ Quick Add");
    quickAdd->setStyleSheet("font-size: 15px; background-color: #647264; color: #FFFFFF; border: 1px solid #DDE5DA; border-radius: 8px; padding: 10px 16px");
    headerLayout->addWidget(quickAdd);

    QMenu *quickMenu = new QMenu(quickAdd);
    QAction *newTask = quickMenu->addAction("New Task");
    QIcon taskIcon(":/icons/list-todo.svg");
    newTask->setIcon(taskIcon);
    QAction *newEvent = quickMenu->addAction("New Event");
    QIcon eventIcon(":/icons/calendar-plus.svg");
    newEvent->setIcon(eventIcon);
    QAction *newProject = quickMenu->addAction("New Project");
    QIcon projectIcon(":/icons/folder-plus.svg");
    newProject->setIcon(projectIcon);
    QAction *newHabit = quickMenu->addAction("New Habit");
    QIcon habitIcon(":/icons/repeat.svg");
    newHabit->setIcon(habitIcon);
    quickAdd->setMenu(quickMenu);

    quickMenu->setStyleSheet("QMenu { background-color: #FFFFFF; min-width: 170px;  border: 1px solid #E5E5E5; border-radius: 8px; } QMenu::item{ font-size: 15px; color: #394039; padding: 10px 16px;  } QMenu::item:selected{ background-color: #E8EFE5; border-radius: 4px;}");

    QObject::connect(newTask, &QAction::triggered, this, [this]()
    {
        TaskDialog addT;
        if (addT.exec() == QDialog::Accepted)
        {
            Task newTask(addT.getTitle(), addT.getCategory(), addT.getPriority(), addT.getDueDate(), addT.isCompleted());
            dTaskManager.addTask(newTask);
        }
    });
    dashboardLayout->addSpacing(25);

    QObject::connect(newHabit, &QAction::triggered, this, [this]()
    {
        HabitDialog nHabit;
        if (nHabit.exec() == QDialog::Accepted)
        {
            Habit newHabit(nHabit.getName());
            dHabitManager.addHabit(newHabit);
        }
    });

    QObject::connect(newEvent, &QAction::triggered, this, [this]()
    {
        EventDialog addNewEvent;
        if (addNewEvent.exec() == QDialog::Accepted)
        {
            Event event(addNewEvent.getEventTitle(), addNewEvent.getEventDate(), addNewEvent.getEventStartTime(), addNewEvent.getEventEndTime(), addNewEvent.getEventDescription());
            dEventManager.addEvent(event);
        }
    });

    QObject::connect(newProject, &QAction::triggered, this, [this]()
    {
        ProjectDialog dialog;
        if (dialog.exec() == QDialog::Accepted)
        {
            dProjectManager.addProject(dialog.getProjectTitle(), dialog.getProjectDescription());
        }
    });

    // Welcome
    QVBoxLayout *welcomeLayout = new QVBoxLayout;
    QLabel *welcomeLabel = new QLabel("Welcome back!");
    QLabel *welcomeSubtitle = new QLabel("Your priorities, progress and activity for today.");
    welcomeLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #394039");
    welcomeSubtitle->setStyleSheet("font-size: 16px; color: #8CA08C");
    welcomeLayout->addWidget(welcomeLabel);
    welcomeLayout->setSpacing(4);
    welcomeLayout->addWidget(welcomeSubtitle);
    dashboardLayout->addLayout(welcomeLayout);

    // Statistics
    QHBoxLayout *statsLayout = new QHBoxLayout;

    QFrame *tasksCard = new QFrame;
    QVBoxLayout *tasksCardLayout = new QVBoxLayout(tasksCard);
    tasksCardLayout->setContentsMargins(18, 18, 18, 18);
    tasksCard->setObjectName("tasksCard");
    tasksCard->setStyleSheet("#tasksCard { background-color: #FFFFFF; border: 1px solid #E5E5E5; border-radius: 12px; }");
    QVBoxLayout *tasksTitle = new QVBoxLayout;
    QLabel *tasksHeadline = new QLabel("TODAY'S TASKS");
    tasksHeadline->setStyleSheet("font-size: 14px; color: #000000");
    tasksTitle->addWidget(tasksHeadline);
    QHBoxLayout *tasksDisplay = new QHBoxLayout;
    tasksNumber = new QLabel("7");
    tasksNumber->setStyleSheet("font-size: 30px; font-weight: bold; color: #000000");
    tasksInformation = new QLabel("3 high priorities");
    tasksInformation->setStyleSheet("font-size: 14px; color: #000000");
    tasksDisplay->addWidget(tasksNumber);
    tasksDisplay->addWidget(tasksInformation);
    tasksDisplay->addStretch();
    tasksCardLayout->addLayout(tasksTitle);
    tasksCardLayout->addLayout(tasksDisplay);
    statsLayout->addWidget(tasksCard);

    QFrame *deadlinesCard = new QFrame;
    QVBoxLayout *deadlinesCardLayout = new QVBoxLayout(deadlinesCard);
    deadlinesCardLayout->setContentsMargins(18, 18, 18, 18);
    deadlinesCard->setObjectName("deadlinesCard");
    deadlinesCard->setStyleSheet("#deadlinesCard { background-color: #FFFFFF; border: 1px solid #E5E5E5; border-radius: 12px; }");
    QVBoxLayout *deadlinesTitle = new QVBoxLayout;
    QLabel *deadlinesHeadline = new QLabel("UPCOMING DEADLINES");
    deadlinesHeadline->setStyleSheet("font-size: 14px; color: #000000");
    deadlinesTitle->addWidget(deadlinesHeadline);
    QHBoxLayout *deadlinesDisplay = new QHBoxLayout;
    deadlinesNumber = new QLabel("4");
    deadlinesNumber->setStyleSheet("font-size: 30px; font-weight: bold; color: #000000");
    QLabel *deadlinesInformation = new QLabel("next 7 days");
    deadlinesInformation->setStyleSheet("font-size: 14px; color: #000000");
    deadlinesDisplay->addWidget(deadlinesNumber);
    deadlinesDisplay->addWidget(deadlinesInformation);
    deadlinesDisplay->addStretch();
    deadlinesCardLayout->addLayout(deadlinesTitle);
    deadlinesCardLayout->addLayout(deadlinesDisplay);
    statsLayout->addWidget(deadlinesCard);

    QFrame *completedCard = new QFrame;
    QVBoxLayout *completedCardLayout = new QVBoxLayout(completedCard);
    completedCardLayout->setContentsMargins(18, 18, 18, 18);
    completedCard->setObjectName("completedCard");
    completedCard->setStyleSheet("#completedCard { background-color: #FFFFFF; border: 1px solid #E5E5E5; border-radius: 12px; }");
    QVBoxLayout *completedTitle = new QVBoxLayout;
    QLabel *completedHeadline = new QLabel("OVERDUE TASKS");
    completedHeadline->setStyleSheet("font-size: 14px; color: #000000");
    completedTitle->addWidget(completedHeadline);
    QHBoxLayout *completedDisplay = new QHBoxLayout;
    completedNumber = new QLabel("2");
    completedNumber->setStyleSheet("font-size: 30px; font-weight: bold; color: #ab4040");
    QLabel *completedInformation = new QLabel("Needs attention");
    completedInformation->setStyleSheet("font-size: 14px; color: #ab4040");
    completedDisplay->addWidget(completedNumber);
    completedDisplay->addWidget(completedInformation);
    completedDisplay->addStretch();
    completedCardLayout->addLayout(completedTitle);
    completedCardLayout->addLayout(completedDisplay);
    statsLayout->addWidget(completedCard);
    dashboardLayout->addLayout(statsLayout);

    //Todays focus & Project Progress
    QHBoxLayout *overviewLayout = new QHBoxLayout;
    QFrame *focusCard = new QFrame;
    QVBoxLayout *focusCardLayout = new QVBoxLayout(focusCard);
    focusCardLayout->setContentsMargins(18, 18, 18, 18);
    focusCard->setObjectName("focusCard");
    focusCard->setStyleSheet("#focusCard { background-color: #FFFFFF; border: 1px solid #E5E5E5; border-radius: 12px; }");
    QLabel *focusTitle = new QLabel("Today's Focus");
    focusTitle->setStyleSheet("font-size: 20px; font-weight: bold; color: #000000");
    focusTitle->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    focusCardLayout->addWidget(focusTitle);

    QFrame *progressCard = new QFrame;
    QVBoxLayout *progressCardLayout = new QVBoxLayout(progressCard);
    progressCardLayout->setContentsMargins(18, 18, 18, 18);
    progressCard->setObjectName("progressCard");
    progressCard->setStyleSheet("#progressCard { background-color: #FFFFFF; border: 1px solid #E5E5E5; border-radius: 12px; }");
    QLabel *progressTitle = new QLabel("Project Progress");
    progressTitle->setStyleSheet("font-size: 20px; font-weight: bold; color: #000000");
    progressTitle->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    progressCardLayout->addWidget(progressTitle);

    // Card sizes
    focusCard->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    progressCard->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    overviewLayout->addWidget(focusCard, 1);
    overviewLayout->addWidget(progressCard, 1);
    dashboardLayout->addLayout(overviewLayout, 3);

    // Project progress list
    QScrollArea *projectProgressScroll = new QScrollArea(progressCard);
    projectProgressScroll->setWidgetResizable(true);
    projectProgressScroll->setFrameShape(QFrame::NoFrame);
    projectProgressScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    projectProgressScroll->setStyleSheet("QScrollArea { background: transparent; border: none; }");
    QWidget *projectProgressContainer = new QWidget(projectProgressScroll);
    projectProgressLayout = new QVBoxLayout(projectProgressContainer);
    projectProgressLayout->setContentsMargins(0, 0, 0, 0);
    projectProgressLayout->setSpacing(12);
    projectProgressLayout->setAlignment(Qt::Alignment());
    projectProgressScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    projectProgressScroll->setWidget(projectProgressContainer);
    progressCardLayout->addWidget(projectProgressScroll, 1);

    // Focus task list
    QScrollArea *focusScroll = new QScrollArea(focusCard);
    focusScroll->setWidgetResizable(true);
    focusScroll->setFrameShape(QFrame::NoFrame);
    focusScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    focusScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    focusScroll->setStyleSheet("QScrollArea {background: transparent; border: none;} QScrollBar:vertical {background: #F4F7F2; width: 7px; border: none; border-radius: 3px;} QScrollBar::handle:vertical {background: #A8B9A2; border-radius: 3px; min-height: 25px;} QScrollBar::add-line:vertical,QScrollBar::sub-line:vertical {height: 0px;}");
    QWidget *focusContainer = new QWidget;
    focusListLayout = new QVBoxLayout(focusContainer);
    focusListLayout->setContentsMargins(0, 0, 5, 0);
    focusListLayout->setSpacing(8);
    focusListLayout->setAlignment(Qt::Alignment());
    focusScroll->setWidget(focusContainer);
    focusCardLayout->addWidget(focusScroll, 1);

    // Daily / Weekly Overview
    QFrame *activityCard = new QFrame;
    QVBoxLayout *activityCardLayout = new QVBoxLayout(activityCard);
    activityCardLayout->setContentsMargins(18, 18, 18, 18);
    activityCard->setObjectName("activityCard");
    activityCard->setStyleSheet("#activityCard {background-color: #FFFFFF;  border: 1px solid #E5E5E5; border-radius: 12px}");
    dashboardLayout->addWidget(activityCard, 2);

    QHBoxLayout *overviewHeaderLayout = new QHBoxLayout;
    dailyButton = new QPushButton("Daily");
    weeklyButton = new QPushButton("Weekly");
    overviewTitle = new QLabel("Daily Overview");
    overviewTitle->setStyleSheet("font-size: 20px; font-weight: bold; color: #000000");
    overviewHeaderLayout->addWidget(overviewTitle);
    overviewHeaderLayout->addStretch();
    activityCardLayout->addLayout(overviewHeaderLayout);

    QHBoxLayout *toggleLayout = new QHBoxLayout;
    toggleLayout->setSpacing(0);
    dailyButton->setStyleSheet("color: #FFFFFF; background-color: #8CA08C; border: none; border-top-left-radius: 8px; border-bottom-left-radius: 8px; padding: 8px 16px; font-size: 15px;");
    weeklyButton->setStyleSheet("color: #394039; background-color: #E8EFE5; border: none; border-top-right-radius: 8px; border-bottom-right-radius: 8px; padding: 8px 16px; font-size: 15px;");
    toggleLayout->addWidget(dailyButton);
    toggleLayout->addWidget(weeklyButton);
    overviewHeaderLayout->addLayout(toggleLayout);

    completedOverviewLabel = new QLabel("Completed Today");
    completedOverviewNumber = new QLabel();
    remainingOverviewLabel = new QLabel("Remaining Tasks");
    remainingOverviewNumber = new QLabel();
    habitsOverviewLabel = new QLabel("Habits Completed");
    habitsOverviewNumber = new QLabel();

    QVBoxLayout *statisticsLayout = new QVBoxLayout;
    statisticsLayout->setContentsMargins(0, 0, 0, 0);
    statisticsLayout->setSpacing(4);

    auto addOverviewRow = [&](QLabel *title,
        QLabel *number,
        const QString &subtitle,
        const QString &iconPath,
        const QString &fallback,
        bool separator)
    {
        QHBoxLayout *row = new QHBoxLayout;
        row->setSpacing(12);
        row->setContentsMargins(0, 0, 0, 0);

        QLabel *iconLabel = new QLabel;
        iconLabel->setFixedSize(24, 24);
        iconLabel->setAlignment(Qt::AlignCenter);
        QPixmap icon = QIcon(iconPath).pixmap(22, 22);
        if (icon.isNull() == false)
        {
            iconLabel->setPixmap(icon);
        }
        else
        {
            iconLabel->setText(fallback);
            iconLabel->setStyleSheet("color: #8CA08C; font-size: 20px; font-weight: bold;");
        }

        QVBoxLayout *textLayout = new QVBoxLayout;
        textLayout->setSpacing(3);
        textLayout->setContentsMargins(0, 0, 0, 0);
        title->setStyleSheet("font-size: 16px; font-weight: 600; color: #394039;");
        QLabel *subtitleLabel = new QLabel(subtitle);
        subtitleLabel->setStyleSheet("font-size: 14px; color: #8CA08C;");
        number->setStyleSheet("font-size: 20px; font-weight: bold; color: #394039;");
        textLayout->addWidget(title);
        textLayout->addWidget(subtitleLabel);
        textLayout->setAlignment(Qt::AlignVCenter);
        row->addWidget(iconLabel, 0, Qt::AlignVCenter);
        row->addLayout(textLayout, 1);
        row->addWidget(number, 0, Qt::AlignVCenter);
        statisticsLayout->addLayout(row, 1);

        if (separator == true)
        {
            QFrame *line = new QFrame;
            line->setFixedHeight(1);
            line->setStyleSheet("background-color: #E5E5E5; border: none;");
            statisticsLayout->addWidget(line);
        }
    };

    addOverviewRow(completedOverviewLabel, completedOverviewNumber,
        "Finished tasks", ":/icons/circle-check.svg",
        QStringLiteral("\u2713"), true);
    addOverviewRow(remainingOverviewLabel, remainingOverviewNumber,
        "Still to do", ":/icons/list-todo.svg",
        QStringLiteral("\u2630"), true);
    addOverviewRow(habitsOverviewLabel, habitsOverviewNumber,
        "Daily consistency", ":/icons/repeat.svg",
        QStringLiteral("\u21BB"), false);

    QObject::connect(dailyButton, &QPushButton::clicked, this, [this]()
    {
        weeklyMode = false;
        refreshOverview();
    });
    QObject::connect(weeklyButton, &QPushButton::clicked, this, [this]()
    {
        weeklyMode = true;
        refreshOverview();
    });

    progressRing = new ProgressRing;
    QHBoxLayout *overviewContentLayout = new QHBoxLayout;
    overviewContentLayout->setSpacing(24);
    overviewContentLayout->addWidget(progressRing, 0, Qt::AlignVCenter);
    overviewContentLayout->addLayout(statisticsLayout, 1);
    activityCardLayout->addLayout(overviewContentLayout, 1);

    QObject::connect(&dHabitManager, &HabitManager::habitsChanged, this, &DashboardPage::refreshOverview);
    refreshStatistics();
    QObject::connect(&dTaskManager, &TaskManager::tasksChanged, this, &DashboardPage::refreshStatistics);
    refreshFocusTasks();
    QObject::connect(&dTaskManager, &TaskManager::tasksChanged, this, &DashboardPage::refreshFocusTasks, Qt::QueuedConnection);
    refreshOverview();
    QObject::connect(&dTaskManager, &TaskManager::tasksChanged, this, &DashboardPage::refreshOverview);
    refreshProjectProgress();
    QObject::connect(&dProjectManager, &ProjectManager::projectsChanged,
        this, &DashboardPage::refreshProjectProgress);
    QObject::connect(&dTaskManager, &TaskManager::tasksChanged,
        this, &DashboardPage::refreshProjectProgress);
}

void DashboardPage::refreshStatistics()
{
    tasksNumber->setText(QString::number(dTaskManager.countTodaysTasks()));
    tasksInformation->setText(QString::number(dTaskManager.countHighPriorityTasks()) + " high priorities");
    deadlinesNumber->setText(QString::number(dTaskManager.countDueDay()));
    completedNumber->setText(QString::number(dTaskManager.countOverdueTasks()));
}

void DashboardPage::refreshFocusTasks()
{
    while (focusListLayout->count() > 0)
    {
        QLayoutItem *item = focusListLayout->takeAt(0);
        if (item->widget() != nullptr)
        {
            delete item->widget();
        }
        delete item;
    }
    std::vector<int> indices = dTaskManager.getTodaysTaskIndices();
    for (int i = 0; i < indices.size(); i++)
    {
        int taskIndex = indices[i];
        QCheckBox *checkBox = new QCheckBox(dTaskManager.getTask()[taskIndex].getTitle());
        checkBox->setChecked(dTaskManager.getTask()[taskIndex].getCompleted());
        QLabel *prio = new QLabel(dTaskManager.getTask()[taskIndex].getPriority());
        prio->setStyleSheet("font-size: 14px;");
        connect(checkBox, &QCheckBox::toggled, this, [this, taskIndex](bool checked)
        {
            dTaskManager.updateTaskStatus(taskIndex, checked);
        });
        checkBox->setStyleSheet("QCheckBox { font-size: 16px; color: #000000; } QCheckBox::indicator { width: 16px; height: 16px; border: 1px solid #8CA08C; border-radius: 4px; background-color: #FFFFFF; } QCheckBox::indicator:checked { background-color: #596D55; border: 1px solid #596D55; image: url(:/icons/check.svg); }");
        QWidget *taskWidget = new QWidget;
        taskWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::MinimumExpanding);
        QHBoxLayout *taskRow = new QHBoxLayout(taskWidget);
        taskRow->setContentsMargins(8, 4, 8, 4);
        taskRow->addWidget(checkBox);
        taskRow->addStretch();
        taskRow->addWidget(prio);
        focusListLayout->addWidget(taskWidget, 1);
    }
}

void DashboardPage::refreshOverview()
{
    int completed = 0;
    int remaining = 0;
    if (weeklyMode == true)
    {
        overviewTitle->setText("Weekly Overview");
        weeklyButton->setStyleSheet("color: #FFFFFF; background-color: #8CA08C; border: none; border-top-right-radius: 8px; border-bottom-right-radius: 8px; padding: 8px 16px; font-size: 15px;");
        dailyButton->setStyleSheet("color: #394039; background-color: #E8EFE5; border: none; border-top-left-radius: 8px; border-bottom-left-radius: 8px; padding: 8px 16px; font-size: 15px;");
        completedOverviewLabel->setText("Completed This Week");
        completedOverviewNumber->setText(QString::number(dTaskManager.countCompletedWeek()));
        remainingOverviewNumber->setText(QString::number(dTaskManager.countRemainingWeek()));
        habitsOverviewNumber->setText(QString::number(dHabitManager.countCompletedWeek()) + "/" + QString::number(dHabitManager.countTotalHabit()));
        completed = dTaskManager.countCompletedWeek();
        remaining = dTaskManager.countRemainingWeek();
    }
    else
    {
        overviewTitle->setText("Daily Overview");
        dailyButton->setStyleSheet("color: #FFFFFF; background-color: #8CA08C; border: none; border-top-left-radius: 8px; border-bottom-left-radius: 8px; padding: 8px 16px; font-size: 15px;");
        weeklyButton->setStyleSheet("color: #394039; background-color: #E8EFE5; border: none; border-top-right-radius: 8px; border-bottom-right-radius: 8px; padding: 8px 16px; font-size: 15px;");
        completedOverviewLabel->setText("Completed Today");
        completedOverviewNumber->setText(QString::number(dTaskManager.countCompletedToday()));
        remainingOverviewNumber->setText(QString::number(dTaskManager.countRemainingToday()));
        habitsOverviewNumber->setText(QString::number(dHabitManager.countCompletedToday()) + "/" + QString::number(dHabitManager.getHabits().size()));
        completed = dTaskManager.countCompletedToday();
        remaining = dTaskManager.countRemainingToday();
    }
    if (completed + remaining == 0)
    {
        progressRing->setProgress(0);
    }
    else
    {
        progressRing->setProgress((completed * 100) / (completed + remaining));
    }
}

void DashboardPage::refreshProjectProgress()
{
    while (projectProgressLayout->count() > 0)
    {
        QLayoutItem *item = projectProgressLayout->takeAt(0);
        if (item->widget() != nullptr)
        {
            delete item->widget();
        }
        delete item;
    }
    const std::vector<Project>& projects = dProjectManager.getProjects();
    const std::vector<Task>& tasks = dTaskManager.getTask();
    if (projects.empty() == true)
    {
        QLabel *empty = new QLabel("No projects yet");
        empty->setAlignment(Qt::AlignCenter);
        empty->setStyleSheet("font-size: 15px; color: #8CA08C;");
        projectProgressLayout->addWidget(empty, 1);
        return;
    }
    for (int projectIndex = 0; projectIndex < projects.size(); ++projectIndex)
    {
        const Project& project = projects[projectIndex];
        int total = 0;
        int completed = 0;
        for (int taskIndex = 0; taskIndex < tasks.size(); ++taskIndex)
        {
            const Task& task = tasks[taskIndex];
            if (task.getProjectId() == project.getId())
            {
                ++total;
                if (task.getCompleted() == true)
                {
                    ++completed;
                }
            }
        }
        int percent = 0;
        if (total != 0)
        {
            percent = completed * 100 / total;
        }
        QWidget *entry = new QWidget;
        entry->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::MinimumExpanding);
        QVBoxLayout *entryLayout = new QVBoxLayout(entry);
        entryLayout->setContentsMargins(0, 0, 0, 0);
        entryLayout->setSpacing(5);
        entryLayout->addStretch(1);
        QHBoxLayout *header = new QHBoxLayout;
        QLabel *name = new QLabel(project.getTitle());
        name->setStyleSheet("color: #000000; font-size: 16px;");
        name->setWordWrap(true);
        QLabel *percentage = new QLabel(QString::number(percent) + "%");
        percentage->setStyleSheet("font-size: 14px; color: #8CA08C;");
        header->addWidget(name, 1);
        header->addWidget(percentage);
        entryLayout->addLayout(header);
        QProgressBar *bar = new QProgressBar;
        bar->setRange(0, 100);
        bar->setValue(percent);
        bar->setTextVisible(false);
        bar->setFixedHeight(18);
        bar->setStyleSheet("QProgressBar { background-color: #E8EFE5; border: none; border-radius: 4px; } QProgressBar::chunk { background-color: #9BAA96; border-radius: 4px; }");
        entryLayout->addWidget(bar);
        entryLayout->addStretch(1);
        projectProgressLayout->addWidget(entry, 1);
    }
}
