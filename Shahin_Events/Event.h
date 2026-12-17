// Owner: Shahin
// Task: Base Event Class (T7)
// File: Shahin_Events/Event.h

#ifndef EVENT_H
#define EVENT_H

class Event {
protected:
    int timestamp;

public:
    Event(int time);
    virtual ~Event();

    int getTimestamp() const;
    virtual void execute() = 0;
};

#endif
