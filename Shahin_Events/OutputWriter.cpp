// Owner: Shahin
// Task: Output File Writer Implementation (T22)
// File: Shahin_Events/OutputWriter.cpp

#include "Shahin_Events/OutputWriter.h"
#include <fstream>
#include <iostream>

bool OutputWriter::writeOutputFile(const std::string& filename) {
    std::ofstream out(filename.c_str());
    if (!out.is_open()) {
        std::cerr << "Error: cannot open output file '" << filename << "'\n";
        return false;
    }

    out << "FT ID CT WT ST ITEMS TOTAL STATUS\n";
    out << "\n--- Operations Log ---\n";
    out << "\n--- Sort Report ---\n";
    out << "\n--- Statistics ---\n";

    out.close();
    return true;
}
