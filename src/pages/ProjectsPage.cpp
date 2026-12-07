#include "ProjectsPage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QFrame>
#include <QLabel>
#include <QIcon>
#include <QSize>
#include <QEnterEvent>
#include "../widgets/WorkspaceAssistant.h"
#include "../models/ProjectDialog.h"
#include <QMessageBox>
#include <QProgressBar>
#include <QCheckBox>
#include <QInputDialog>
#include <QScrollArea>
#include <QTimer>
#include "../models/TaskDialog.h"

class ProjectRow : public QFrame
{
public:
    QPushButton *editButton;
    QPushButton *deleteButton;

    ProjectRow(QWidget *parent = nullptr)
    : QFrame(parent)
    {
        setObjectName("projectItem");

        setStyleSheet("QFrame#projectItem {background-color: #FFFFFF; border: 1px solid #E5E5E5; border-radius: 12px;}");

        editButton = new QPushButton(this);
        deleteButton = new QPushButton(this);

        editButton->setIcon(QIcon(":/icons/edit.svg"));
        deleteButton->setIcon(QIcon(":/icons/trash.svg"));

        editButton->setIconSize(QSize(18, 18));
        deleteButton->setIconSize(QSize(18, 18));

        editButton->setFixedSize(28, 28);
        deleteButton->setFixedSize(28, 28);

        editButton->setStyleSheet("QPushButton {border: none; background: transparent;}");

        deleteButton->setStyleSheet("QPushButton {border: none; background: transparent;}");

        editButton->setCursor(Qt::PointingHandCursor);
        deleteButton->setCursor(Qt::PointingHandCursor);

        editButton->hide();
        deleteButton->hide();
    }

protected:
    void enterEvent(QEnterEvent *event) override
    {
        editButton->show();
        deleteButton->show();

        QFrame::enterEvent(event);
    }

    void leaveEvent(QEvent *event) override
    {
        editButton->hide();
        deleteButton->hide();

        QFrame::leaveEvent(event);
    }
};

