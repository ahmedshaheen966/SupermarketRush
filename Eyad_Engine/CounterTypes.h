#ifndef COUNTER_TYPES_H
#define COUNTER_TYPES_H

enum CounterType {
    EXPRESS_COUNTER,
    STANDARD_COUNTER
};

enum CounterState {
    NOT_OPEN,
    FREE,
    BUSY,
    ON_BREAK
};

#endif
