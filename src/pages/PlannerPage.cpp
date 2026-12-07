#include "PlannerPage.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QHBoxLayout>
#include <QFrame>
#include <QDate>
#include "../models/Task.h"
#include <QCheckBox>
#include <QPushButton>
#include "../models/TaskDialog.h"
#include <QCalendarWidget>
#include <QTextCharFormat>
#include <QColor>
#include "../models/EventDialog.h"
#include "../models/HabitDialog.h"
#include <QGridLayout>
#include <QStringList>
#include <QProgressBar>
#include <QMessageBox>
#include <QPushButton>
#include <QHBoxLayout>
#include <QIcon>
#include <QSize>
#include <QEnterEvent>
#include "../models/NoteDialog.h"
#include <QScrollArea>
#include <QTextEdit>
#include <QDialog>
#include "../components/ExpandableText.h"
#include <QLocale>
#include <QPalette>
#include <QToolButton>
#include <QStyle>
#include <QPainter>
#include <QFontMetrics>
#include <QMenu>

class WorkspaceCalendar : public QCalendarWidget
{
public:
    using QCalendarWidget::QCalendarWidget;

protected:
    void paintCell(QPainter *painter,
        const QRect &rect,
        QDate date) const override
    {
        if (date.month() != monthShown() ||
            date.year() != yearShown())
        {
            painter->fillRect(rect, QColor("#FFFFFF"));
            return;
        }

        QCalendarWidget::paintCell(painter, rect, date);
    }
};

class TaskRow : public QWidget
{
public:
    QPushButton *editButton;
    QPushButton *deleteButton;

    TaskRow(QWidget *parent = nullptr) : QWidget(parent)
    {
        editButton = new QPushButton(this);
        deleteButton = new QPushButton(this);

        QIcon editIcon(":/icons/edit.svg");
        QIcon deleteIcon(":/icons/trash.svg");
        if (editIcon.pixmap(18, 18).isNull() == true)
        {
            editButton->setText(QStringLiteral("\u270E"));
        }
        else
        {
            editButton->setIcon(editIcon);
        }
        if (deleteIcon.pixmap(18, 18).isNull() == true)
        {
            deleteButton->setText(QStringLiteral("\u00D7"));
        }
        else
        {
            deleteButton->setIcon(deleteIcon);
        }

        editButton->setIconSize(QSize(18, 18));
        deleteButton->setIconSize(QSize(18, 18));

        editButton->setFixedSize(28, 28);
        deleteButton->setFixedSize(28, 28);

        editButton->setStyleSheet("border: none; background: transparent; color: #596D55; font-size: 19px;");
        deleteButton->setStyleSheet("border: none; background: transparent; color: #596D55; font-size: 19px;");

        editButton->hide();
        deleteButton->hide();
    }

protected:
    void enterEvent(QEnterEvent *event) override
    {
        editButton->show();
        deleteButton->show();

        QWidget::enterEvent(event);
    }

    void leaveEvent(QEvent *event) override
    {
        editButton->hide();
        deleteButton->hide();

        QWidget::leaveEvent(event);
    }
};

