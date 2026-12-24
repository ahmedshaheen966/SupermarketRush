#ifndef SIM_CONTEXT_H
#define SIM_CONTEXT_H

#include "Kareem_Products/CatalogueOperations.h"
#include "Kareem_Products/Sorter.h"
#include <string>

class CustomerRegistry;
class CheckoutQueues;
class TransactionManager;

struct SimContext {
    CustomerRegistry& customers;
    CheckoutQueues& queues;
    ProductCatalogue<Product<int, std::string>>& catalogue;
    CatalogueOperations<Product<int, std::string>>& operations;
    Sorter<Product<int, std::string>>& sorter;
    TransactionManager& transactions;
};

#endif
