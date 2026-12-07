#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QDate>
#include <QCheckBox>
#include "Task.h"
#include <QPushButton>


class TaskDialog : public QDialog 
{
    private:
    QLineEdit *titleInput;
    QComboBox *categoryInput;
    QComboBox *priorityInput;
    QDateEdit *dueDateInput;
    QCheckBox *completedInput;
    QPushButton *saveButton;

    void addTask();

    public:
    TaskDialog();
    TaskDialog(const Task& task);
    QString getTitle() const;
    QString getCategory() const;
    QString getPriority() const;
    QDate getDueDate() const;
    bool isCompleted() const;
};