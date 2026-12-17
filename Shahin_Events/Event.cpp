// Owner: Shahin
// Task: Base Event Class Implementation (T7)
// File: Shahin_Events/Event.cpp

#include "Shahin_Events/Event.h"

Event::Event(int time) : timestamp(time) {}

Event::~Event() {}

int Event::getTimestamp() const {
    return timestamp;
}
