#include "WorkspaceAssistant.h"

#include "../models/TaskManager.h"
#include "../models/HabitManager.h"
#include "../models/EventManager.h"
#include "../models/Task.h"
#include "../models/Habit.h"
#include "../models/Event.h"
#include "../models/TaskDialog.h"
#include "../models/HabitDialog.h"
#include "../models/EventDialog.h"

#include <QDate>
#include <QDialog>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include "../models/ProjectManager.h"
#include "../models/ProjectDialog.h"
#include <QMessageBox>
#include <QRegularExpression>
#include <QScrollBar>
#include <QInputDialog>
#include <QStringList>
#include <QSizePolicy>
#include <QTime>
#include <QScrollArea>
#include <QFrame>
#include <QPair>
#include <memory>

namespace ProjectCommands {
inline QStringList names() {
    return {"Show projects", "Add project", "Add project task", "Edit project", "Delete project"};
}

inline QString normalize(QString text) {
    text = text.toLower().replace('_', ' ').simplified();
    if (text == "projects" || text == "zeige projekte") return "show projects";
    if (text == "projekt erstellen" || text == "new project") return "add project";
    if (text == "projektaufgabe hinzufügen") return "add project task";
    if (text == "projekt bearbeiten") return "edit project";
    if (text == "projekt löschen") return "delete project";
    return text;
}

inline QString execute(QString cmd, ProjectManager& pm, TaskManager& tm, QWidget* parent) {
    const auto projects = pm.getProjects();
    if (cmd == "add project") {
        ProjectDialog d;
        if (d.exec() != QDialog::Accepted) return {};
        const auto title = d.getProjectTitle().trimmed();
        if (title.isEmpty()) return "Please enter a project title.";
        pm.addProject(title, d.getProjectDescription());
        return "Project added: " + title;
    }
    if (projects.empty()) return "No projects yet. Choose Add project to get started.";
    if (cmd == "show projects") {
        QStringList lines;
        for (const auto& p : projects) {
            int done = 0;
            QStringList rows;
            for (const auto& t : tm.getTask()) {
                if (t.getProjectId() != p.getId()) continue;
                done += t.getCompleted() ? 1 : 0;
                rows << (t.getCompleted() ? QString("[x] ") : QString("[ ] ")) + t.getTitle();
            }
            lines << p.getTitle() + QString(" (%1/%2 completed)").arg(done).arg(rows.size());
            if (!p.getDescription().trimmed().isEmpty()) lines << p.getDescription();
            if (rows.isEmpty()) lines << "No tasks assigned.";
            else lines.append(rows);
            lines << "";
        }
        return lines.join('\n').trimmed();
    }
    QStringList choices;
    for (const auto& p : projects)
        choices << p.getTitle() + QString(" (#%1)").arg(p.getId());
    bool ok = false;
    const auto choice = QInputDialog::getItem(parent, "Projects", "Select project:",
                                             choices, 0, false, &ok);
    if (!ok || !choices.contains(choice)) return {};
    auto project = projects[choices.indexOf(choice)];
    const int id = project.getId();
    const auto title = project.getTitle();
    auto exists = [&] {
        for (const auto& p : pm.getProjects()) if (p.getId() == id) return true;
        return false;
    };
    if (!exists()) return "Project no longer exists.";
    if (cmd == "edit project") {
        ProjectDialog d(project);
        if (d.exec() != QDialog::Accepted) return {};
        const auto name = d.getProjectTitle().trimmed();
        if (name.isEmpty()) return "Please enter a project title.";
        if (!exists()) return "Project no longer exists.";
        pm.updateProject(id, name, d.getProjectDescription());
        return "Project updated: " + name;
    }
    if (cmd == "delete project") {
        if (QMessageBox::question(parent, "Delete project",
            "Delete \"" + title + "\"? Its tasks will remain in Planner.",
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) return {};
        if (!exists()) return "Project no longer exists.";
        for (int i = int(tm.getTask().size()) - 1; i >= 0; --i)
            if (tm.getTask()[i].getProjectId() == id) tm.updateTaskProject(i, -1);
        pm.deleteProject(id);
        return "Project deleted. Its tasks remain in Planner.";
    }
    if (cmd == "add project task") {
        QStringList options{"Create new task"};
        QList<int> indices;
        const auto& all = tm.getTask();
        for (int i = 0; i < int(all.size()); ++i) {
            if (all[i].getProjectId() != -1) continue;
            options << all[i].getTitle() + QString(" (task #%1)").arg(i+1);
            indices << i;
        }
        const auto selected = QInputDialog::getItem(parent, "Add project task",
            "Create a task or assign an existing task to " + title + ":", options, 0, false, &ok);
        if (!ok) return {};
        const auto pos = options.indexOf(selected);
        if (pos < 0) return {};
        if (pos == 0) {
            TaskDialog d;
            if (d.exec() != QDialog::Accepted) return {};
            if (!exists()) return "Project no longer exists.";
            Task task(d.getTitle(), d.getCategory(), d.getPriority(), d.getDueDate(), d.isCompleted());
            task.setProjectId(id);
            tm.addTask(task);
        } else {
            int i = indices[pos-1];
            const auto& current = tm.getTask();
            if (!exists() || i >= int(current.size()) || current[i].getProjectId() != -1 ||
                current[i].getTitle() + QString(" (task #%1)").arg(i+1) != selected)
                return "The list changed. Please select the task again.";
            tm.updateTaskProject(i,id);
        }
        return "Task added to " + title + ".";
    }
    return {};
}
}

namespace {
QString htmlSafe(QString text)
{
    return text.toHtmlEscaped().replace("\n", "<br>");
}
QString norm(QString s)
{
    return s.trimmed().toLower().simplified();
}
QString dateText(const QDate& d)
{
    return d.isValid() ? d.toString("dd.MM.yyyy") : QStringLiteral("kein Datum");
}
}

WorkspaceAssistant::WorkspaceAssistant(TaskManager& taskManager,
                                       HabitManager& habitManager,
                                       EventManager& eventManager,
                                       ProjectManager& projectManager,
                                       QWidget* parent)
    : QWidget(parent), tasks(taskManager), habits(habitManager), events(eventManager), projects(projectManager)
{
    setObjectName("workspaceAssistant");
    setStyleSheet(
        "QWidget#workspaceAssistant { background: #FFFFFF; border: none; }"
        "QPushButton { background: #E8EFE5; color: #394039; border: none; "
        "border-radius: 8px; padding: 9px 10px; font-size: 12px; }"
        "QPushButton:hover { background: #D7E4D2; }"
        "QLineEdit { background: #FFFFFF; border: 1px solid #DDE5DA; "
        "border-radius: 10px; padding: 10px; color: #394039; font-size: 12px; }"
        "QLineEdit:focus { border: 1px solid #8CA08C; }"
    );
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(6, 6, 6, 6);
    root->setSpacing(8);

    auto* header = new QHBoxLayout;
    toggleButton = new QPushButton(QString::fromUtf8("✨ Workspace Assistant  ▾"));
    toggleButton->setStyleSheet(
        "QPushButton { text-align: left; background: transparent; border: none; "
        "font-size: 15px; font-weight: 600; color: #394039; padding: 8px 4px; }"
        "QPushButton:hover { background: #F4F7F2; }"
    );
    expandButton = new QPushButton(QString::fromUtf8("⤢"));
    expandButton->setFixedSize(34, 34);
    expandButton->setToolTip("Open larger command window");
    expandButton->setStyleSheet(
        "QPushButton { background: #E8EFE5; color: #647264; border: none; "
        "border-radius: 8px; font-size: 17px; padding: 0px; }"
        "QPushButton:hover { background: #D7E4D2; }"
    );
    header->addWidget(toggleButton, 1);
    header->addWidget(expandButton);
    root->addLayout(header);

    bodyHost = new QVBoxLayout;
    root->addLayout(bodyHost);
    chatBody = new QWidget(this);
    auto* body = new QVBoxLayout(chatBody);
    body->setContentsMargins(0, 0, 0, 0);
    body->setSpacing(8);
    historyView = new QScrollArea(chatBody);
    historyView->setWidgetResizable(true);
    auto* canvas = new QWidget;
    canvas->setStyleSheet("background:#F7F9F6;");
    messages = new QVBoxLayout(canvas);
    messages->setAlignment(Qt::AlignTop);
    historyView->setWidget(canvas);
    auto* scroll = historyView->verticalScrollBar();
    connect(scroll, &QScrollBar::rangeChanged, scroll, [scroll](int,int end){scroll->setValue(end);});
    historyView->setMinimumHeight(120);
    historyView->setStyleSheet(
        "QScrollArea { background: #F7F9F6; border: 1px solid #E8EFE5; "
        "border-radius: 12px; padding: 10px; color: #394039; font-size: 12px; }"
        "QScrollBar:vertical { background: #F7F9F6; width: 7px; border: none; }"
        "QScrollBar::handle:vertical { background: #A8B9A2; border-radius: 3px; min-height: 25px; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }"
    );
    body->addWidget(historyView, 1);

    auto* quick = new QHBoxLayout;
    for (const auto& pair : {
             QPair<QString, QString>{"Show Tasks", "show_tasks"},
             {"Add Task", "add_task"},
             {"Complete", "complete_task"},
             {"All Commands", "all_commands"}})
    {
        auto* button = new QPushButton(pair.first);
        button->setStyleSheet("font-size: 13px; padding: 8px 5px; border-radius: 10px; background: #E8EFE5;");
        quick->addWidget(button);
        connect(button, &QPushButton::clicked, this, [this, command = pair.second]() {
            runCommand(command);
        });
    }
    body->addLayout(quick);

    auto* entry = new QHBoxLayout;
    messageInput = new QLineEdit(chatBody);
    messageInput->setPlaceholderText("Type a supported command...");
    sendButton = new QPushButton(QString::fromUtf8("➤"));
    sendButton->setFixedSize(40, 40);
    sendButton->setToolTip("Send command");
    sendButton->setStyleSheet(
        "QPushButton { background: #647264; color: #FFFFFF; border: none; "
        "border-radius: 10px; font-size: 18px; padding: 0px; }"
        "QPushButton:hover { background: #394039; }"
    );
    entry->addWidget(messageInput, 1);
    entry->addWidget(sendButton);
    body->addLayout(entry);

    auto* confirmations = new QHBoxLayout;
    approveButton = new QPushButton("Confirm");
    approveButton->setStyleSheet("background: #647264; color: white; padding: 9px; border-radius: 8px;");
    cancelButton = new QPushButton("Cancel");
    confirmations->addWidget(approveButton);
    confirmations->addWidget(cancelButton);
    body->addLayout(confirmations);
    approveButton->hide();
    cancelButton->hide();

    bodyHost->addWidget(chatBody);
    chatBody->hide();
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);
    showMessage("Assistant", "Welcome! Choose an action or type a supported command.\nSelect All Commands to see what I can do.");