ProjectsPage::ProjectsPage(TaskManager& taskManager, HabitManager& habitManager, EventManager& eventManager, ProjectManager& projectManager)     : taskManager(taskManager), projectManager(projectManager)
{
    QVBoxLayout *projectsLayout = new QVBoxLayout(this);
    projectsLayout->setContentsMargins(30, 25, 30, 30);
    projectsLayout->setSpacing(12);
    projectsLayout->setAlignment(Qt::AlignTop);

    // Page header
    QHBoxLayout *headerLayout = new QHBoxLayout;
    QVBoxLayout *titleLayout = new QVBoxLayout;
    titleLayout->setContentsMargins(0, 0, 0, 0);
    titleLayout->setSpacing(2);

    QLabel *projectsTitle = new QLabel("Projects");
    projectsTitle->setStyleSheet("font-size: 32px; font-weight: bold; color: #394039");
    projectsTitle->setFixedHeight(43);
    QLabel *projectsSubtitle = new QLabel("Manage your projects and stay focused");
    projectsSubtitle->setStyleSheet("font-size: 16px; color: #8CA08C");
    projectsSubtitle->setFixedHeight(20);

    titleLayout->addWidget(projectsTitle);
    titleLayout->addWidget(projectsSubtitle);
    headerLayout->addLayout(titleLayout);
    headerLayout->addStretch();
    projectsLayout->addLayout(headerLayout);

    QHBoxLayout *projectsContentLayout = new QHBoxLayout;
    projectsLayout->addLayout(projectsContentLayout);
    projectsLayout->setStretch(1, 1);

    // My Projects
    QFrame *projectsCard = new QFrame;
    projectsContentLayout->addWidget(projectsCard);
    projectsContentLayout->setSpacing(8);
    projectsCardLayout = new QVBoxLayout(projectsCard);
    projectsCardLayout->setContentsMargins(18, 18, 18, 18);
    projectsCard->setObjectName("projectsCard");
    projectsCard->setStyleSheet("#projectsCard { background-color: #FFFFFF; border: 1px solid #E5E5E5; border-radius: 12px; }");
    QLabel *projectsCardTitle = new QLabel("My Projects");
    projectsCardTitle->setStyleSheet("font-size: 20px; font-weight: 650; color: #000000");
    QHBoxLayout *top = new QHBoxLayout;
    top->addWidget(projectsCardTitle);
    QPushButton *addProject = new QPushButton("+ New Project");
    addProject->setStyleSheet("font-size: 15px; color: #FFFFFF; background-color: #647264; border: 1px solid #DDE5DA; border-radius: 8px; padding: 10px 16px");
    connect(addProject, &QPushButton::clicked, this, [this]()
    {
        ProjectDialog dialog;

        if (dialog.exec() == QDialog::Accepted)
        {
            this->projectManager.addProject(
                dialog.getProjectTitle(),
                dialog.getProjectDescription()
            );
        }
    });
    top->addStretch();
    top->addWidget(addProject);
    projectsCardLayout->addLayout(top);

    projectsListLayout = new QVBoxLayout;
    projectsListLayout->setSpacing(12);

    QWidget *projectsListHost = new QWidget(projectsCard);
    projectsListHost->setObjectName("projectsListHost");
    projectsListHost->setStyleSheet("QWidget#projectsListHost { background: transparent; border: none; }");
    projectsListLayout->setContentsMargins(2, 4, 2, 4);
    projectsListHost->setLayout(projectsListLayout);

    QScrollArea *projectsScroll = new QScrollArea(projectsCard);
    projectsScroll->setFrameShape(QFrame::NoFrame);
    projectsScroll->setWidgetResizable(true);
    projectsScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    projectsScroll->setStyleSheet("QScrollArea { background: transparent; border: none; }");
    projectsScroll->setWidget(projectsListHost);
    projectsCardLayout->addWidget(projectsScroll, 1);

    refreshProjects();

    connect(
        &projectManager,
        &ProjectManager::projectsChanged,
        this,
        [this]()
    {
        refreshProjects();
    },
        Qt::QueuedConnection
    );
    connect(
        &taskManager,
        &TaskManager::tasksChanged,
        this,
        [this]()
    {
        refreshProjects();
    },
        Qt::QueuedConnection
    );

    QVBoxLayout *sideLayout = new QVBoxLayout;
    projectsContentLayout->addLayout(sideLayout);

    // Focus Timer
    QFrame *TimerCard = new QFrame;
    sideLayout->addWidget(TimerCard);
    sideLayout->setSpacing(8);
    TimerCardLayout = new QVBoxLayout(TimerCard);
    TimerCardLayout->setContentsMargins(18, 18, 18, 18);
    TimerCard->setObjectName("TimerCard");
    TimerCard->setStyleSheet("#TimerCard { background-color: #FFFFFF; border: 1px solid #E5E5E5; border-radius: 12px; }");
    QLabel *TimerCardTitle = new QLabel("Focus Timer");
    TimerCardTitle->setStyleSheet("font-size: 20px; font-weight: 650; color: #000000");
    TimerCardLayout->addWidget(TimerCardTitle);

    tTimer = new QLabel("25:00");
    tTimer->setStyleSheet("font-size: 42px; font-weight: 600; color: #394039");
    tTimer->setAlignment(Qt::AlignCenter);
    timerRing = new ProgressRing;
    timerRing->setProgress(100);
    timerRing->setClockwise(true);
    timerRing->setCenterText("25:00");
    TimerCardLayout->addWidget(timerRing, 0, Qt::AlignCenter);
    tTimer->hide();

    QHBoxLayout *bottom = new QHBoxLayout;
    TimerCardLayout->addLayout(bottom);
    QPushButton *startTimer = new QPushButton("Start");
    startTimer->setStyleSheet("font-size: 15px; color: #FFFFFF; background-color: #647264; border: 1px solid #DDE5DA; border-radius: 8px; padding: 10px 16px");
    bottom->addWidget(startTimer);
    QPushButton *pauseTimer = new QPushButton("Pause");
    pauseTimer->setStyleSheet("font-size: 15px; color: #FFFFFF; background-color: #a7b7a7; border: 1px solid #DDE5DA; border-radius: 8px; padding: 10px 16px");
    bottom->addWidget(pauseTimer);
    QPushButton *resetTimer = new QPushButton("Reset");
    resetTimer->setStyleSheet("font-size: 15px; color: #FFFFFF; background-color: #a7b7a7; border: 1px solid #DDE5DA; border-radius: 8px; padding: 10px 16px");
    bottom->addWidget(resetTimer);

    focusTimer = new QTimer(this);
    focusTimer->setInterval(1000);
    QObject::connect(focusTimer, &QTimer::timeout, this, [this]()
    {
        if (remainingSeconds > 0)
        {
            remainingSeconds--;

            int minutes = remainingSeconds / 60;
            int seconds = remainingSeconds % 60;

            timerRing->setCenterText(QString("%1:%2").arg(minutes, 2, 10, QChar('0')).arg(seconds, 2, 10, QChar('0')));
            timerRing->setProgress(remainingSeconds * 100 / 1500);
        }

        else
        {
            focusTimer->stop();
        }
    });
    QObject::connect(startTimer, &QPushButton::clicked, this, [this]()
    {
        focusTimer->start();
    });
    QObject::connect(pauseTimer, &QPushButton::clicked, this, [this]()
    {
        focusTimer->stop();
    });
    QObject::connect(resetTimer, &QPushButton::clicked, this, [this]()
    {
        focusTimer->stop();
        remainingSeconds = 25 * 60;
        timerRing->setCenterText("25:00");
        timerRing->setProgress(remainingSeconds * 100 / 1500);
    });

    // Workspace Assistant
    QFrame *gTaskCard = new QFrame;
    sideLayout->addWidget(gTaskCard);
    sideLayout->setSpacing(8);
    gTaskCardLayout = new QVBoxLayout(gTaskCard);
    gTaskCardLayout->setContentsMargins(18, 18, 18, 18);
    gTaskCard->setObjectName("gTaskCard");
    gTaskCard->setStyleSheet("#gTaskCard { background-color: #FFFFFF; border: 1px solid #E5E5E5; border-radius: 12px; }");
    QLabel *gTaskCardTitle = new QLabel("Your personal assistant");
    gTaskCardTitle->setStyleSheet("font-size: 20px; font-weight: 650; color: #000000");
    gTaskCardLayout->addWidget(gTaskCardTitle);
    WorkspaceAssistant *assistant = new WorkspaceAssistant(taskManager, habitManager, eventManager, projectManager, gTaskCard);
    gTaskCardLayout->addWidget(assistant);

    projectsContentLayout->setStretch(0, 3);
    projectsContentLayout->setStretch(1, 2);
}

