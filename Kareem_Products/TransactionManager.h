#ifndef TRANSACTION_MANAGER_H
#define TRANSACTION_MANAGER_H

#include "Ahmed_DataStructures/LinkedStack.h"
#include "Kareem_Products/Inventory.h"
#include "Kareem_Products/OperationsLog.h"
#include "Khattab_Customers/Customer.h"
#include <string>

using StoreProduct = Product<int, std::string>;
using StoreInventory = Inventory<StoreProduct>;

class Transaction {
public:
    struct Line {
        int productId, quantity, unitPrice;
    };

private:
    int number, counterNo, finishTime, total, lineCount;
    Customer* customer;
    Line* lines;

    Transaction(const Transaction&) = delete;
    Transaction& operator=(const Transaction&) = delete;

public:
    Transaction(int number, Customer* c, int counterNo, int finishTime)
        : number(number), counterNo(counterNo), finishTime(finishTime),
          total(c->getBillTotal()), lineCount(0), customer(c), lines(new Line[c->getLineCount()]) {
        for (int i = 0; i < c->getLineCount(); ++i) {
            const CartLine* l = c->getLine(i);
            if (l->getAccepted() > 0)
                lines[lineCount++] = { l->getProductID(), l->getAccepted(), l->getUnitPrice() };
        }
    }

    ~Transaction() { delete[] lines; }

    int getNumber() const        { return number; }
    int getCounterNumber() const { return counterNo; }
    int getFinishTime() const    { return finishTime; }
    int getBillTotal() const     { return total; }
    int getLineCount() const     { return lineCount; }
    const Line& getLine(int i) const { return lines[i]; }
    Customer* getCustomer() const    { return customer; }
};

class TransactionManager {
private:
    StoreInventory& inventory;
    OperationsLog<StoreProduct>& log;
    Stack<Transaction*> history;
    int revenue, created, undone;

public:
    TransactionManager(StoreInventory& inventory, OperationsLog<StoreProduct>& log)
        : inventory(inventory), log(log), revenue(0), created(0), undone(0) {}

    ~TransactionManager() { destroyAll(); }

    void record(Customer* c, int counterNo, int finishTime) {
        Transaction* t = new Transaction(++created, c, counterNo, finishTime);
        history.push(t);
        revenue += t->getBillTotal();
    }

    void undoLast(int time) {
        Transaction* t = nullptr;
        if (!history.pop(t)) {
            log.logEmptyUndo(time);
            return;
        }
        log.logUndo(time, t->getNumber(), t->getCustomer()->getID());
        for (int i = 0; i < t->getLineCount(); ++i) {
            const Transaction::Line& l = t->getLine(i);
            if (!inventory.returnLine(l.productId, l.quantity))
                log.logDiscard(time, l.productId, l.quantity);
        }
        t->getCustomer()->markUndone();
        revenue -= t->getBillTotal();
        ++undone;
        delete t;
    }

    template <typename F>
    void forEachLatestFirst(F visit) const { history.forEach(visit); }

    int getRevenue() const { return revenue; }
    int getCreated() const { return created; }
    int getUndone() const  { return undone; }
    int getCount() const   { return history.size(); }

    int destroyAll() {
        int deleted = 0;
        Transaction* t = nullptr;
        while (history.pop(t)) {
            delete t;
            ++deleted;
        }
        return deleted;
    }
};

#endif