    connect(toggleButton, &QPushButton::clicked, this, [this]() { toggleChat(); });
    connect(expandButton, &QPushButton::clicked, this, [this]() { openLargeView(); });
    connect(sendButton, &QPushButton::clicked, this, [this]() { ask(messageInput->text()); });
    connect(messageInput, &QLineEdit::returnPressed, this, [this]() { ask(messageInput->text()); });
    connect(approveButton, &QPushButton::clicked, this, [this]() { approveAction(); });
    connect(cancelButton, &QPushButton::clicked, this, [this]() { cancelAction(); });
}

void WorkspaceAssistant::toggleChat()
{
    expanded = !expanded;
    chatBody->setVisible(expanded);
    toggleButton->setText(expanded ? QString::fromUtf8("✨ Workspace Assistant  ▴")
                                   : QString::fromUtf8("✨ Workspace Assistant  ▾"));
    updateGeometry();
}

void WorkspaceAssistant::openLargeView()
{
    if (!expanded) toggleChat();
    bodyHost->removeWidget(chatBody);
    QDialog dialog(this);
    dialog.setWindowTitle("Workspace Assistant");
    dialog.resize(960, 700);
    dialog.setStyleSheet(styleSheet() + "QDialog {background:white;}");
    auto* layout = new QHBoxLayout(&dialog);
    auto* side = new QVBoxLayout;
    auto* caption = new QLabel("Available Commands");
    caption->setStyleSheet("font-size: 16px; font-weight: 600; color: #394039;");
    side->addWidget(caption);

    for (const auto& p : {
             QPair<QString, QString>{"Tasks", "tasks"},
             {"Events", "events"},
             {"Habits", "habits"},
             {"Projects", "projects"}})
    {
        auto* label = new QLabel(p.first);
        label->setStyleSheet("font-size: 13px; font-weight: 600; color: #647264;");
        side->addWidget(label);
        if (p.second == "tasks") {
            for (const auto& act : {QPair<QString,QString>{"Show open tasks","show_tasks"},{"Due today","today"},{"Add task","add_task"},{"Complete task","complete_task"},{"Reopen task","reopen_task"},{"Edit task","edit_task"},{"Delete task","delete_task"}}) {
                auto* b = new QPushButton(act.first);
                side->addWidget(b);
                connect(b,&QPushButton::clicked,this,[this,c=act.second](){runCommand(c);});
            }
        } else if (p.second == "events") {
            for (const auto& act : {QPair<QString,QString>{"Upcoming events","show_events"},{"Add event","add_event"},{"Edit event","edit_event"},{"Delete event","delete_event"}}) {
                auto* b = new QPushButton(act.first);
                side->addWidget(b);
                connect(b,&QPushButton::clicked,this,[this,c=act.second](){runCommand(c);});
            }
        } else if (p.second == "habits") {
            for (const auto& act : {QPair<QString,QString>{"Show habits","show_habits"},{"Add habit","add_habit"},{"Complete today","complete_habit"},{"Edit habit","edit_habit"},{"Delete habit","delete_habit"}}) {
                auto* b = new QPushButton(act.first);
                side->addWidget(b);
                connect(b,&QPushButton::clicked,this,[this,c=act.second](){runCommand(c);});
            }
        } else {
            for (const QString& name : ProjectCommands::names()) {
                auto* button = new QPushButton(name);
                side->addWidget(button);
                connect(button, &QPushButton::clicked, this, [this,name]{ runCommand(name); });
            }
        }
    }
    side->addStretch();
    auto* sideContainer = new QWidget(&dialog);
    sideContainer->setLayout(side);
    sideContainer->setStyleSheet("QPushButton {text-align:left; font-size:14px; padding:10px 12px;} QLabel {font-size:15px;}");
    // Scrollable command list on the left.
    auto* commandsScroll = new QScrollArea(&dialog);
    commandsScroll->setWidgetResizable(true);
    commandsScroll->setFrameShape(QFrame::NoFrame);
    commandsScroll->setWidget(sideContainer);
    commandsScroll->setFixedWidth(252);
    layout->addWidget(commandsScroll);
    chatBody->setParent(&dialog);
    chatBody->setMinimumHeight(400);
    layout->addWidget(chatBody, 1);
    chatBody->show();
    dialog.exec();
    layout->removeWidget(chatBody);
    chatBody->setParent(this);
    chatBody->setMinimumHeight(0);
    bodyHost->addWidget(chatBody);
    chatBody->show();
    updateGeometry();
}

