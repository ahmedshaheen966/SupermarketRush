#ifndef STATISTICS_H
#define STATISTICS_H

#include "Ahmed_DataStructures/Array.h"
#include "Eyad_Engine/Counter.h"
#include "Kareem_Products/Catalogue.h"
#include "Khattab_Customers/CustomerRegistry.h"
#include "Khattab_Customers/CheckoutQueues.h"
#include "Kareem_Products/TransactionManager.h"
#include <ostream>

class Statistics {
public:
    static void print(std::ostream& out, const CustomerRegistry& customers,
                      const Array<Counter*>& counters, const CheckoutQueues& queues,
                      const ProductCatalogue<StoreProduct>& catalogue,
                      const StoreInventory& inventory, const TransactionManager& transactions);
};

#endif
