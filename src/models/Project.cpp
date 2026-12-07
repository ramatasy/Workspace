#include "Project.h"

Project::Project(QString title, QString description, int id) : title(title), description(description), id(id)
{

}

QString Project::getTitle() const
{
    return title;
}

QString Project::getDescription() const
{
    return description;
}
int Project::getId() const
{
    return id;
}

void Project::setTitle(QString newTitle)
{
    title = newTitle;
}

void Project::setDescription(QString newDescription)
{
    description = newDescription;
}
