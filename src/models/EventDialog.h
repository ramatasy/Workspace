#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QDate>
#include <QDateEdit>
#include <QTime>
#include <QTimeEdit>
#include <QTextEdit>
#include <QString>
#include "Event.h"
#include <QPushButton>

class EventDialog : public QDialog
{
    private:
    QLineEdit *eventTitle;
    QDateEdit *eventDate;
    QTimeEdit *eventStartTime;
    QTimeEdit *eventEndTime;
    QTextEdit *eventDescription;
    QPushButton *saveButton;

    void addEvent();

    public:
    EventDialog();
    EventDialog(const Event& event);
    QString getEventTitle() const;
    QDate getEventDate() const;
    QTime getEventStartTime() const;
    QTime getEventEndTime() const;
    QString getEventDescription() const;
};