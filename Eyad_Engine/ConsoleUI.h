#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include "Eyad_Engine/SimulationView.h"
#include "Eyad_Engine/Simulator.h"
#include "Ahmed_DataStructures/Array.h"
#include "Eyad_Engine/Counter.h"
#include "Kareem_Products/Product.h"
#include "Kareem_Products/Inventory.h"
#include <string>

using StoreProduct = Product<int, std::string>;
using StoreInventory = Inventory<StoreProduct>;

class CheckoutQueues;
class TransactionManager;

class ConsoleUI : public SimulationView {
public:
    enum Mode { SILENT, INTERACTIVE };

private:
    const Simulator&    sim;
    Array<Counter*>&    counters;
    CheckoutQueues&     queues;
    StoreInventory&     inventory;
    TransactionManager& transactions;
    Mode mode;
    int  lowStockLimit;

    void printCounterLine(const Counter* c) const;
    void printQueueOf(const Counter* c) const;
    void printExpress() const;
    void printInService() const;
    void printLowStock() const;
    void waitForEnter();

    ConsoleUI(const ConsoleUI&);
    ConsoleUI& operator=(const ConsoleUI&);

public:
    ConsoleUI(const Simulator& sim, Array<Counter*>& counters, CheckoutQueues& queues,
              StoreInventory& inventory, TransactionManager& transactions, int lowStockLimit = 12);

    Mode askMode();
    void setMode(Mode m)  { mode = m; }
    Mode getMode() const  { return mode; }

    void printSnapshot() const;

    void afterStep();
    void onFinish();
};

#endif
