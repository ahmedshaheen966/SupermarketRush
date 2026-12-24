#ifndef COUNTER_H
#define COUNTER_H

#include "Eyad_Engine/CounterTypes.h"
#include "Ahmed_DataStructures/LinkedQueue.h"

class Customer;

class Counter {
private:
    int         number;
    CounterType type;
    int         openTime;
    int         breakAfter;
    int         breakDuration;

    CounterState state;
    Customer*    current;
    int          serviceEnd;
    int          breakEnd;
    int          servedSinceBreak;

    LinkedQueue<Customer*> line;
    Customer* incoming = nullptr;   // switched customer walking to this counter
    int arrivalTime = -1;

    Counter(const Counter&);
    Counter& operator=(const Counter&);

public:
    Counter(int number, CounterType type, int openTime, int breakAfter, int breakDuration);

    int         getNumber() const        { return number; }
    CounterType getType() const          { return type; }
    int         getOpenTime() const      { return openTime; }
    int         getBreakAfter() const    { return breakAfter; }
    int         getBreakDuration() const { return breakDuration; }

    CounterState getState() const        { return state; }
    bool isOpen() const                  { return state != NOT_OPEN; }
    bool isFree() const                  { return state == FREE && !incoming; }
    Customer* getIncoming() const        { return incoming; }
    int  getArrivalTime() const          { return arrivalTime; }
    void reserve(Customer* c, int t)     { incoming = c; arrivalTime = t; }
    void clearIncoming()                 { incoming = nullptr; arrivalTime = -1; }
    bool isBusy() const                  { return state == BUSY; }
    bool isOnBreak() const               { return state == ON_BREAK; }
    Customer* getCurrentCustomer() const { return current; }
    int  getServiceEnd() const           { return serviceEnd; }
    int  getBreakEnd() const             { return breakEnd; }

    bool openIfDue(int t);
    bool endBreakIfDue(int t);
    bool beginService(Customer* c, int finishTime);
    bool isServiceDue(int t) const;
    Customer* finishService(int t);

    LinkedQueue<Customer*>&       getLine()       { return line; }
    const LinkedQueue<Customer*>& getLine() const { return line; }

    bool isExpressCounter() const                  { return type == EXPRESS_COUNTER; }
    LinkedQueue<Customer*>&       getQueue()       { return line; }
    const LinkedQueue<Customer*>& getQueue() const { return line; }

    int getLoad() const;

    void printStatus() const;
};

#endif