PlannerPage::PlannerPage(TaskManager& taskManager, HabitManager& habitManager, EventManager& eManager, NoteManager& nManager) : Aufgabensammlung(taskManager), dHabitManager(habitManager), manager(eManager), dNoteManager(nManager)
{
    QVBoxLayout *plannerLayout = new QVBoxLayout(this);
    plannerLayout->setContentsMargins(30, 25, 30, 30);
    plannerLayout->setSpacing(12);
    plannerLayout->setAlignment(Qt::AlignTop);

    // Einheitlicher Seitenkopf, identisch zu Dashboard und Projects.
    QHBoxLayout *headerLayout = new QHBoxLayout;
    QVBoxLayout *titleLayout = new QVBoxLayout;
    titleLayout->setContentsMargins(0, 0, 0, 0);
    titleLayout->setSpacing(2);

    QLabel *plannerTitle = new QLabel("Planner");
    plannerTitle->setStyleSheet("font-size: 32px; font-weight: bold; color: #394039");
    plannerTitle->setFixedHeight(43);
    QLabel *plannerSubtitle = new QLabel("Tasks, calendar, notes and routines in one place");
    plannerSubtitle->setStyleSheet("font-size: 16px; color: #8CA08C");
    plannerSubtitle->setFixedHeight(20);

    titleLayout->addWidget(plannerTitle);
    titleLayout->addWidget(plannerSubtitle);
    headerLayout->addLayout(titleLayout);
    headerLayout->addStretch();
    plannerLayout->addLayout(headerLayout);

    QVBoxLayout *plannerContentLayout = new QVBoxLayout;
    QHBoxLayout *topRowLayout = new QHBoxLayout;
    QHBoxLayout *bottomRowLayout = new QHBoxLayout;
    plannerContentLayout->addLayout(topRowLayout);
    plannerContentLayout->addLayout(bottomRowLayout);
    plannerContentLayout->setStretch(0, 3);
    plannerContentLayout->setStretch(1, 2);
    plannerLayout->addLayout(plannerContentLayout);

    //task Card
    QFrame *tasksCard = new QFrame;
    topRowLayout->addWidget(tasksCard);
    tasksCardLayout = new QVBoxLayout(tasksCard);
    tasksCardLayout->setContentsMargins(18, 18, 18, 18);
    tasksCard->setObjectName("tasksCard");
    tasksCard->setStyleSheet("#tasksCard { background-color: #FFFFFF; border: 1px solid #E5E5E5; border-radius: 12px; }");
    QLabel *tasksTitle = new QLabel("My Tasks");
    tasksTitle->setStyleSheet("font-size: 20px; font-weight: 650; color: #000000");

    //add task button
    QHBoxLayout *header = new QHBoxLayout;
    QPushButton *add = new QPushButton("+ Add Task");
    QObject::connect(add, &QPushButton::clicked, this, [this]()
    {
        TaskDialog addNew;
        if (addNew.exec() == QDialog::Accepted)
        {
            Task newTask(addNew.getTitle(), addNew.getCategory(), addNew.getPriority(), addNew.getDueDate(), addNew.isCompleted());
            Aufgabensammlung.addTask(newTask);
        }

    });
    add->setStyleSheet("font-size: 15px; background-color: #647264; color: #FFFFFF; border: 1px solid #DDE5DA; border-radius: 8px; padding: 10px 16px");
    header->addWidget(tasksTitle);
    header->addStretch();
    header->addWidget(add);
    tasksCardLayout->addLayout(header);

    QScrollArea *tasksScrollArea = new QScrollArea;
    tasksScrollArea->setWidgetResizable(true);
    tasksScrollArea->setFrameShape(QFrame::NoFrame);
    tasksScrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    tasksScrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    tasksScrollArea->setStyleSheet("QScrollArea { background-color: #FFFFFF; border: none; } QScrollBar:vertical { background-color: #F4F7F2; width: 7px; border: none; border-radius: 3px; } QScrollBar::handle:vertical { background-color: #A8B9A2; border-radius: 3px; min-height: 25px; } QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }");
    QWidget *tasksContainer = new QWidget;
    taskListLayout = new QVBoxLayout(tasksContainer);
    taskListLayout->setSpacing(12);
    taskListLayout->setAlignment(Qt::AlignTop);
    tasksScrollArea->setWidget(tasksContainer);
    tasksCardLayout->addWidget(tasksScrollArea, 1);
    refreshTasks();

    //calendar & upcoming events
    QVBoxLayout *rightColumnLayout = new QVBoxLayout;
    topRowLayout->addLayout(rightColumnLayout);

    QFrame *calendarCard = new QFrame;
    rightColumnLayout->addWidget(calendarCard);
    calendarCard->setObjectName("calendarCard");
    calendarCard->setStyleSheet("#calendarCard { background-color: #FFFFFF; border: 1px solid #E5E5E5; border-radius: 12px; }");
    QVBoxLayout *calendarLayout = new QVBoxLayout(calendarCard);
    QCalendarWidget *calendar = new WorkspaceCalendar;
    calendar->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
    calendar->setNavigationBarVisible(true);
    calendar->setLocale(QLocale(QLocale::English, QLocale::UnitedKingdom));

    QPalette calendarPalette = calendar->palette();
    calendarPalette.setColor(QPalette::Window, QColor("#FFFFFF"));
    calendarPalette.setColor(QPalette::Base, QColor("#FFFFFF"));
    calendarPalette.setColor(QPalette::Text, QColor("#394039"));
    calendarPalette.setColor(QPalette::WindowText, QColor("#394039"));
    calendarPalette.setColor(QPalette::ButtonText, QColor("#394039"));
    calendarPalette.setColor(QPalette::Highlight, QColor("#A8B9A2"));
    calendarPalette.setColor(QPalette::HighlightedText, QColor("#394039"));
    calendar->setPalette(calendarPalette);

    calendar->setStyleSheet("QCalendarWidget QAbstractItemView {color: #394039; background-color: #FFFFFF; selection-background-color: #A8B9A2; selection-color: #394039; font-size: 14px;} QCalendarWidget QWidget#qt_calendar_navigationbar {background-color: #FFFFFF;} QCalendarWidget QToolButton {color: #394039; font-size: 15px; font-weight: 600; background-color: transparent; border: none;} QCalendarWidget QSpinBox {color: #394039; background-color: #FFFFFF;}");

    QToolButton *monthButton =
        calendar->findChild<QToolButton*>("qt_calendar_monthbutton");

    if (monthButton != nullptr)
    {
        monthButton->setMinimumWidth(120);
        monthButton->setStyleSheet("QToolButton {color: #394039; font-size: 15px; font-weight: 600; padding: 4px 18px 4px 8px; border: none; background: transparent;} QToolButton::menu-indicator {subcontrol-origin: padding; subcontrol-position: right center;}");
    }

    QToolButton *previousButton =
        calendar->findChild<QToolButton*>("qt_calendar_prevmonth");

    QToolButton *nextButton =
        calendar->findChild<QToolButton*>("qt_calendar_nextmonth");

    if (previousButton != nullptr)
    {
        previousButton->setIcon(QIcon());
        previousButton->setText(QStringLiteral("\u276E"));
        previousButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
    }

    if (nextButton != nullptr)
    {
        nextButton->setIcon(QIcon());
        nextButton->setText(QStringLiteral("\u276F"));
        nextButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
    }

    QTextCharFormat headerFormat;
    headerFormat.setBackground(QColor("#F4F5F3"));
    headerFormat.setForeground(QColor("#394039"));
    calendar->setHeaderTextFormat(headerFormat);
    QTextCharFormat weekendFormat;
    weekendFormat.setForeground(QColor("#54df54"));
    calendar->setWeekdayTextFormat(Qt::Saturday, weekendFormat);
    calendar->setWeekdayTextFormat(Qt::Sunday, weekendFormat);
    QToolButton *monthMenuButton =
        calendar->findChild<QToolButton*>("qt_calendar_monthbutton");

    if (monthMenuButton != nullptr && monthMenuButton->menu() != nullptr)
    {
        monthMenuButton->menu()->setStyleSheet("QMenu {background-color: #FFFFFF; color: #394039; font-size: 14px; border: 1px solid #E5E5E5; border-radius: 6px; padding: 4px;} QMenu::item {color: #394039; padding: 6px 16px;} QMenu::item:selected {background-color: #E8EFE5; color: #394039; border-radius: 4px;}");
    }
    calendarLayout->addWidget(calendar);

    QFrame *eventCard = new QFrame;
    rightColumnLayout->addWidget(eventCard);
    eventCard->setObjectName("eventCard");
    eventCard->setStyleSheet("#eventCard { background-color: #FFFFFF; border: 1px solid #E5E5E5; border-radius: 12px; }");
    QVBoxLayout *eventLayout = new QVBoxLayout(eventCard);
    QLabel *eventText = new QLabel("Upcoming Events");
    eventText->setStyleSheet("font-size: 18px; font-weight: 600; color: #000000");

    //add event button
    QHBoxLayout *eventHeader = new QHBoxLayout;
    QPushButton *addEvent = new QPushButton("+ Add Event");
    QObject::connect(addEvent, &QPushButton::clicked, this, [this]()
    {
        EventDialog addNewEvent;
        if (addNewEvent.exec() == QDialog::Accepted)
        {
            Event newEvent(addNewEvent.getEventTitle(), addNewEvent.getEventDate(), addNewEvent.getEventStartTime(), addNewEvent.getEventEndTime(), addNewEvent.getEventDescription());
            manager.addEvent(newEvent);
            refreshEvents();
        }
    }
    );
    addEvent->setStyleSheet("font-size: 15px; background-color: #647264; color: #FFFFFF; border: 1px solid #DDE5DA; border-radius: 8px; padding: 10px 16px");
    eventHeader->addWidget(eventText);
    eventHeader->addStretch();
    eventHeader->addWidget(addEvent);
    eventLayout->addLayout(eventHeader);

    eventListLayout = new QGridLayout;
    eventListLayout->setHorizontalSpacing(8);
    eventListLayout->setVerticalSpacing(8);
    eventListLayout->setColumnStretch(0, 1);
    eventListLayout->setColumnStretch(1, 1);
    eventLayout->addLayout(eventListLayout);

    //Quick Notes and Routines&Habits Cards
    QFrame *notesCard = new QFrame;
    notesCard->setObjectName("notesCard");
    notesCard->setStyleSheet("#notesCard { background-color: #FFFFFF; border: 1px solid #E5E5E5; border-radius: 12px; }");
    bottomRowLayout->addWidget(notesCard);
    QVBoxLayout *notesLayout = new QVBoxLayout(notesCard);
    QLabel *notesTitle = new QLabel("Quick Notes");
    notesTitle->setStyleSheet("font-size: 18px; font-weight: 600; color: #000000");

    //add notes button
    QHBoxLayout *notesHeader = new QHBoxLayout;
    QPushButton *addNote = new QPushButton("+ Add Note");
    QObject::connect(addNote, &QPushButton::clicked, this, [this]()
    {
        NoteDialog addNewNote;
        if (addNewNote.exec() == QDialog::Accepted)
        {
            Note newNote(addNewNote.getTitle(), addNewNote.getContent());
            dNoteManager.addNote(newNote);
            refreshNotes();
        }
    }
    );
    addNote->setStyleSheet("font-size: 15px; background-color: #647264; color: #FFFFFF; border: 1px solid #DDE5DA; border-radius: 8px; padding: 10px 16px");
    notesHeader->addWidget(notesTitle);
    notesHeader->addStretch();
    notesHeader->addWidget(addNote);
    notesLayout->addLayout(notesHeader);

    QScrollArea *notesScrollArea = new QScrollArea;

    notesScrollArea->setWidgetResizable(true);
    notesScrollArea->setFrameShape(QFrame::NoFrame);
    notesScrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    notesScrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    notesScrollArea->setStyleSheet("QScrollArea {background-color: #FFFFFF; border: none;} QScrollBar:vertical {background-color: #F4F7F2; width: 7px; border: none; border-radius: 3px;} QScrollBar::handle:vertical {background-color: #A8B9A2; border-radius: 3px; min-height: 25px;} QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {height: 0px;}");

    QWidget *notesContainer = new QWidget;
    notesListLayout = new QGridLayout(notesContainer);
    notesListLayout->setContentsMargins(0, 0, 4, 0);
    notesListLayout->setHorizontalSpacing(8);
    notesListLayout->setVerticalSpacing(8);
    notesListLayout->setAlignment(Qt::AlignTop);
    notesListLayout->setColumnStretch(0, 1);
    notesListLayout->setColumnStretch(1, 1);
    notesScrollArea->setWidget(notesContainer);
    notesLayout->addWidget(notesScrollArea, 1);

    //routines
    QFrame *routineCard = new QFrame;
    routineCard->setObjectName("routineCard");
    routineCard->setStyleSheet("#routineCard { background-color: #FFFFFF; border: 1px solid #E5E5E5; border-radius: 12px; }");
    bottomRowLayout->addWidget(routineCard);
    QVBoxLayout *routineLayout = new QVBoxLayout(routineCard);
    QHBoxLayout *habitsHeaderLayout = new QHBoxLayout;
    routineLayout->addLayout(habitsHeaderLayout);
    QLabel *routineTitle = new QLabel("Routines & Habits");
    routineTitle->setStyleSheet("font-size: 18px; font-weight: 600; color: #000000");
    habitsHeaderLayout->addWidget(routineTitle);
    habitsHeaderLayout->addStretch();
    QPushButton *addHabitButton = new QPushButton("+ Add Habit");
    QObject::connect(addHabitButton, &QPushButton::clicked, this, [this]()
    {
        HabitDialog addNewHabit;
        if (addNewHabit.exec() == QDialog::Accepted)
        {
            Habit newHabit(addNewHabit.getName());
            dHabitManager.addHabit(newHabit);
        }
    }
    );
    addHabitButton->setStyleSheet("font-size: 15px; background-color: #647264; color: #FFFFFF; border: 1px solid #DDE5DA; border-radius: 8px; padding: 10px 16px");
    habitsHeaderLayout->addWidget(addHabitButton);

    QObject::connect(&dHabitManager, &HabitManager::habitsChanged, this, &PlannerPage::refreshHabits, Qt::QueuedConnection);

    habitsGridLayout = new QGridLayout;
    habitsGridLayout->setHorizontalSpacing(16);
    routineLayout->addLayout(habitsGridLayout, 1);
    habitsGridLayout->setVerticalSpacing(2);
    habitsGridLayout->setColumnStretch(0, 1);
    QLabel *habitLabel = new QLabel("Habit");
    habitLabel->setStyleSheet("font-size: 15px;");
    habitsGridLayout->addWidget(habitLabel, 0, 0);

    QStringList wochentage = {"M", "T", "W", "T", "F", "S", "S"};

    for (int i = 0; i < 7; ++i)
    {
        QLabel *dayLabel = new QLabel(wochentage[i]);
        dayLabel->setStyleSheet("font-size: 15px;");
        habitsGridLayout->addWidget(dayLabel, 0, i+1);
        dayLabel->setAlignment(Qt::AlignCenter);
    }

    QHBoxLayout *hLayout = new QHBoxLayout;
    routineLayout->addLayout(hLayout);
    QLabel *habitSubtitle = new QLabel("Weekly Progress");
    habitSubtitle->setStyleSheet("font-size: 18px; font-weight: 450; color: #394139");
    hLayout->addWidget(habitSubtitle);
    hLayout->addStretch();
    completedInfo = new QLabel(QString::number(dHabitManager.countCompletedWeek()) + "/" + QString::number(dHabitManager.countTotalHabit()));
    completedInfo->setStyleSheet("font-size: 18px; font-weight: 300; color: #394139");
    hLayout->addWidget(completedInfo);
    habitsBar = new QProgressBar;
    habitsBar->setStyleSheet("QProgressBar {background-color: #E8EFE5; border: none; border-radius: 4px; height: 8px;} QProgressBar::chunk {background-color: #9BAA96; border-radius: 4px;}");
    habitsBar->setRange(0, 100);
    if (total > 0)
    {
        progress = completed * 100 / total;
    }
    else
    {
        progress = 0;
    }
    habitsBar->setValue(progress);
    habitsBar->setTextVisible(false);
    routineLayout->addWidget(habitsBar);
    completed = dHabitManager.countCompletedWeek();
    total = dHabitManager.countTotalHabit();
    if (total > 0)
    {
        percentage = completed * 100 / total;
    }
    else
    {
        percentage = 0;
    }

    refreshHabits();

    bottomRowLayout->setStretch(0, 1);
    bottomRowLayout->setStretch(1, 1);

    eventLayout->addStretch();

    topRowLayout->setStretch(0, 1);
    topRowLayout->setStretch(1, 1);

    refreshEvents();

    refreshNotes();

    QObject::connect(&Aufgabensammlung, &TaskManager::tasksChanged, this, &PlannerPage::refreshTasks, Qt::QueuedConnection);
    QObject::connect(&dHabitManager, &HabitManager::habitsChanged, this, &PlannerPage::refreshHabits, Qt::QueuedConnection);
    QObject::connect(&manager, &EventManager::eventsChanged, this, &PlannerPage::refreshEvents, Qt::QueuedConnection);
    QObject::connect(&dNoteManager, &NoteManager::notesChanged, this, &PlannerPage::refreshNotes, Qt::QueuedConnection);
}

