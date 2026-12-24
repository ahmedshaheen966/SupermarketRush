#include "Eyad_Engine/Counter.h"
#include "Khattab_Customers/Customer.h"
#include <iostream>

Counter::Counter(int number, CounterType type, int openTime, int breakAfter, int breakDuration)
    : number(number), type(type), openTime(openTime),
      breakAfter(breakAfter), breakDuration(breakDuration),
      state(NOT_OPEN), current(NULL), serviceEnd(-1), breakEnd(-1),
      servedSinceBreak(0)
{
}

bool Counter::openIfDue(int t)
{
    if (state != NOT_OPEN || t < openTime)
        return false;
    state = FREE;
    return true;
}

bool Counter::endBreakIfDue(int t)
{
    if (state != ON_BREAK || t < breakEnd)
        return false;
    state = FREE;
    return true;
}

bool Counter::beginService(Customer* c, int finishTime)
{
    if (state != FREE || c == NULL)
        return false;
    current    = c;
    serviceEnd = finishTime;
    state      = BUSY;
    return true;
}

bool Counter::isServiceDue(int t) const
{
    return state == BUSY && t >= serviceEnd;
}

Customer* Counter::finishService(int t)
{
    if (state != BUSY)
        return NULL;

    Customer* done = current;
    current    = NULL;
    serviceEnd = -1;
    ++servedSinceBreak;

    if (breakAfter > 0 && servedSinceBreak >= breakAfter) {
        state            = ON_BREAK;
        breakEnd         = t + breakDuration;
        servedSinceBreak = 0;
    } else {
        state = FREE;
    }
    return done;
}

int Counter::getLoad() const
{
    int load = line.size();
    if (state == BUSY || state == ON_BREAK || incoming)
        ++load;
    return load;
}

void Counter::printStatus() const
{
    std::cout << "Counter " << number
              << (type == EXPRESS_COUNTER ? " (Express): " : " (Standard): ");
    switch (state) {
        case NOT_OPEN:
            std::cout << "not open yet (opens at t=" << openTime << ")";
            break;
        case FREE:
            if (incoming)
                std::cout << "waiting for customer " << incoming->getID() << " (arrives t=" << arrivalTime << ")";
            else
                std::cout << "free";
            break;
        case BUSY:
            std::cout << "busy with customer " << current->getID()
                      << " until t=" << serviceEnd;
            break;
        case ON_BREAK:
            std::cout << "on break until t=" << breakEnd;
            break;
    }
}
