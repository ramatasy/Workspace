
#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QWidget>
#include <QString>
#include <QPushButton>
#include "Habit.h"

class HabitDialog : public QDialog
{
private:
    QLineEdit *nameInput;
    QPushButton *saveButton;

    void addHabit();

public:
    HabitDialog(QWidget *parent = nullptr);
    HabitDialog(const Habit& habit, QWidget *parent = nullptr);

    QString getName() const;
};