void WorkspaceAssistant::showCommands()
{
    QDialog dialog(this);
    dialog.setWindowTitle("All Commands");
    dialog.resize(480, 500);
    auto* layout = new QVBoxLayout(&dialog);
    auto* description = new QLabel("Select a command. Review changes in the dialog or chat.");
    description->setWordWrap(true);
    description->setStyleSheet("color: #647264;");
    layout->addWidget(description);
    auto* area = new QScrollArea(&dialog);
    area->setWidgetResizable(true);
    area->setFrameShape(QFrame::NoFrame);
    auto* content = new QWidget;
    auto* cmds = new QVBoxLayout(content);
    const QList<QPair<QString, QString>> options = {
        {"TASKS", ""}, {"Show open tasks", "show_tasks"}, {"Due today / overdue", "today"},
        {"Search task", "search_tasks"}, {"Add task", "add_task"},
        {"Complete task", "complete_task"}, {"Reopen task", "reopen_task"},
        {"Edit task", "edit_task"}, {"Delete task", "delete_task"},
        {"HABITS", ""}, {"Show habits", "show_habits"}, {"Add habit", "add_habit"},
        {"Complete habit today", "complete_habit"}, {"Edit habit", "edit_habit"},
        {"Delete habit", "delete_habit"},
        {"EVENTS", ""}, {"Upcoming events", "show_events"}, {"Add event", "add_event"},
        {"Edit event", "edit_event"}, {"Delete event", "delete_event"},
        {"PROJECTS", ""}, {"Show projects","show_projects"}, {"Add project","add_project"},
        {"Add project task","add_project_task"}, {"Edit project","edit_project"}, {"Delete project","delete_project"}
    };
    for (const auto& opt : options) {
        if (opt.second.isEmpty()) {
            auto* label = new QLabel(opt.first);
            label->setStyleSheet("color: #647264; font-weight: 600; margin-top: 7px;");
            cmds->addWidget(label);
        } else {
            auto* b = new QPushButton(opt.first);
            b->setStyleSheet("text-align: left; padding: 9px; background: #E8EFE5; color: #394039;");
            cmds->addWidget(b);
            connect(b, &QPushButton::clicked, &dialog, [this, &dialog, c = opt.second]() {
                dialog.accept();
                runCommand(c);
            });
        }
    }
    cmds->addStretch();
    area->setWidget(content);
    layout->addWidget(area);
    dialog.exec();
}

