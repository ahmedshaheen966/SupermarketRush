#ifndef LOADER_H
#define LOADER_H

#include "Shared/Config.h"
#include "Eyad_Engine/Counter.h"
#include "Ahmed_DataStructures/Array.h"
#include "Shahin_Events/EventList.h"
#include "Shared/DistanceTable.h"
#include <string>

class Loader {
public:
    struct InitialProduct {
        int id;
        std::string name;
        std::string category;
        int price;
        int stock;
    };

    static bool loadInputFile(const std::string& filename,
                              Config& outConfig,
                              Array<Counter*>& outCounters,
                              Array<InitialProduct>& outProducts,
                              EventList& outEvents,
                              DistanceTable<int>* outDistances = nullptr);   // Switch mode only
};

#endif
