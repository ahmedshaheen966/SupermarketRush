#include "Eyad_Engine/ConsoleUI.h"
#include "Khattab_Customers/Customer.h"
#include "Khattab_Customers/CheckoutQueues.h"
#include "Kareem_Products/Inventory.h"
#include "Kareem_Products/TransactionManager.h"
#include <iostream>

ConsoleUI::ConsoleUI(const Simulator& sim, Array<Counter*>& counters, CheckoutQueues& queues,
                     StoreInventory& inventory, TransactionManager& transactions, int lowStockLimit)
    : sim(sim), counters(counters), queues(queues), inventory(inventory),
      transactions(transactions), mode(SILENT), lowStockLimit(lowStockLimit)
{
}

ConsoleUI::Mode ConsoleUI::askMode()
{
    for (;;) {
        std::cout << "Select run mode:\n"
                  << "  1) Silent       (read the input file, write the output file)\n"
                  << "  2) Interactive  (snapshot after every time step, press Enter to continue)\n"
                  << "Choice [1/2]: ";
        int choice = 0;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            mode = SILENT;
            return mode;
        }
        std::cin.ignore(10000, '\n');
        if (choice == 1) { mode = SILENT;      return mode; }
        if (choice == 2) { mode = INTERACTIVE; return mode; }
        std::cout << "Please type 1 or 2.\n";
    }
}

void ConsoleUI::afterStep()
{
    if (mode != INTERACTIVE)
        return;
    printSnapshot();
    waitForEnter();
}

void ConsoleUI::onFinish()
{
    if (mode != INTERACTIVE)
        return;
    std::cout << "======== Simulation finished at t=" << sim.getCurrentTime() << " ========\n"
              << "Served: " << sim.getDoneCount() << "   Unserved: " << sim.getUnservedCount()
              << "   Transactions: " << transactions.getCount() << "\n";
}

void ConsoleUI::waitForEnter()
{
    std::cout << "-- press Enter to continue (r + Enter = run the rest without stopping) --";
    std::cout.flush();
    char first = 0;
    std::cin.get(first);
    if (std::cin.eof()) { std::cin.clear(); std::cout << "\n"; return; }
    if (first == 'r' || first == 'R')
        mode = SILENT;
    if (first != '\n')
        std::cin.ignore(10000, '\n');
}

void ConsoleUI::printSnapshot() const
{
    std::cout << "\n======== Timestep " << sim.getCurrentTime() << " ========\n";

    for (int i = 0; i < counters.size(); ++i) {
        printCounterLine(counters[i]);
        printQueueOf(counters[i]);
        std::cout << "\n";
    }

    if (queues.holdingCount() > 0)
        std::cout << "Holding (no counter open): " << queues.holdingCount() << " customer(s)\n";

    printExpress();
    printInService();
    std::cout << "Done so far: " << sim.getDoneCount()
              << "   Unserved: " << sim.getUnservedCount()
              << "   Transactions: " << transactions.getCount() << "\n";
    printLowStock();
}

void ConsoleUI::printCounterLine(const Counter* c) const
{
    c->printStatus();
    std::cout << "   ";
}

void ConsoleUI::printQueueOf(const Counter* c) const
{
    std::cout << "Queue: ";
    if (c->getLine().isEmpty()) { std::cout << "(empty)"; return; }
    bool first = true;
    c->getLine().forEach([&first](Customer* cust) {
        if (!first) std::cout << " ";
        std::cout << "[" << cust->getID() << "]";
        first = false;
    });
}

void ConsoleUI::printExpress() const
{
    std::cout << "Waiting Express: ";
    const int n = queues.expressCount();
    if (n == 0) { std::cout << "(none)\n"; return; }
    Customer** list = new Customer*[n];
    const int got = queues.getExpressInOrder(list, n);
    for (int i = 0; i < got; ++i) {
        if (i > 0) std::cout << " ";
        std::cout << "[" << list[i]->getID() << "]";
    }
    std::cout << "\n";
    delete[] list;
}

void ConsoleUI::printInService() const
{
    std::cout << "In-Service: ";
    bool any = false;
    for (int i = 0; i < counters.size(); ++i) {
        const Counter* c = counters[i];
        if (!c->isBusy()) continue;
        std::cout << (any ? " " : "") << "[" << c->getCurrentCustomer()->getID()
                  << " -> C" << c->getNumber() << "]";
        any = true;
    }
    std::cout << (any ? "\n" : "(none)\n");
}

void ConsoleUI::printLowStock() const
{
    std::cout << "Low stock: ";
    bool any = false;
    const ProductCatalogue<StoreProduct>& catalogue = inventory.getCatalogue();
    for (int i = 0; i < catalogue.size(); ++i) {
        const StoreProduct* p = catalogue.at(i);
        if (p->getStock() <= lowStockLimit) {
            std::cout << (any ? ", " : "") << p->getId() << " " << p->getName()
                      << " (" << p->getStock() << ")";
            any = true;
        }
    }
    std::cout << (any ? "\n" : "(none)\n");
}