void WorkspaceAssistant::showMessage(const QString& speaker, const QString& message)
{
    const bool isUser = speaker == "You";
    const QString background = isUser ? "#647264" : "#E8EFE5";
    const QString foreground = isUser ? "#FFFFFF" : "#394039";
    auto* row = new QWidget;
    auto* line = new QHBoxLayout(row);
    line->setContentsMargins(0,0,0,0);
    auto* bubble = new QLabel;
    QString rich = htmlSafe(message);
    rich.replace(QRegularExpression("\\b(All Commands|Confirm|Cancel|Projects|Tasks|Habits|Events)\\b"), "<b>\\1</b>");
    bubble->setTextFormat(Qt::RichText);
    bubble->setText(rich);
    bubble->setTextInteractionFlags(Qt::TextSelectableByMouse);
    bubble->setWordWrap(true);
    bubble->setMaximumWidth(420);
    bubble->setStyleSheet(QString("background:%1;color:%2;border:none;border-radius:16px;"
                                  "padding:12px 15px;font-size:16px;").arg(background,foreground));
    if (isUser) line->addStretch();
    line->addWidget(bubble);
    if (!isUser) line->addStretch();
    messages->addWidget(row);
}

void WorkspaceAssistant::resetOldSession()
{
    if (sessionStart.secsTo(QDateTime::currentDateTimeUtc()) < 24 * 3600) return;
    sessionStart = QDateTime::currentDateTimeUtc();
    while (auto* item = messages->takeAt(0)) {
        delete item->widget();
        delete item;
    }
    showMessage("Assistant", "New session started. Your saved Workspace data is unchanged.");
}

