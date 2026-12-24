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

#include "Shared/DistanceTable.h"

class Customer;
class EventList;
class CheckoutQueues;
class TransactionManager;
struct SimContext;

class Simulator {
private:
    const Config&       config;
    Array<Counter*>&    counters;
    EventList&          events;
    CheckoutQueues&     queues;
    StoreInventory&     inventory;
    TransactionManager& transactions;
    SimContext&         context;

    int currentTime;
    int doneCount;
    int unservedCount;

    void finishServices();
    void updateCounters();
    void runEvents();
    void assignCounters();
    // Bonus 2: smart lane switching (off while distances is null)
    const DistanceTable<int>* distances = nullptr;
    int switchThreshold = 0;
    int switchCount = 0;
    int walkingTotal = 0;
    void startArrivals();
    void switchLanes();

    Counter* firstAvailable(CounterType type);
    bool     tryStartService(Counter* c, Customer* cust);

    int  inServiceCount() const;
    bool hasWaiting() const;
    bool canMakeProgress() const;

    Simulator(const Simulator&);
    Simulator& operator=(const Simulator&);

public:
    void enableSwitching(const DistanceTable<int>& table, int threshold) { distances = &table; switchThreshold = threshold; }
    bool isSwitching() const     { return distances != nullptr; }
    int  getThreshold() const    { return switchThreshold; }
    int  getSwitchCount() const  { return switchCount; }
    int  getWalkingTotal() const { return walkingTotal; }
    Simulator(const Config& config, Array<Counter*>& counters, EventList& events,
              CheckoutQueues& queues, StoreInventory& inventory, TransactionManager& transactions, SimContext& context);

    void step();
    bool isFinished() const;
    void run();

    int getCurrentTime() const    { return currentTime; }
    int getDoneCount() const      { return doneCount; }
    int getUnservedCount() const  { return unservedCount; }
    int getInServiceCount() const { return inServiceCount(); }
};

#endif
