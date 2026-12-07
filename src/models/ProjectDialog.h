
#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QString>

#include "Project.h"

class ProjectDialog : public QDialog
{
private:
    QLineEdit* projectTitle;
    QTextEdit* projectDescription;

    QPushButton* saveButton;
    QPushButton* cancelButton;

    void validateAndSave();

public:
    ProjectDialog();
    ProjectDialog(const Project& project);

    QString getProjectTitle() const;
    QString getProjectDescription() const;
};