void PlannerPage::refreshHabits()
{
    for (int row = 1; row < habitsGridLayout->rowCount(); ++row)
    {
        habitsGridLayout->setRowStretch(row, 0);
    }

    while (habitsGridLayout->count() > 8)
    {
        QLayoutItem *item = habitsGridLayout->takeAt(8);

        if (item->widget() != nullptr)
        {
            delete item->widget();
        }

        delete item;
    }

    QDate today = QDate::currentDate();
    QDate monday = today.addDays(1- today.dayOfWeek());

    for (int i = 0; i < dHabitManager.getHabits().size(); ++i)
    {

        TaskRow *habitRow = new TaskRow;
        QHBoxLayout *rowLayout = new QHBoxLayout(habitRow);

        rowLayout->setContentsMargins(0, 0, 0, 0);
        rowLayout->setSpacing(8);

        QLabel *name = new QLabel(dHabitManager.getHabits()[i].getName());
        name->setStyleSheet("font-size: 16px;");

        rowLayout->addWidget(name);
        rowLayout->addStretch();

        rowLayout->addWidget(habitRow->editButton);
        rowLayout->addWidget(habitRow->deleteButton);

        const int gridRow = 2 * i + 2;
        QFrame *separator = new QFrame;
        separator->setFixedHeight(1);
        separator->setStyleSheet("background-color: #E5E5E5; border: none;");
        habitsGridLayout->addWidget(separator, gridRow - 1, 0, 1, 8);
        habitsGridLayout->setRowStretch(gridRow, 1);
        habitsGridLayout->addWidget(habitRow, gridRow, 0);

        QObject::connect(habitRow->editButton, &QPushButton::clicked, this, [this, i]()
        {
            HabitDialog editDialog(dHabitManager.getHabits()[i]);

            if (editDialog.exec() == QDialog::Accepted)
            {
                dHabitManager.updateHabit(i, editDialog.getName());
            }
        });

        QObject::connect(habitRow->deleteButton, &QPushButton::clicked, this, [this, i]()
        {
            QMessageBox::StandardButton answer = QMessageBox::question(
                this,
                "Delete Habit",
                "Are you sure you want to delete this habit?",
                QMessageBox::Yes | QMessageBox::No
            );

            if (answer == QMessageBox::Yes)
            {
                dHabitManager.deleteHabit(i);
            }
        });

        for (int l = 0; l < 7; ++l)
        {
            QDate day = monday.addDays(l);
            QCheckBox *checkBox = new QCheckBox;
            checkBox->setChecked(dHabitManager.getHabits()[i].isCompleted(day));
            checkBox->setEnabled(day <= today);
            QObject::connect(checkBox, &QCheckBox::toggled, this, [this, i, day](bool checked)
            {
                dHabitManager.updateHabitStatus(i, day, checked);
            });
            checkBox->setStyleSheet("QCheckBox { font-size: 16px; color: #000000; } QCheckBox::indicator { width: 16px; height: 16px; border: 1px solid #8CA08C; border-radius: 4px; background-color: #FFFFFF; } QCheckBox::indicator:checked { background-color: #596D55; border: 1px solid #596D55; image: url(:/icons/check.svg); }");
            habitsGridLayout->addWidget(checkBox, gridRow, l+1, Qt::AlignCenter);
        }
    }

    completedInfo->setText(QString::number(dHabitManager.countCompletedWeek()) + "/" + QString::number(dHabitManager.countTotalHabit()));
    completed = dHabitManager.countCompletedWeek();
    total = dHabitManager.countTotalHabit();
    if (total > 0)
    {
        progress = completed * 100 / total;
    }
    else
    {
        progress = 0;
    }
    habitsBar->setValue(progress);
}

