#pragma once
#include <vector>
#include "Event.h"
#include <QObject>

class EventManager : public QObject
{
    Q_OBJECT

signals:
    void eventsChanged();

private:
    std::vector<Event> events;

public:
    void addEvent(const Event& event);
    const std::vector<Event>& getEvents() const;
    std::vector<Event> getEventsForDate(const QDate& date) const;
    std::vector<Event> getUpcomingEvents() const;
    void updateEvent(int index, const Event& updatedEvent);
    bool deleteEvent(int index);
    std::vector<int> getUpcomingEventIndices() const;
};