#pragma once
#include <QString>

class Project
{
    private:
    QString title;
    QString description;
    int id;

    public:
    Project(QString title, QString description, int id);
    QString getTitle() const;
    QString getDescription() const;
    int getId() const;
    void setTitle(QString newTitle);
    void setDescription(QString newDescription);
};