void PlannerPage::refreshTasks()
{
    while (taskListLayout->count() > 0)
    {
        QLayoutItem *item = taskListLayout->takeAt(0);

        if (item->widget() != nullptr)
        {
            delete item->widget();
        }

        delete item;
    }

    for (int i = 0; i < Aufgabensammlung.getTask().size(); i++)
    {
        QCheckBox *checkBox = new QCheckBox(Aufgabensammlung.getTask()[i].getTitle());
        checkBox->setChecked(Aufgabensammlung.getTask()[i].getCompleted());
        connect(checkBox, &QCheckBox::toggled, this, [this, i](bool checked)
        {
            Aufgabensammlung.updateTaskStatus(i, checked);
        });
        checkBox->setStyleSheet("QCheckBox { font-size: 16px; color: #000000; } QCheckBox::indicator { width: 16px; height: 16px; border: 1px solid #8CA08C; border-radius: 4px; background-color: #FFFFFF; } QCheckBox::indicator:checked { background-color: #596D55; border: 1px solid #596D55; image: url(:/icons/check.svg); }");

        TaskRow *taskRow = new TaskRow;
        QHBoxLayout *rowLayout = new QHBoxLayout(taskRow);

        rowLayout->setContentsMargins(0, 0, 0, 0);
        rowLayout->setSpacing(8);

        QVBoxLayout *taskDetails = new QVBoxLayout;
        taskDetails->setContentsMargins(0, 0, 0, 0);
        taskDetails->setSpacing(3);
        taskDetails->addWidget(checkBox);
        QLabel *categoryLabel = new QLabel(Aufgabensammlung.getTask()[i].getCategory());
        categoryLabel->setStyleSheet("font-size: 13px; font-weight: 400; color: #8CA08C; background: transparent; border: none;");
        taskDetails->addWidget(categoryLabel);
        rowLayout->addLayout(taskDetails);
        rowLayout->addStretch();

        QWidget *buttonArea = new QWidget;
        QHBoxLayout *buttonLayout = new QHBoxLayout(buttonArea);

        buttonLayout->setContentsMargins(0, 0, 0, 0);
        buttonLayout->setSpacing(4);

        buttonLayout->addWidget(taskRow->editButton);
        buttonLayout->addWidget(taskRow->deleteButton);

        buttonArea->setFixedWidth(64);
        rowLayout->addWidget(buttonArea);

        taskListLayout->addWidget(taskRow);

        QObject::connect(taskRow->deleteButton, &QPushButton::clicked, this, [this, i]()
        {
            QMessageBox::StandardButton answer = QMessageBox::question(
                this,
                "Delete Task",
                "Are you sure you want to delete this task?",
                QMessageBox::Yes | QMessageBox::No
            );

            if (answer == QMessageBox::Yes)
            {
                Aufgabensammlung.deleteTask(i);
            }
        });

        QObject::connect(taskRow->editButton, &QPushButton::clicked, this, [this, i]()
        {
            const Task& task = Aufgabensammlung.getTask()[i];

            TaskDialog editDialog(task);

            if (editDialog.exec() == QDialog::Accepted)
            {
                bool completed = editDialog.isCompleted();

                QDate completedDate = task.getCompletedDate();

                if (completed != task.getCompleted())
                {
                    if (completed == true)
                    {
                        completedDate = QDate::currentDate();
                    }
                    else
                    {
                        completedDate = QDate();
                    }
                }

                Task updatedTask(editDialog.getTitle(), editDialog.getCategory(), editDialog.getPriority(), editDialog.getDueDate(), completed, completedDate);
                Aufgabensammlung.updateTask(i, updatedTask);
            }
        });
    }
}

