// Owner: Eyad
// Task: Counter Class & State Machine (T6c + T16 - States, Breaks & Queue)
// File: Eyad_Engine/Counter.h

#ifndef COUNTER_H
#define COUNTER_H

#include "Eyad_Engine/CounterTypes.h"
#include "Ahmed_DataStructures/LinkedQueue.h"   // Ahmed T2

class Customer;                  // Khattab T6b -- only pointers are stored here

class Counter {
private:
    // ---- fixed data from the input file ----
    int         number;          // 1-based counter number (position in the file)
    CounterType type;            // Express / Standard
    int         openTime;        // OT
    int         breakAfter;      // BA : break after this many served customers (<=0 : never)
    int         breakDuration;   // BD

    // ---- changing data ----
    CounterState state;
    Customer*    current;        // customer in service (NULL unless BUSY)
    int          serviceEnd;     // finish time of the current service
    int          breakEnd;       // time at which the current break ends
    int          servedSinceBreak;  // customers SERVED since the last break

    LinkedQueue<Customer*> line;   // this counter's own queue of Regular customers

    Counter(const Counter&);             // a counter is never copied
    Counter& operator=(const Counter&);

public:
    Counter(int number, CounterType type, int openTime, int breakAfter, int breakDuration);

    // ---- fixed data ----
    int         getNumber() const        { return number; }
    CounterType getType() const          { return type; }
    int         getOpenTime() const      { return openTime; }
    int         getBreakAfter() const    { return breakAfter; }
    int         getBreakDuration() const { return breakDuration; }

    // ---- state queries ----
    CounterState getState() const        { return state; }
    bool isOpen() const                  { return state != NOT_OPEN; }
    bool isFree() const                  { return state == FREE; }
    bool isBusy() const                  { return state == BUSY; }
    bool isOnBreak() const               { return state == ON_BREAK; }
    Customer* getCurrentCustomer() const { return current; }
    int  getServiceEnd() const           { return serviceEnd; }
    int  getBreakEnd() const             { return breakEnd; }

    // ---- state transitions (T16). Each returns true only if it really changed state ----
    bool openIfDue(int t);                 // NOT_OPEN -> FREE   when t >= openTime
    bool endBreakIfDue(int t);             // ON_BREAK -> FREE   when t >= breakEnd
    bool beginService(Customer* c, int finishTime);   // FREE -> BUSY
    bool isServiceDue(int t) const;        // BUSY and t >= serviceEnd
    Customer* finishService(int t);        // BUSY -> FREE, or BUSY -> ON_BREAK if BA reached.
                                           // returns the customer that was served

    // ---- the counter's own queue (used by Khattab's joining / leave / escalation) ----
    LinkedQueue<Customer*>&       getLine()       { return line; }
    const LinkedQueue<Customer*>& getLine() const { return line; }

    // ---- compatibility helpers for Khattab's CheckoutRouter ----
    bool isExpressCounter() const                  { return type == EXPRESS_COUNTER; }
    LinkedQueue<Customer*>&       getQueue()       { return line; }
    const LinkedQueue<Customer*>& getQueue() const { return line; }

    // Load = customers waiting in the queue + (1 if busy or on a break)   [Checkout Criteria]
    // Used by the "join the counter with the smallest load" rule (T12).
    int getLoad() const;

    // One status line for Interactive mode (T21), e.g.
    //   "Counter 1 (Express): busy with customer 2 until t=13"
    void printStatus() const;
};

#endif
