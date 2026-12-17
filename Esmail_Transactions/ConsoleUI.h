// Owner: Esmail (delivered by Eyad)
// Task: Interactive & Silent Console UI (T21)
// File: Esmail_Transactions/ConsoleUI.h

#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include "Esmail_Transactions/SimulationView.h"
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
    int  lowStockLimit;      // a product is "low" when its stock <= this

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

    Mode askMode();                         // asks on the console, stores and returns the choice
    void setMode(Mode m)  { mode = m; }
    Mode getMode() const  { return mode; }

    void printSnapshot() const;             // the block shown above (always prints)

    // SimulationView
    void afterStep();                       // SILENT: nothing.  INTERACTIVE: snapshot + wait for Enter
    void onFinish();
};

#endif
