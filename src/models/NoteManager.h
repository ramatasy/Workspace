#pragma once
#include "Note.h"
#include <QObject>
#include <vector>

class NoteManager : public QObject
{
    Q_OBJECT
    signals:
    void notesChanged();

    private: 
    std::vector<Note> notes;

    public:
    void addNote(const Note &note);
    const std::vector<Note>& getNote() const;
    bool deleteNote(int index);
    void updateNote(int index, const Note& updatedNote);
};