#include "NoteManager.h"

void NoteManager::addNote(const Note &note)
{
    notes.push_back(note);
    emit notesChanged();
}

const std::vector<Note>& NoteManager::getNote() const
{
    return notes;
}

bool NoteManager::deleteNote(int index)
{
    if (index >= 0 && index < notes.size())
    {
        notes.erase(notes.begin() + index);
        emit notesChanged();
        return true;
    }

    return false;
}

void NoteManager::updateNote(int index, const Note& updatedNote)
{
    if (index >= 0 && index < notes.size())
    {
        notes[index] = updatedNote;
        emit notesChanged();
    }
}