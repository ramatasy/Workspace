#pragma once

#include <QWidget>
#include <QDateTime>
#include <QJsonObject>

class TaskManager;
class HabitManager;
class EventManager;
class ProjectManager;
class QScrollArea;
class QLineEdit;
class QPushButton;
class QVBoxLayout;

// Offline command assistant. Uses the same managers as Planner/Dashboard.
class WorkspaceAssistant : public QWidget
{
public:
    explicit WorkspaceAssistant(TaskManager& tasks, HabitManager& habits,
                                EventManager& events, ProjectManager& projects, QWidget* parent = nullptr);

private:
    TaskManager& tasks;
    HabitManager& habits;
    EventManager& events;

    ProjectManager& projects;
    QVBoxLayout* messages = nullptr;
    QScrollArea* historyView = nullptr;
    QLineEdit* messageInput = nullptr;
    QPushButton* sendButton = nullptr;
    QPushButton* toggleButton = nullptr;
    QPushButton* expandButton = nullptr;
    QPushButton* approveButton = nullptr;
    QPushButton* cancelButton = nullptr;
    QWidget* chatBody = nullptr;
    QVBoxLayout* bodyHost = nullptr;

    QJsonObject pendingAction;
    QDateTime sessionStart = QDateTime::currentDateTimeUtc();
    bool expanded = false;

    void toggleChat();
    void openLargeView();
    void showCommands();
    void ask(const QString& message);
    void runCommand(const QString& command);
    void showMessage(const QString& speaker, const QString& message);
    void proposeAction(const QJsonObject& action, const QString& description);
    void approveAction();
    void cancelAction();
    void refreshActionButtons();
    void resetOldSession();
    int findTask(const QString& name, bool completedOnly = false) const;
    int findHabit(const QString& name) const;
};
