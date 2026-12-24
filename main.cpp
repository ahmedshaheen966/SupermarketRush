#include "Shared/Config.h"
#include "Eyad_Engine/Simulator.h"
#include "Shahin_Events/EventList.h"
#include "Shahin_Events/Loader.h"
#include "Shahin_Events/OutputWriter.h"
#include "Shahin_Events/SimContext.h"
#include "Khattab_Customers/CustomerRegistry.h"
#include "Khattab_Customers/CheckoutQueues.h"
#include "Kareem_Products/TransactionManager.h"
#include "Eyad_Engine/ConsoleUI.h"
#include "Eyad_Engine/Cleanup.h"
#include <iostream>
#include <fstream>
#include <cstdlib>

static int askInputNumber() {
    std::cout << "Available input files:\n";
    for (int i = 1; i <= 10; ++i)
        std::cout << "  " << i << ") inputs/input" << i << ".txt\n";
    for (;;) {
        std::cout << "Choose an input file [1-10]: ";
        int choice = 0;
        if (std::cin >> choice && choice >= 1 && choice <= 10) {
            std::cin.ignore(10000, '\n');
            return choice;
        }
        if (std::cin.eof())
            return 1;
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Please type a number from 1 to 10.\n";
    }
}

int main(int argc, char* argv[]) {
    std::string inputName;
    std::string outputName = "output.txt";
    if (argc > 1) {
        inputName = argv[1];
    } else {
        const std::string number = std::to_string(askInputNumber());
        inputName = "inputs/input" + number + ".txt";
        outputName = "outputs/output" + number + ".txt";
    }
    if (argc > 2)
        outputName = argv[2];

    // Switch mode: "program input output switch [threshold]", or answer the prompt.
    bool switching = argc > 3 && std::string(argv[3]) == "switch";
    if (argc <= 1) {
        std::cout << "Run in Switch mode (smart lane switching)? [y/N]: ";
        std::string answer;
        std::getline(std::cin, answer);
        switching = !answer.empty() && (answer[0] == 'y' || answer[0] == 'Y');
    }

    Config config;
    Array<Counter*> counters;
    Array<Loader::InitialProduct> initialProducts;
    EventList events;

    DistanceTable<int> distances;
    if (!Loader::loadInputFile(inputName, config, counters, initialProducts, events,
                               switching ? &distances : nullptr)) {
        for (int i = 0; i < counters.size(); ++i)
            delete counters[i];
        return 1;
    }

    ProductCatalogue<StoreProduct> catalogue;
    for (int i = 0; i < initialProducts.size(); ++i) {
        const Loader::InitialProduct& p = initialProducts[i];
        const char* reason = "";
        if (!catalogue.addProduct(p.id, p.name, p.category, p.price, p.stock, reason))
            std::cerr << "Skipped product " << p.id << ": " << reason << "\n";
    }

    StoreInventory inventory(catalogue);
    OperationsLog<StoreProduct> log;
    CatalogueOperations<StoreProduct> operations(catalogue, log);
    Sorter<StoreProduct> sorter;
    TransactionManager transactions(inventory, log);
    CustomerRegistry customers;
    CheckoutQueues queues(counters.isEmpty() ? nullptr : &counters[0], counters.size(), config);
    SimContext context{ customers, queues, catalogue, operations, sorter, transactions };

    Simulator simulator(config, counters, events, queues, inventory, transactions, context);
    if (switching) {
        // Default threshold: half of AutoE, so switching is tried before auto-escalation.
        int threshold = argc > 4 ? std::atoi(argv[4]) : config.getAutoEscalateAfter() / 2;
        simulator.enableSwitching(distances, threshold);
    }
    ConsoleUI ui(simulator, counters, queues, inventory, transactions);
    ui.askMode();

    while (!simulator.isFinished()) {
        simulator.step();
        ui.afterStep();
    }

    bool written = OutputWriter::writeOutputFile(outputName, customers, counters, queues, catalogue,
                                                 inventory, transactions, log, sorter);
    if (written && switching)
        std::ofstream(outputName.c_str(), std::ios::app)
            << "Lane switches: " << simulator.getSwitchCount() << ", Walking time: " << simulator.getWalkingTotal()
            << " (threshold " << simulator.getThreshold() << ")\n";
    ui.onFinish();
    if (written)
        std::cout << "Output written to " << outputName << "\n";

    Cleanup::releaseAll(counters, events, transactions, customers, inventory);
    return written ? 0 : 1;
}
