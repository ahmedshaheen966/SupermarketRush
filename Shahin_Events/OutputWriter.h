#ifndef OUTPUT_WRITER_H
#define OUTPUT_WRITER_H

#include "Kareem_Products/Statistics.h"
#include "Kareem_Products/Sorter.h"
#include <string>

class OutputWriter {
public:
    static bool writeOutputFile(const std::string& filename, const CustomerRegistry& customers,
                                const Array<Counter*>& counters, const CheckoutQueues& queues,
                                const ProductCatalogue<StoreProduct>& catalogue,
                                const StoreInventory& inventory,
                                const TransactionManager& transactions,
                                const OperationsLog<StoreProduct>& log,
                                const Sorter<StoreProduct>& sorter);
};

#endif
