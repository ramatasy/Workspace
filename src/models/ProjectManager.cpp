#include "ProjectManager.h"

ProjectManager::ProjectManager()
{

}

const std::vector<Project>& ProjectManager::getProjects() const
{
    return projects;
}

int ProjectManager::getNextProjectId() const
{
    return nextProjectId;
}

void ProjectManager::addProject(QString title, QString description)
{
    Project newProject(title, description, nextProjectId);
    projects.push_back(newProject);
    nextProjectId++;
    emit projectsChanged();
}

void ProjectManager::deleteProject(int id)
{
        for (int i = 0; i < projects.size(); ++i)
        {
            if (id == projects[i].getId())
            {
                projects.erase(projects.begin() + i);
                emit projectsChanged();
                return;
            }
        }
}

void ProjectManager::updateProject(int id, QString title, QString description)
{
    for (int i = 0; i < projects.size(); ++i)
        {
            if (id == projects[i].getId())
            {
                projects[i].setTitle(title);
                projects[i].setDescription(description);
                emit projectsChanged();
                return;
            }
        }
}

void ProjectManager::restoreProject(const Project &project)
{
    projects.push_back(project);
}

void ProjectManager::setNextProjectId(int nextId)
{
    nextProjectId = nextId;
}
