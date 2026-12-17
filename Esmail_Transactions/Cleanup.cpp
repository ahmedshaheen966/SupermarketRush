// Owner: Esmail (delivered by Eyad)
// Task: Memory Cleanup Implementation (T24 - "delete each object once")
// File: Esmail_Transactions/Cleanup.cpp

#include "Esmail_Transactions/Cleanup.h"
#include "Shahin_Events/EventList.h"
#include "Esmail_Transactions/TransactionManager.h"
#include "Khattab_Customers/CustomerRegistry.h"
#include "Kareem_Products/Inventory.h"
#include <iostream>

Cleanup::Report Cleanup::releaseAll(Array<Counter*>& counters, EventList& events,
                                    TransactionManager& transactions, CustomerRegistry& customers,
                                    Inventory& inventory)
{
    Report r;
    r.events       = events.destroyAll();          // events that never ran (normally 0)
    r.transactions = transactions.destroyAll();    // they only point to customers
    r.customers    = customers.destroyAll();       // the registry owns every Customer once
    r.products     = inventory.destroyAll();       // the catalogue owns every Product once

    r.counters = 0;                                // counters are deleted LAST: their queues
    for (int i = 0; i < counters.size(); ++i) {    // only free their own nodes (no customer access)
        if (counters[i] != NULL) {
            delete counters[i];
            counters[i] = NULL;                    // a second call can not delete it again
            ++r.counters;
        }
    }
    return r;
}

void Cleanup::print(const Report& r)
{
    std::cerr << "Cleanup: deleted " << r.counters << " counters, " << r.customers << " customers, "
              << r.products << " products, " << r.transactions << " transactions, "
              << r.events << " events (" << r.total() << " objects)\n";
}
