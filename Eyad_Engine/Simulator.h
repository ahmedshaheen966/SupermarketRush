// Owner: Eyad
// Task: Simulation Engine Loop (T17 - 5-step loop & N6 - unserved loop)
// File: Eyad_Engine/Simulator.h

#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "Shared/Config.h"
#include "Eyad_Engine/Counter.h"
#include "Ahmed_DataStructures/Array.h"
#include "Kareem_Products/Product.h"
#include "Kareem_Products/Inventory.h"
#include <string>

using StoreProduct = Product<int, std::string>;
using StoreInventory = Inventory<StoreProduct>;

class Customer;
class EventList;
class CheckoutQueues;
class TransactionManager;

class Simulator {
private:
    const Config&       config;
    Array<Counter*>&    counters;
    EventList&          events;
    CheckoutQueues&     queues;
    StoreInventory&     inventory;
    TransactionManager& transactions;

    int currentTime;
    int doneCount;
    int unservedCount;

    void finishServices();     // 1
    void updateCounters();     // 2
    void runEvents();          // 3
    // 4 is queues.autoEscalate(currentTime)
    void assignCounters();     // 5

    Counter* firstAvailable(CounterType type);
    bool     tryStartService(Counter* c, Customer* cust);

    int  inServiceCount() const;
    bool hasWaiting() const;
    bool canMakeProgress() const;

    Simulator(const Simulator&);
    Simulator& operator=(const Simulator&);

public:
    Simulator(const Config& config, Array<Counter*>& counters, EventList& events,
              CheckoutQueues& queues, StoreInventory& inventory, TransactionManager& transactions);

    void step();
    bool isFinished() const;
    void run();

    int getCurrentTime() const    { return currentTime; }
    int getDoneCount() const      { return doneCount; }
    int getUnservedCount() const  { return unservedCount; }
    int getInServiceCount() const { return inServiceCount(); }
};

#endif
