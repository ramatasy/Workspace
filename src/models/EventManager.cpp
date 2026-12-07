#include "EventManager.h"
#include <algorithm>


void EventManager::addEvent(const Event& event)
{
    events.push_back(event);
    emit eventsChanged();
}

const std::vector<Event>& EventManager::getEvents() const
{
    return events;
}

std::vector<Event> EventManager::getEventsForDate(const QDate& date) const
{
    std::vector<Event> eventVector;

    for(int i = 0; i < events.size(); i++)
    {
        if(events[i].getDate() == date)
        {
            eventVector.push_back(events[i]);
        }
    }

    return eventVector;
}


std::vector<Event> EventManager::getUpcomingEvents() const
{
    std::vector<Event> upcomingEvents;

    for (int i = 0; i < events.size(); ++i)
    {
        if (events[i].getDate() >= QDate::currentDate())
        {
            upcomingEvents.push_back(events[i]);
        }
    }

    std::sort(upcomingEvents.begin(), upcomingEvents.end(), [](const Event& a, const Event& b)
    {
        if (a.getDate() != b.getDate())
        {
            return a.getDate() < b.getDate();
        }

        return a.getStartTime() < b.getStartTime();
    });

    if (upcomingEvents.size() > 4)
    {
        upcomingEvents.erase(upcomingEvents.begin() + 4, upcomingEvents.end());
    }

    return upcomingEvents;
}

void EventManager::updateEvent(int index, const Event& updatedEvent)
{
    if (index >= 0 && index < events.size())
    {
        events[index] = updatedEvent;
        emit eventsChanged();
    }
}

bool EventManager::deleteEvent(int index)
{
    if (index >= 0 && index < events.size())
    {
        events.erase(events.begin() + index);
        emit eventsChanged();
        return true;
    }

    return false;
}


std::vector<int> EventManager::getUpcomingEventIndices() const
{
    std::vector<int> indices;

    for (int i = 0; i < events.size(); ++i)
    {
        if (events[i].getDate() >= QDate::currentDate())
        {
            indices.push_back(i);
        }
    }

    std::sort(indices.begin(), indices.end(), [this](int a, int b)
    {
        if (events[a].getDate() != events[b].getDate())
        {
            return events[a].getDate() < events[b].getDate();
        }

        return events[a].getStartTime() < events[b].getStartTime();
    });

    if (indices.size() > 4)
    {
        indices.resize(4);
    }

    return indices;
}
