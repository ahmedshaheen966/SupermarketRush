#include "Kareem_Products/Statistics.h"
#include <iomanip>

void Statistics::print(std::ostream& out, const CustomerRegistry& customers,
                       const Array<Counter*>& counters, const CheckoutQueues& queues,
                       const ProductCatalogue<StoreProduct>& catalogue,
                       const StoreInventory& inventory, const TransactionManager& transactions)
{
    int total = customers.getCount();
    int express = 0, served = 0, unserved = 0, left = 0;
    long long waitSum = 0, serviceSum = 0;
    for (int i = 0; i < total; ++i) {
        const Customer* c = customers.getAt(i);
        if (c->wasExpressAtCheckIn()) ++express;
        if (c->isUnserved()) ++unserved;
        if (c->hasLeft()) ++left;
        if (c->isDone()) {
            ++served;
            waitSum += c->getWaitingTime();
            serviceSum += c->getServiceTime();
        }
    }
    int regular = total - express;

    int expressCounters = 0;
    for (int i = 0; i < counters.size(); ++i)
        if (counters[i]->isExpressCounter()) ++expressCounters;

    int escalated = queues.getRouter().getAutoEscalatedCount();
    double avgWait = served ? static_cast<double>(waitSum) / served : 0.0;
    double avgService = served ? static_cast<double>(serviceSum) / served : 0.0;
    double percent = regular ? 100.0 * escalated / regular : 0.0;

    out << "--- Statistics ---\n"
        << "Customers: " << total << " [Express: " << express << ", Regular: " << regular << "]\n"
        << "Served: " << served << ", Unserved: " << unserved << ", Left: " << left << "\n"
        << "Counters: " << counters.size() << " [Express: " << expressCounters
        << ", Standard: " << counters.size() - expressCounters << "]\n"
        << std::fixed << std::setprecision(2)
        << "Avg Wait = " << avgWait << ", Avg Service = " << avgService << "\n"
        << std::setprecision(1)
        << "Auto-escalated: " << escalated << " (" << percent << "% of Regular)\n"
        << "Transactions: " << transactions.getCreated() << ", Undone: " << transactions.getUndone()
        << ", Revenue: " << transactions.getRevenue() << "\n"
        << "Rejected units: " << inventory.getRejectedUnits() << "\n"
        << "Out of stock: ";

    bool any = false;
    for (int i = 0; i < catalogue.size(); ++i) {
        const StoreProduct* p = catalogue.at(i);
        if (p->isOutOfStock()) {
            out << (any ? ", " : "") << p->getId() << " " << p->getName();
            any = true;
        }
    }
    out << (any ? "\n" : "none\n");
}