void PlannerPage::refreshEvents()
{
    while (eventListLayout->count() > 0)
    {
        QLayoutItem *item = eventListLayout->takeAt(0);

        if (item->widget() != nullptr)
        {
            delete item->widget();
        }

        delete item;
    }

    std::vector<Event> upcomingEvents = manager.getUpcomingEvents();
    std::vector<int> eventIndices = manager.getUpcomingEventIndices();

    for (int i = 0; i < upcomingEvents.size(); ++i)
    {
        int eventIndex = eventIndices[i];

        TaskRow *eventWidget = new TaskRow;
        eventWidget->setObjectName("eventCard");
        eventWidget->setStyleSheet("QWidget#eventCard {background-color: #FFFFFF; border: 1px solid #E8EFE5; border-radius: 10px;}");

        QHBoxLayout *eventRow = new QHBoxLayout(eventWidget);
        eventRow->setContentsMargins(12, 12, 12, 12);
        eventRow->setSpacing(16);

        // Date box
        QFrame *dateBox = new QFrame;
        dateBox->setFixedSize(60, 65);
        dateBox->setStyleSheet("QFrame {background-color: #E7EEE3; border: 1px solid #8CA08C; border-radius: 6px;}");

        QVBoxLayout *dateLayout = new QVBoxLayout(dateBox);
        dateLayout->setContentsMargins(4, 6, 4, 6);
        dateLayout->setSpacing(0);

        QLabel *dayLabel = new QLabel(
            upcomingEvents[i].getDate().toString("dd")
        );
        dayLabel->setAlignment(Qt::AlignCenter);
        dayLabel->setStyleSheet("font-size: 19px; font-weight: 600; color: #394039; border: none; background: transparent;");

        QLabel *monthLabel = new QLabel(
            upcomingEvents[i].getDate().toString("MMM")
        );
        monthLabel->setAlignment(Qt::AlignCenter);
        monthLabel->setStyleSheet("font-size: 14px; font-weight: 500; color: #647264; border: none; background: transparent;");

        dateLayout->addWidget(dayLabel);
        dateLayout->addWidget(monthLabel);

        eventRow->addWidget(dateBox);

        // Event details
        QVBoxLayout *detailsLayout = new QVBoxLayout;
        detailsLayout->setSpacing(5);

        QLabel *titleLabel = new QLabel(
            upcomingEvents[i].getTitle()
        );
        titleLabel->setStyleSheet("font-size: 18px; font-weight: 600; color: #394039; border: none;");

        detailsLayout->addWidget(titleLabel);

        QString time =
            upcomingEvents[i].getStartTime().toString("HH:mm")
        + " - " +
        upcomingEvents[i].getEndTime().toString("HH:mm");

        QLabel *timeLabel = new QLabel(time);
        timeLabel->setStyleSheet("font-size: 15px; font-weight: 500; color: #8CA08C; border: none;");

        detailsLayout->addWidget(timeLabel);

        QString description = upcomingEvents[i].getDescription();

        if (description.trimmed().isEmpty() == false)
        {
            ExpandableText *descriptionPreview = new ExpandableText(
                upcomingEvents[i].getTitle(),
                description,
                2
            );

            detailsLayout->addWidget(descriptionPreview);
        }

        eventRow->addLayout(detailsLayout, 1);

        // Hover buttons
        QVBoxLayout *actionsLayout = new QVBoxLayout;

        actionsLayout->setSpacing(6);
        actionsLayout->setContentsMargins(0, 0, 0, 0);

        actionsLayout->addWidget(eventWidget->editButton);
        actionsLayout->addWidget(eventWidget->deleteButton);
        actionsLayout->addStretch();

        eventRow->addLayout(actionsLayout);

        // Edit Event
        QObject::connect(eventWidget->editButton, &QPushButton::clicked,
            this, [this, eventIndex]()
        {
            EventDialog editDialog(manager.getEvents()[eventIndex]);

            if (editDialog.exec() == QDialog::Accepted)
            {
                Event updatedEvent(
                    editDialog.getEventTitle(),
                    editDialog.getEventDate(),
                    editDialog.getEventStartTime(),
                    editDialog.getEventEndTime(),
                    editDialog.getEventDescription()
                );

                manager.updateEvent(eventIndex, updatedEvent);
            }
        });

        // Delete Event
        QObject::connect(eventWidget->deleteButton, &QPushButton::clicked,
            this, [this, eventIndex]()
        {
            QMessageBox::StandardButton answer = QMessageBox::question(
                this,
                "Delete Event",
                "Are you sure you want to delete this event?",
                QMessageBox::Yes | QMessageBox::No
            );

            if (answer == QMessageBox::Yes)
            {
                manager.deleteEvent(eventIndex);
            }
        });

        int row = i / 2;
        int column = i % 2;

        eventListLayout->addWidget(eventWidget, row, column);
    }
}

