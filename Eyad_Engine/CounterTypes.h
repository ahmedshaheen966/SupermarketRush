// Owner: Eyad
// Task: Counter Types & States (T6c / T16 - Shared Enums for Engine & Config)
// File: Eyad_Engine/CounterTypes.h

#ifndef COUNTER_TYPES_H
#define COUNTER_TYPES_H

// "TYP" column of a counter line in the input file: E or S.
enum CounterType {
    EXPRESS_COUNTER,    // scans each item faster (PE), preferred for Express customers
    STANDARD_COUNTER    // scans each item slower (PS)
};

// T16: the four states of a counter (see the diagram in Counter.h).
enum CounterState {
    NOT_OPEN,   // open time not reached yet
    FREE,       // open, idle, not on a break  -> the only state that can take a customer
    BUSY,       // serving a customer until its finish time
    ON_BREAK    // resting until its break end time
};

#endif
