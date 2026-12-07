#pragma once
#include <vector>
#include "Project.h"
#include <QObject>

class ProjectManager : public QObject
{
    Q_OBJECT
    signals:
    void projectsChanged();

    private:
    std::vector<Project> projects;
    int nextProjectId = 0;

    public:
    ProjectManager();
    const std::vector<Project>& getProjects() const;
    int getNextProjectId() const;
    void addProject(QString title, QString description);
    void deleteProject(int id);
    void updateProject(int id, QString title, QString description);
    void restoreProject(const Project &project);
    void setNextProjectId(int nextId);
};