void PlannerPage::refreshNotes()
{
    while (notesListLayout->count() > 0)
    {
        QLayoutItem *item = notesListLayout->takeAt(0);

        if (item->widget() != nullptr)
        {
            delete item->widget();
        }

        delete item;
    }

    for (int i = 0; i < dNoteManager.getNote().size(); ++i)
    {
        TaskRow *noteWidget = new TaskRow;

        noteWidget->setObjectName("noteCard");
        noteWidget->setFixedHeight(165);

        noteWidget->setStyleSheet("QWidget#noteCard {background-color: #FFFFFF; border: 1px solid #E8EFE5; border-radius: 10px;}");

        QHBoxLayout *noteRow = new QHBoxLayout(noteWidget);
        noteRow->setContentsMargins(10, 10, 8, 10);
        noteRow->setSpacing(4);

        QVBoxLayout *detailsLayout = new QVBoxLayout;
        detailsLayout->setSpacing(5);

        QLabel *titleLabel = new QLabel(
            dNoteManager.getNote()[i].getTitle()
        );

        titleLabel->setStyleSheet("font-size: 16px; font-weight: 600; color: #394039; border: none; background: transparent;");

        titleLabel->setWordWrap(true);
        detailsLayout->addWidget(titleLabel);

        // Scrollable note content
        QTextEdit *contentEdit = new QTextEdit;

        contentEdit->setPlainText(
            dNoteManager.getNote()[i].getContent()
        );

        contentEdit->setReadOnly(true);
        contentEdit->setFrameShape(QFrame::NoFrame);
        contentEdit->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        contentEdit->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

        contentEdit->setStyleSheet("QTextEdit {background-color: transparent; border: none; color: #7B8579; font-size: 14px; padding: 0px;}");

        detailsLayout->addWidget(contentEdit, 1);
        noteRow->addLayout(detailsLayout, 1);

        // Action buttons
        QVBoxLayout *actionsLayout = new QVBoxLayout;

        actionsLayout->setContentsMargins(0, 0, 0, 0);
        actionsLayout->setSpacing(4);

        QPushButton *expandButton = new QPushButton("↗");
        expandButton->setFixedSize(28, 28);
        expandButton->setToolTip("Open Note");

        expandButton->setStyleSheet("QPushButton {border: none; background: transparent; color: #8CA08C; font-size: 19px;} QPushButton:hover {color: #394039;}");

        actionsLayout->addWidget(expandButton);
        actionsLayout->addWidget(noteWidget->editButton);
        actionsLayout->addWidget(noteWidget->deleteButton);
        actionsLayout->addStretch();

        noteRow->addLayout(actionsLayout);

        // Open expanded note
        QObject::connect(expandButton, &QPushButton::clicked,
            this, [this, i]()
        {
            QDialog preview(this);
            preview.setWindowTitle("View Note");
            preview.resize(520, 450);

            QVBoxLayout *previewLayout = new QVBoxLayout(&preview);

            QLabel *previewTitle = new QLabel(
                dNoteManager.getNote()[i].getTitle()
            );

            previewTitle->setStyleSheet("font-size: 22px; font-weight: 600; color: #394039;");

            previewLayout->addWidget(previewTitle);

            QTextEdit *previewContent = new QTextEdit;

            previewContent->setPlainText(
                dNoteManager.getNote()[i].getContent()
            );

            previewContent->setReadOnly(true);
            previewContent->setStyleSheet("QTextEdit {background-color: #FFFFFF; border: 1px solid #E8EFE5; border-radius: 8px; color: #647264; font-size: 16px; padding: 10px;}");

            previewLayout->addWidget(previewContent);

            QHBoxLayout *previewButtons = new QHBoxLayout;

            QPushButton *closeButton = new QPushButton("Close");
            QPushButton *editButton = new QPushButton("Edit Note");

            editButton->setStyleSheet("background-color: #647264; color: #FFFFFF; border: none; border-radius: 8px; padding: 10px 16px;");

            previewButtons->addStretch();
            previewButtons->addWidget(closeButton);
            previewButtons->addWidget(editButton);

            previewLayout->addLayout(previewButtons);

            QObject::connect(closeButton, &QPushButton::clicked,
                &preview, &QDialog::reject);

            QObject::connect(editButton, &QPushButton::clicked,
                &preview, &QDialog::accept);

            if (preview.exec() == QDialog::Accepted)
            {
                NoteDialog editDialog(dNoteManager.getNote()[i]);

                if (editDialog.exec() == QDialog::Accepted)
                {
                    Note updatedNote(
                        editDialog.getTitle(),
                        editDialog.getContent()
                    );

                    dNoteManager.updateNote(i, updatedNote);
                }
            }
        });

        // Edit Note
        QObject::connect(noteWidget->editButton, &QPushButton::clicked,
            this, [this, i]()
        {
            NoteDialog editDialog(dNoteManager.getNote()[i]);

            if (editDialog.exec() == QDialog::Accepted)
            {
                Note updatedNote(
                    editDialog.getTitle(),
                    editDialog.getContent()
                );

                dNoteManager.updateNote(i, updatedNote);
            }
        });

        // Delete Note
        QObject::connect(noteWidget->deleteButton, &QPushButton::clicked,
            this, [this, i]()
        {
            QMessageBox::StandardButton answer = QMessageBox::question(
                this,
                "Delete Note",
                "Are you sure you want to delete this note?",
                QMessageBox::Yes | QMessageBox::No
            );

            if (answer == QMessageBox::Yes)
            {
                dNoteManager.deleteNote(i);
            }
        });

        // Two columns
        int row = i / 2;
        int column = i % 2;

        notesListLayout->addWidget(noteWidget, row, column);
    }
}
