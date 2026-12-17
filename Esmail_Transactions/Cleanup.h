// Owner: Esmail (delivered by Eyad)
// Task: Memory Cleanup (T24 - "delete each object once")
// File: Esmail_Transactions/Cleanup.h

#ifndef CLEANUP_H
#define CLEANUP_H

#include "Ahmed_DataStructures/Array.h"
#include "Eyad_Engine/Counter.h"
#include "Kareem_Products/Product.h"
#include "Kareem_Products/Inventory.h"
#include <string>

using StoreProduct = Product<int, std::string>;
using StoreInventory = Inventory<StoreProduct>;

class EventList;
class TransactionManager;
class CustomerRegistry;

class Cleanup {
public:
    struct Report {
        int counters, customers, products, transactions, events;
        int total() const { return counters + customers + products + transactions + events; }
    };

    static Report releaseAll(Array<Counter*>& counters, EventList& events,
                             TransactionManager& transactions, CustomerRegistry& customers,
                             StoreInventory& inventory);

    static void print(const Report& r);
};

#endif
