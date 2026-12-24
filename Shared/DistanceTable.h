#ifndef DISTANCE_TABLE_H
#define DISTANCE_TABLE_H
#include "Ahmed_DataStructures/Array.h"

// Bonus 2: walking distances between counters.
// N x N matrix stored row by row in one DynamicArray: O(1) lookup, O(N^2) memory.
// Counter numbers are 1-based.
template <typename T>
class DistanceTable {
    Array<T> cells;
    int n;
public:
    DistanceTable() : n(0) {}
    void reset(int size) { n = size; cells = Array<T>(); }
    void append(const T& d) { cells.append(d); }
    T get(int from, int to) const { return cells[(from - 1) * n + (to - 1)]; }
};
#endif
