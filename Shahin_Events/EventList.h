#ifndef EVENT_LIST_H
#define EVENT_LIST_H

#include "Ahmed_DataStructures/LinkedQueue.h"
#include "Shahin_Events/Event.h"

class EventList {
private:
    LinkedQueue<Event*> events;

    EventList(const EventList&) = delete;
    EventList& operator=(const EventList&) = delete;

public:
    EventList() = default;

    ~EventList() {
        destroyAll();
    }

    bool isEmpty() const {
        return events.isEmpty();
    }

    int size() const {
        return events.size();
    }

    void enqueue(Event* e) {
        if (!e) return;
        events.enqueue(e);
    }

    int nextTimestamp() const {
        Event* event = nullptr;
        if (!events.front(event)) return -1;
        return event->getTimestamp();
    }

    Event* dequeue() {
        Event* event = nullptr;
        events.dequeue(event);
        return event;
    }

    int destroyAll() {
        int deleted = 0;
        while (!events.isEmpty()) {
            Event* event = nullptr;
            events.dequeue(event);
            delete event;
            ++deleted;
        }
        return deleted;
    }
};

#endif
