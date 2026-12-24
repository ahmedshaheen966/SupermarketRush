#include "Shahin_Events/OutputWriter.h"
#include "Ahmed_DataStructures/Heap.h"
#include <fstream>
#include <iostream>

class FinishOrder {
public:
    bool isHigherPriority(const Customer* a, const Customer* b) const {
        if (a->getFinishTime() != b->getFinishTime())
            return a->getFinishTime() < b->getFinishTime();
        if (a->getAcceptedItems() != b->getAcceptedItems())
            return a->getAcceptedItems() < b->getAcceptedItems();
        return a->getID() < b->getID();
    }
};

bool OutputWriter::writeOutputFile(const std::string& filename, const CustomerRegistry& customers,
                                   const Array<Counter*>& counters, const CheckoutQueues& queues,
                                   const ProductCatalogue<StoreProduct>& catalogue,
                                   const StoreInventory& inventory,
                                   const TransactionManager& transactions,
                                   const OperationsLog<StoreProduct>& log,
                                   const Sorter<StoreProduct>& sorter)
{
    std::ofstream out(filename.c_str());
    if (!out.is_open()) {
        std::cerr << "Error: cannot open output file '" << filename << "'\n";
        return false;
    }

    Heap<const Customer*, FinishOrder> done;
    for (int i = 0; i < customers.getCount(); ++i)
        if (customers.getAt(i)->isDone())
            done.enqueue(customers.getAt(i));

    out << "FT ID CT WT ST ITEMS TOTAL STATUS\n";
    const Customer* c = nullptr;
    while (done.dequeue(c))
        out << c->getFinishTime() << " " << c->getID() << " " << c->getCheckInTime() << " "
            << c->getWaitingTime() << " " << c->getServiceTime() << " " << c->getAcceptedItems() << " "
            << c->getBillTotal() << " " << (c->isUndone() ? "UNDONE" : "OK") << "\n";

    log.print(out);
    sorter.print(out);
    Statistics::print(out, customers, counters, queues, catalogue, inventory, transactions);
    return true;
}
