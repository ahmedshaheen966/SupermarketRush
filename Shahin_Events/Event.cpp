#include "Shahin_Events/Event.h"

Event::Event(int time) : timestamp(time) {}

Event::~Event() {}

int Event::getTimestamp() const {
    return timestamp;
}
