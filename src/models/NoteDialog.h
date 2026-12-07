#pragma once
#include "Note.h"
#include <QDialog>
#include <QLineEdit>
#include <QTextEdit>
#include <QString>
#include <QPushButton>

class NoteDialog : public QDialog
{
    private: 
    QLineEdit *notesTitle;
    QTextEdit *notesContent;
    QPushButton *saveButton;
    void saveNote();

    public:
    NoteDialog();
    NoteDialog(const Note& note);
    QString getTitle() const;
    QString getContent() const;
};