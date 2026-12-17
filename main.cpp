// Owner: Shahin
// Task: Program Entry Point (T25)
// File: main.cpp

#include "Shared/Config.h"
#include "Ahmed_DataStructures/Array.h"
#include "Eyad_Engine/Counter.h"
#include "Shahin_Events/EventList.h"
#include "Shahin_Events/Loader.h"
#include "Shahin_Events/OutputWriter.h"
#include <iostream>

int main() {
    Config config;
    Array<Counter*> counters;
    Array<Loader::InitialProduct> initialProducts;
    EventList events;

    if (!Loader::loadInputFile("input.txt", config, counters, initialProducts, events)) {
        return 1;
    }

    std::cout << "Loaded successfully!\n"
              << "Counters: " << counters.size() << "\n"
              << "Products: " << initialProducts.size() << "\n"
              << "Events:   " << events.size() << "\n";

    // Write output file placeholder
    OutputWriter::writeOutputFile("output.txt");

    // Clean up allocated counters and events
    events.destroyAll();
    for (int i = 0; i < counters.size(); ++i) {
        delete counters[i];
    }

    return 0;
}
