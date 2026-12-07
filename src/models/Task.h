#pragma once
#include <QString>
#include <QDate>



class Task
{
    private:
    QString title;
    QString category;
    QString priority;
    QDate dueDate;
    bool completed;
    QDate completedDate;
    int projectId = -1;


    public:
    Task(QString title, QString category, QString priority, QDate dueDate, bool completed, QDate completedDate = QDate());
    QString getTitle() const;
    QString getCategory() const;
    QString getPriority() const;
    QDate getDueDate() const;
    bool getCompleted() const;
    QDate getCompletedDate() const;
    void setTitle(QString newTitle);
    void setCategory(QString newCategory);
    void setPriority(QString newPriority);
    void setDueDate(QDate newDueDate);
    void setCompleted(bool newCompleted);
    int getProjectId() const;
    void setProjectId(int id);
};