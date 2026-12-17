// Owner: Integration STAND-IN (replaces Esmail T6d / T18 temporarily)
// File: Esmail_Transactions/TransactionManager.h

#ifndef TRANSACTION_MANAGER_H
#define TRANSACTION_MANAGER_H

#include "Kareem_Products/Product.h"
#include "Kareem_Products/Inventory.h"
#include "Khattab_Customers/Customer.h"
#include <string>

using StoreProduct = Product<int, std::string>;
using StoreInventory = Inventory<StoreProduct>;

class Transaction {
public:
    int number, customerId, counterNo, finishTime;
    double total;
    Customer* customer;

    int getNumber() const        { return number; }
    int getCustomerId() const    { return customerId; }
    int getCounterNumber() const { return counterNo; }
    int getFinishTime() const    { return finishTime; }
    double getBillTotal() const  { return total; }
};

class TransactionManager {
private:
    StoreInventory& inv;
    Transaction* stack[300];
    int top;
    double revenue;
    int created, undone;

public:
    TransactionManager(StoreInventory& i)
        : inv(i), top(0), revenue(0), created(0), undone(0) {}

    void record(Customer* c, int counterNo, int finishTime) {
        if (top >= 300 || !c) return;
        Transaction* t = new Transaction;
        t->number     = ++created;
        t->customerId = c->getID();
        t->counterNo  = counterNo;
        t->finishTime = finishTime;
        t->total      = c->getBillTotal();
        t->customer   = c;
        stack[top++]  = t;
        revenue      += t->total;
    }

    bool undoLast() {
        if (!top) return false;
        Transaction* t = stack[--top];
        revenue -= t->total;
        ++undone;
        delete t;
        return true;
    }

    double getRevenue() const { return revenue; }
    int getCreated() const    { return created; }
    int getUndone() const     { return undone; }

    // UI: transactions still in the history (undone ones are removed)
    int getCount() const { return top; }

    int getRecent(Transaction** out, int maxOut) const {
        int k = (top < maxOut) ? top : maxOut;
        for (int i = 0; i < k; ++i)
            out[i] = stack[top - 1 - i];
        return k;
    }

    // T24: the manager is the ONLY owner of Transactions
    int destroyAll() {
        int k = top;
        for (int i = 0; i < top; ++i)
            delete stack[i];
        top = 0;
        return k;
    }
};

#endif
