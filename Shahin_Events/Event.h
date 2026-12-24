#ifndef EVENT_H
#define EVENT_H

struct SimContext;

class Event {
protected:
    int timestamp;

public:
    Event(int time);
    virtual ~Event();

    int getTimestamp() const;
    virtual void execute(SimContext& context) = 0;
};

#endif
