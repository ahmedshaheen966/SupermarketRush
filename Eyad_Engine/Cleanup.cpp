#include "Eyad_Engine/Cleanup.h"
#include "Shahin_Events/EventList.h"
#include "Kareem_Products/TransactionManager.h"
#include "Khattab_Customers/CustomerRegistry.h"
#include "Kareem_Products/Inventory.h"
#include <iostream>

Cleanup::Report Cleanup::releaseAll(Array<Counter*>& counters, EventList& events,
                                    TransactionManager& transactions, CustomerRegistry& customers,
                                    StoreInventory& inventory)
{
    Report r;
    r.events       = events.destroyAll();
    r.transactions = transactions.destroyAll();
    r.customers    = customers.destroyAll();
    r.products     = inventory.destroyAll();

    r.counters = 0;
    for (int i = 0; i < counters.size(); ++i) {
        if (counters[i] != NULL) {
            delete counters[i];
            counters[i] = NULL;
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