int WorkspaceAssistant::findTask(const QString& name, bool completedOnly) const
{
    int match = -1;
    for (int i = 0; i < static_cast<int>(tasks.getTask().size()); ++i) {
        const auto& task = tasks.getTask()[i];
        if (task.getTitle().compare(name, Qt::CaseInsensitive) == 0 &&
            (!completedOnly || task.getCompleted())) {
            if (match >= 0) return -1; // ambiguous duplicate
            match = i;
        }
    }
    return match;
}

int WorkspaceAssistant::findHabit(const QString& name) const
{
    int match = -1;
    for (int i = 0; i < static_cast<int>(habits.getHabits().size()); ++i) {
        if (habits.getHabits()[i].getName().compare(name, Qt::CaseInsensitive) == 0) {
            if (match >= 0) return -1;
            match = i;
        }
    }
    return match;
}

void WorkspaceAssistant::ask(const QString& message)
{
    const QString text = message.trimmed();
    if (text.isEmpty() || !pendingAction.isEmpty()) return;
    resetOldSession();
    messageInput->clear();
    showMessage("You", text);
    const QString lower = norm(text);
    if (lower == "help" || lower == "hilfe" || lower == "all commands" || lower == "befehle") {
        showCommands(); return;
    }
    if (lower == "show tasks" || lower == "show my tasks" || lower == "zeige aufgaben" ||
        lower == "zeige meine aufgaben" || lower == "zeige offene aufgaben") {
        runCommand("show_tasks"); return;
    }
    if (lower == "what's open today?" || lower == "was ist heute offen?" ||
        lower == "was steht heute an?" || lower == "today" || lower == "heute") {
        runCommand("today"); return;
    }
    if (lower == "show habits" || lower == "zeige habits" || lower == "zeige gewohnheiten") {
        runCommand("show_habits"); return;
    }
    if (lower == "show events" || lower == "zeige events" || lower == "zeige termine" ||
        lower == "welche termine stehen an?") {
        runCommand("show_events"); return;
    }
    if (ProjectCommands::names().contains(ProjectCommands::normalize(lower), Qt::CaseInsensitive)) {
        runCommand(lower);
        return;
    }
    if (lower == "suggest next step" || lower == "schlag mir eine aufgabe vor" ||
        lower == "womit soll ich anfangen?") {
        for (const auto& t : tasks.getTask()) {
            if (!t.getCompleted()) { showMessage("Assistant", "You could start with: " + t.getTitle()); return; }
        }
        showMessage("Assistant", "No open tasks found."); return;
    }

    for (const auto& p : {
             QPair<QString,QString>{"add task", "add_task"}, {"complete task", "complete_task"},
             {"reopen task", "reopen_task"}, {"edit task", "edit_task"},
             {"delete task", "delete_task"}, {"search task", "search_tasks"},
             {"add habit", "add_habit"}, {"complete habit", "complete_habit"},
             {"edit habit", "edit_habit"}, {"delete habit", "delete_habit"},
             {"add event", "add_event"}, {"edit event", "edit_event"},
             {"delete event", "delete_event"}}) {
        if (lower == p.first) { runCommand(p.second); return; }
    }

    if (lower.startsWith("add task:") || lower.startsWith("füge ") || lower.startsWith("füg ")) {
        QString title;
        if (lower.startsWith("add task:")) title = text.mid(9).trimmed();
        else if (lower.endsWith(" hinzu")) {
            int start = lower.startsWith("füge ") ? 5 : 4;
            title = text.mid(start, text.size() - start - 6).trimmed();
        }
        if (!title.isEmpty()) {
            // Quick add uses safe, predictable defaults. Use Add Task command for full details.
            proposeAction(QJsonObject{{"action", "quick_add_task"}, {"title", title}},
                          "Add task: " + title + " (Personal, Medium; no due date)?");
            return;
        }
    }
    if (lower.startsWith("complete task:") || lower.startsWith("erledige ")) {
        QString title = lower.startsWith("complete task:") ? text.mid(14).trimmed() : text.mid(9).trimmed();
        int i = findTask(title);
        if (i >= 0 && !tasks.getTask()[i].getCompleted()) {
            proposeAction(QJsonObject{{"action", "complete_task"}, {"index", i}, {"title", title}},
                          "Mark task completed: " + title + "?");
        } else showMessage("Assistant", "I couldn't identify one unfinished task with that exact title.");
        return;
    }
    showMessage("Assistant", "I understand supported commands only. Click All Commands to select an action.");
}

