#pragma once
#include <QString>

class Note
{
    private: 
    QString title;
    QString content;

    public:
    Note(QString title, QString content);
    QString getTitle() const;
    QString getContent() const;
    void setTitle(QString newTitle);
    void setContent(QString newContent);
};