void ProjectsPage::deleteProject(int projectId)
{
    const std::vector<Task>& tasks = taskManager.getTask();

    for (int i = 0; i < static_cast<int>(tasks.size()); ++i)
    {
        if (tasks[i].getProjectId() == projectId)
        {
            taskManager.updateTaskProject(i, -1);
        }
    }

    projectManager.deleteProject(projectId);
}

void ProjectsPage::refreshProjects()
{
    // Clear old project cards
    while (projectsListLayout->count() > 0)
    {
        QLayoutItem *item = projectsListLayout->takeAt(0);
        if (item->widget() != nullptr)
        {
            delete item->widget();
        }
        delete item;
    }

    const std::vector<Project>& projects = projectManager.getProjects();

    if (projects.empty() == true)
    {
        QLabel *empty = new QLabel("No projects yet. Create your first project!");
        empty->setAlignment(Qt::AlignCenter);
        empty->setWordWrap(true);
        empty->setStyleSheet("color: #8CA08C; font-size: 16px; border: none;");
        projectsListLayout->addWidget(empty);
    }

    for (int projectIndex = 0; projectIndex < projects.size(); ++projectIndex)
    {
        const Project& project = projects[projectIndex];
        const int projectId = project.getId();
        ProjectRow *projectCard = new ProjectRow;
        QVBoxLayout *cardLayout = new QVBoxLayout(projectCard);
        cardLayout->setContentsMargins(15, 15, 15, 15);
        cardLayout->setSpacing(10);

        QHBoxLayout *heading = new QHBoxLayout;
        QLabel *title = new QLabel(project.getTitle());
        title->setWordWrap(true);
        title->setStyleSheet("font-size: 18px; font-weight: 600; color: #394039; border: none;");
        heading->addWidget(title, 1);
        heading->addWidget(projectCard->editButton);
        heading->addWidget(projectCard->deleteButton);
        cardLayout->addLayout(heading);

        if (project.getDescription().trimmed().isEmpty() == false)
        {
            QLabel *description = new QLabel(project.getDescription());
            description->setWordWrap(true);
            description->setStyleSheet("font-size: 15px; color: #647264; border: none;");
            cardLayout->addWidget(description);
        }

        int total = 0;
        int completed = 0;
        const std::vector<Task>& projectTasks = taskManager.getTask();
        for (int taskIndex = 0; taskIndex < projectTasks.size(); ++taskIndex)
        {
            const Task& task = projectTasks[taskIndex];
            if (task.getProjectId() != projectId)
            {
                continue;
            }
            ++total;
            if (task.getCompleted() == true)
            {
                ++completed;
            }
        }

        int progress = 0;
        if (total != 0)
        {
            progress = completed * 100 / total;
        }
        QHBoxLayout *progressHeading = new QHBoxLayout;
        QLabel *progressTitle = new QLabel("Progress");
        QLabel *percentage = new QLabel(QString::number(progress) + "%");
        progressTitle->setStyleSheet("font-size: 15px; color: #647264; border: none;");
        percentage->setStyleSheet("font-size: 15px; font-weight: 600; color: #394039; border: none;");
        progressHeading->addWidget(progressTitle);
        progressHeading->addStretch();
        progressHeading->addWidget(percentage);
        cardLayout->addLayout(progressHeading);

        QProgressBar *progressBar = new QProgressBar;
        progressBar->setRange(0, 100);
        progressBar->setValue(progress);
        progressBar->setTextVisible(false);
        progressBar->setFixedHeight(9);
        progressBar->setStyleSheet("QProgressBar { background: #E8EFE5; border: none; border-radius: 4px; } QProgressBar::chunk { background: #8CA08C; border-radius: 4px; }");
        cardLayout->addWidget(progressBar);

        QLabel *taskCount = new QLabel(
            QString("%1 of %2 tasks completed").arg(completed).arg(total)
        );
        taskCount->setStyleSheet("font-size: 14px; color: #647264; border: none;");
        cardLayout->addWidget(taskCount);

        QFrame *divider = new QFrame;
        divider->setFrameShape(QFrame::HLine);
        divider->setStyleSheet("color: #E5E5E5; background: #E5E5E5; border: none;");
        divider->setFixedHeight(1);
        cardLayout->addWidget(divider);

        QHBoxLayout *tasksHeading = new QHBoxLayout;
        QLabel *tasksTitle = new QLabel("Project Tasks");
        tasksTitle->setStyleSheet("font-size: 16px; font-weight: 600; color: #394039; border: none;");
        QPushButton *addTaskButton = new QPushButton("+ Add Task");
        addTaskButton->setCursor(Qt::PointingHandCursor);
        addTaskButton->setStyleSheet("QPushButton { background: #E8EFE5; color: #394039; border: none; border-radius: 8px; padding: 7px 10px; font-size: 14px; } QPushButton:hover { background: #D7E4D2; }");
        tasksHeading->addWidget(tasksTitle);
        tasksHeading->addStretch();
        tasksHeading->addWidget(addTaskButton);
        cardLayout->addLayout(tasksHeading);

        // Project tasks
        const std::vector<Task>& allTasks = taskManager.getTask();
        for (int i = 0; i < static_cast<int>(allTasks.size()); ++i)
        {
            if (allTasks[i].getProjectId() != projectId)
            {
                continue;
            }

            QHBoxLayout *taskRow = new QHBoxLayout;
            taskRow->setSpacing(5);
            QCheckBox *completedBox = new QCheckBox(allTasks[i].getTitle());
            completedBox->setChecked(allTasks[i].getCompleted());
            completedBox->setStyleSheet("QCheckBox { font-size: 15px; color: #394039; border: none; } QCheckBox::indicator { width: 15px; height: 15px; }");
            completedBox->setToolTip("Mark this task completed or open");

            QPushButton *unlinkButton = new QPushButton(QString::fromUtf8("×"));
            unlinkButton->setToolTip("Remove from project (keep task in Planner)");
            unlinkButton->setFixedSize(26, 26);
            unlinkButton->setCursor(Qt::PointingHandCursor);
            unlinkButton->setStyleSheet("QPushButton { border: none; background: transparent; color: #8CA08C; font-size: 19px; } QPushButton:hover { color: #394039; }");
            taskRow->addWidget(completedBox, 1);
            taskRow->addWidget(unlinkButton);
            cardLayout->addLayout(taskRow);

            connect(completedBox, &QCheckBox::toggled, this, [this, i](bool checked)
            {
                taskManager.updateTaskStatus(i, checked);
            });
            connect(unlinkButton, &QPushButton::clicked, this, [this, i]()
            {
                taskManager.updateTaskProject(i, -1);
            });
        }

        if (total == 0)
        {
            QLabel *none = new QLabel("No tasks assigned yet.");
            none->setStyleSheet("font-size: 14px; color: #8CA08C; border: none;");
            cardLayout->addWidget(none);
        }

        connect(addTaskButton, &QPushButton::clicked, this, [this, projectId]()
        {
            QStringList options = { "Create new task" };
            QList<int> availableIndices;
            const std::vector<Task>& all = taskManager.getTask();
            for (int i = 0; i < static_cast<int>(all.size()); ++i)
            {
                if (all[i].getProjectId() == -1)
                {
                    availableIndices.append(i);
                    options.append(all[i].getTitle() + " (task #" + QString::number(i + 1) + ")");
                }
            }

            bool ok = false;
            QString choice = QInputDialog::getItem(
                this, "Add Project Task", "Create a task or assign an existing unassigned task:",
                options, 0, false, &ok
            );
            if (ok == false)
            {
                return;
            }

            if (choice == options.first())
            {
                TaskDialog dialog;
                if (dialog.exec() != QDialog::Accepted)
                {
                    return;
                }

                Task newTask(
                    dialog.getTitle(), dialog.getCategory(), dialog.getPriority(),
                    dialog.getDueDate(), dialog.isCompleted()
                );
                newTask.setProjectId(projectId);
                taskManager.addTask(newTask);
            }
            else
            {
                const int selected = options.indexOf(choice) - 1;
                if (selected >= 0 && selected < availableIndices.size())
                {
                    taskManager.updateTaskProject(availableIndices[selected], projectId);
                }
            }
        });

        connect(projectCard->editButton, &QPushButton::clicked, this, [this, projectId]()
        {
            const std::vector<Project>& currentProjects = projectManager.getProjects();
            for (int projectIndex = 0; projectIndex < currentProjects.size(); ++projectIndex)
            {
                const Project& p = currentProjects[projectIndex];
                if (p.getId() != projectId)
                {
                    continue;
                }
                ProjectDialog dialog(p);
                if (dialog.exec() == QDialog::Accepted)
                {
                    projectManager.updateProject(projectId, dialog.getProjectTitle(), dialog.getProjectDescription());
                }
                return;
            }
        });

        connect(projectCard->deleteButton, &QPushButton::clicked, this, [this, projectId]()
        {
            if (QMessageBox::question(
                this, "Delete Project",
                "Delete this project? Its tasks will remain in Planner.",
                QMessageBox::Yes | QMessageBox::No, QMessageBox::No
            ) == QMessageBox::Yes)
            {
                deleteProject(projectId);
            }
        });

        projectsListLayout->addWidget(projectCard);
    }
    projectsListLayout->addStretch();
}