void WorkspaceAssistant::runCommand(const QString& command)
{
    if (!pendingAction.isEmpty()) return;
    resetOldSession();
    const QString projectCommand = ProjectCommands::normalize(command);
    if (ProjectCommands::names().contains(projectCommand, Qt::CaseInsensitive)) {
        const QString reply = ProjectCommands::execute(projectCommand, projects, tasks, chatBody->window());
        if (!reply.isEmpty()) showMessage("Assistant", reply);
        return;
    }
    if (command == "all_commands") { showCommands(); return; }
    if (command == "show_tasks" || command == "today") {
        QStringList found;
        for (const auto& t : tasks.getTask()) {
            if (t.getCompleted()) continue;
            if (command == "today" && (!t.getDueDate().isValid() || t.getDueDate() > QDate::currentDate())) continue;
            found << QString("• %1 — %2").arg(t.getTitle(), dateText(t.getDueDate()));
        }
        showMessage("Assistant", found.isEmpty() ? "No matching open tasks." : found.join("\n"));
        return;
    }
    if (command == "search_tasks") {
        bool ok = false;
        QString search = QInputDialog::getText(this, "Search Tasks", "Search term:", QLineEdit::Normal, "", &ok);
        if (!ok || search.trimmed().isEmpty()) return;
        QStringList found;
        for (const auto& t : tasks.getTask())
            if (t.getTitle().contains(search, Qt::CaseInsensitive)) found << t.getTitle();
        showMessage("Assistant", found.isEmpty() ? "No matching tasks." : found.join("\n"));
        return;
    }
    if (command == "show_habits") {
        QStringList found;
        for (const auto& h : habits.getHabits()) {
            found << QString("• %1 — %2").arg(h.getName(), h.isCompleted(QDate::currentDate()) ? "done today" : "open today");
        }
        showMessage("Assistant", found.isEmpty() ? "No habits yet." : found.join("\n"));
        return;
    }
    if (command == "show_events") {
        QStringList found;
        for (const auto& e : events.getUpcomingEvents()) {
            found << QString("• %1 — %2 (%3–%4)")
                .arg(e.getTitle(), dateText(e.getDate()), e.getStartTime().toString("HH:mm"), e.getEndTime().toString("HH:mm"));
        }
        showMessage("Assistant", found.isEmpty() ? "No upcoming events." : found.join("\n"));
        return;
    }
    if (command == "add_task" || command == "edit_task") {
        int index = -1;
        if (command == "edit_task") {
            QStringList names;
            for (const auto& t : tasks.getTask()) names << t.getTitle();
            if (names.isEmpty()) { showMessage("Assistant", "No tasks to edit."); return; }
            bool ok = false;
            const QString selected = QInputDialog::getItem(this, "Edit Task", "Choose task:", names, 0, false, &ok);
            if (!ok) return;
            index = names.indexOf(selected);
        }
        std::unique_ptr<TaskDialog> dialog;
        if (index < 0) dialog = std::make_unique<TaskDialog>();
        else dialog = std::make_unique<TaskDialog>(tasks.getTask()[index]);
        if (dialog->exec() != QDialog::Accepted) return;
        QJsonObject a{{"action", command}, {"index", index}, {"title", dialog->getTitle()},
                      {"category", dialog->getCategory()}, {"priority", dialog->getPriority()},
                      {"due", dialog->getDueDate().toString(Qt::ISODate)}, {"completed", dialog->isCompleted()}};
        if (index >= 0) a["original"] = tasks.getTask()[index].getTitle();
        proposeAction(a, QString("%1 task: %2?").arg(index < 0 ? "Create" : "Update", dialog->getTitle()));
        return;
    }
    if (command == "complete_task" || command == "reopen_task" || command == "delete_task") {
        QStringList names;
        QList<int> indices;
        for (int i = 0; i < static_cast<int>(tasks.getTask().size()); ++i) {
            const auto& t = tasks.getTask()[i];
            if (command == "complete_task" && t.getCompleted()) continue;
            if (command == "reopen_task" && !t.getCompleted()) continue;
            names << t.getTitle(); indices << i;
        }
        if (names.isEmpty()) { showMessage("Assistant", "No matching tasks."); return; }
        bool ok = false;
        QString selected = QInputDialog::getItem(this, "Select Task", "Choose task:", names, 0, false, &ok);
        if (!ok) return;
        int index = indices[names.indexOf(selected)];
        proposeAction(QJsonObject{{"action",command}, {"index", index}, {"title", tasks.getTask()[index].getTitle()}},
                      QString("%1: %2?").arg(command == "complete_task" ? "Complete task" : command == "reopen_task" ? "Reopen task" : "Delete task", selected));
        return;
    }
    if (command == "add_habit" || command == "edit_habit") {
        int index = -1;
        if (command == "edit_habit") {
            QStringList names;
            for (const auto& h : habits.getHabits()) names << h.getName();
            if (names.isEmpty()) { showMessage("Assistant", "No habits to edit."); return; }
            bool ok = false;
            QString selected = QInputDialog::getItem(this, "Edit Habit", "Choose habit:", names, 0, false, &ok);
            if (!ok) return;
            index = names.indexOf(selected);
        }
        std::unique_ptr<HabitDialog> dialog;
        if (index < 0) dialog = std::make_unique<HabitDialog>();
        else dialog = std::make_unique<HabitDialog>(habits.getHabits()[index]);
        if (dialog->exec() != QDialog::Accepted) return;
        QJsonObject a{{"action",command}, {"index",index}, {"name",dialog->getName()}};
        if (index >= 0) a["original"] = habits.getHabits()[index].getName();
        proposeAction(a, QString("%1 habit: %2?").arg(index < 0 ? "Create" : "Rename", dialog->getName()));
        return;
    }
    if (command == "complete_habit" || command == "delete_habit") {
        QStringList names;
        for (const auto& h : habits.getHabits()) names << h.getName();
        if (names.isEmpty()) { showMessage("Assistant", "No habits available."); return; }
        bool ok = false;
        QString selected = QInputDialog::getItem(this, "Select Habit", "Choose habit:", names, 0, false, &ok);
        if (!ok) return;
        int index = names.indexOf(selected);
        proposeAction(QJsonObject{{"action",command}, {"index", index}, {"name",selected}},
                      QString("%1: %2?").arg(command == "complete_habit" ? "Complete habit today" : "Delete habit", selected));
        return;
    }
    if (command == "add_event" || command == "edit_event") {
        int index = -1;
        if (command == "edit_event") {
            QStringList names;
            for (const auto& e : events.getEvents()) names << e.getTitle() + " — " + dateText(e.getDate());
            if (names.isEmpty()) { showMessage("Assistant", "No events to edit."); return; }
            bool ok = false;
            const QString selected = QInputDialog::getItem(this, "Edit Event", "Choose event:", names, 0, false, &ok);
            if (!ok) return;
            index = names.indexOf(selected);
        }
        std::unique_ptr<EventDialog> dialog;
        if (index < 0) dialog = std::make_unique<EventDialog>();
        else dialog = std::make_unique<EventDialog>(events.getEvents()[index]);
        if (dialog->exec() != QDialog::Accepted) return;
        QJsonObject a{{"action",command}, {"index",index}, {"title",dialog->getEventTitle()},
                      {"date",dialog->getEventDate().toString(Qt::ISODate)},
                      {"start",dialog->getEventStartTime().toString("HH:mm")},
                      {"end",dialog->getEventEndTime().toString("HH:mm")},
                      {"description",dialog->getEventDescription()}};
        if (index >= 0) {
            a["original"] = events.getEvents()[index].getTitle();
            a["original_date"] = events.getEvents()[index].getDate().toString(Qt::ISODate);
        }
        proposeAction(a, QString("%1 event: %2 (%3)?").arg(index < 0 ? "Create" : "Update", dialog->getEventTitle(), dateText(dialog->getEventDate())));
        return;
    }
    if (command == "delete_event") {
        QStringList names;
        for (const auto& e : events.getEvents()) names << e.getTitle() + " — " + dateText(e.getDate());
        if (names.isEmpty()) { showMessage("Assistant", "No events available."); return; }
        bool ok = false;
        QString selected = QInputDialog::getItem(this, "Delete Event", "Choose event:", names, 0, false, &ok);
        if (!ok) return;
        int index = names.indexOf(selected);
        proposeAction(QJsonObject{{"action",command}, {"index",index}, {"title",events.getEvents()[index].getTitle()},
                                   {"date",events.getEvents()[index].getDate().toString(Qt::ISODate)}},
                      "Delete event: " + selected + "?");
        return;
    }
    showMessage("Assistant", "This command is not available yet. Open All Commands for supported actions.");
}

