// Owner: Shahin
// Task: Output File Writer (T22)
// File: Shahin_Events/OutputWriter.h

#ifndef OUTPUT_WRITER_H
#define OUTPUT_WRITER_H

#include <string>

class OutputWriter {
public:
    // Writes the 4 required sections to filename:
    // 1. Customer lines (FT ID CT WT ST ITEMS TOTAL STATUS)
    // 2. Operations Log
    // 3. Sort Reports
    // 4. Statistics
    static bool writeOutputFile(const std::string& filename);
};

#endif
