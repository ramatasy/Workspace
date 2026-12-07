#include "Note.h"

Note::Note(QString title, QString content) : title(title), content(content)
{

}

QString Note::getTitle() const
{
    return title;
}

QString Note::getContent() const
{
    return content;
}

void Note::setTitle(QString newTitle)
{
    title = newTitle;
}

void Note::setContent(QString newContent)
{
    content = newContent;
}