void WorkspaceAssistant::proposeAction(const QJsonObject& action, const QString& description)
{
    pendingAction = action;
    showMessage("Assistant", description + "\nConfirm this change?");
    refreshActionButtons();
}

void WorkspaceAssistant::refreshActionButtons()
{
    const bool waiting = !pendingAction.isEmpty();
    approveButton->setVisible(waiting);
    cancelButton->setVisible(waiting);
    messageInput->setEnabled(!waiting);
    sendButton->setEnabled(!waiting);
}

void WorkspaceAssistant::approveAction()
{
    if (pendingAction.isEmpty()) return;
    const QJsonObject a = pendingAction;
    pendingAction = QJsonObject{};
    refreshActionButtons();
    const QString action = a.value("action").toString();
    const int index = a.value("index").toInt(-1);
    bool success = false;
    const auto taskStillMatches = [&]() {
        return index >= 0 && index < static_cast<int>(tasks.getTask().size()) &&
            tasks.getTask()[index].getTitle() == a.value("original").toString(a.value("title").toString());
    };
    const auto habitStillMatches = [&]() {
        return index >= 0 && index < static_cast<int>(habits.getHabits().size()) &&
            habits.getHabits()[index].getName() == a.value("original").toString(a.value("name").toString());
    };
    const auto eventStillMatches = [&]() {
        return index >= 0 && index < static_cast<int>(events.getEvents().size()) &&
            events.getEvents()[index].getTitle() == a.value("original").toString(a.value("title").toString()) &&
            events.getEvents()[index].getDate().toString(Qt::ISODate) == a.value("original_date").toString(a.value("date").toString());
    };

    if (action == "quick_add_task") {
        tasks.addTask(Task(a.value("title").toString(), "Personal", "Medium", QDate(), false));
        success = true;
    } else if (action == "add_task") {
        tasks.addTask(Task(a.value("title").toString(), a.value("category").toString(),
                           a.value("priority").toString(), QDate::fromString(a.value("due").toString(), Qt::ISODate),
                           a.value("completed").toBool()));
        success = true;
    } else if (action == "edit_task" && taskStillMatches()) {
        const Task& old = tasks.getTask()[index];
        const bool done = a.value("completed").toBool();
        QDate completedDate = old.getCompletedDate();
        if (done != old.getCompleted()) completedDate = done ? QDate::currentDate() : QDate();
        Task updated(a.value("title").toString(), a.value("category").toString(),
                                     a.value("priority").toString(), QDate::fromString(a.value("due").toString(), Qt::ISODate),
                                     done, completedDate);
        updated.setProjectId(old.getProjectId());
        tasks.updateTask(index, updated);
        success = true;
    } else if (action == "complete_task" && taskStillMatches()) {
        tasks.updateTaskStatus(index, true); success = true;
    } else if (action == "reopen_task" && taskStillMatches()) {
        tasks.updateTaskStatus(index, false); success = true;
    } else if (action == "delete_task" && taskStillMatches()) {
        tasks.deleteTask(index); success = true;
    } else if (action == "add_habit") {
        habits.addHabit(Habit(a.value("name").toString())); success = true;
    } else if (action == "edit_habit" && habitStillMatches()) {
        habits.updateHabit(index, a.value("name").toString()); success = true;
    } else if (action == "complete_habit" && habitStillMatches()) {
        habits.updateHabitStatus(index, QDate::currentDate(), true); success = true;
    } else if (action == "delete_habit" && habitStillMatches()) {
        habits.deleteHabit(index); success = true;
    } else if (action == "add_event") {
        events.addEvent(Event(a.value("title").toString(), QDate::fromString(a.value("date").toString(), Qt::ISODate),
                              QTime::fromString(a.value("start").toString(), "HH:mm"),
                              QTime::fromString(a.value("end").toString(), "HH:mm"),
                              a.value("description").toString()));
        success = true;
    } else if (action == "edit_event" && eventStillMatches()) {
        events.updateEvent(index, Event(a.value("title").toString(), QDate::fromString(a.value("date").toString(), Qt::ISODate),
                                        QTime::fromString(a.value("start").toString(), "HH:mm"),
                                        QTime::fromString(a.value("end").toString(), "HH:mm"),
                                        a.value("description").toString()));
        success = true;
    } else if (action == "delete_event" && eventStillMatches()) {
        events.deleteEvent(index); success = true;
    }
    showMessage("Assistant", success ? "Done. Workspace has been updated." : "No changes made. The selected item may have changed.");
}

void WorkspaceAssistant::cancelAction()
{
    pendingAction = QJsonObject{};
    refreshActionButtons();
    showMessage("Assistant", "Cancelled. No changes were made.");
}
