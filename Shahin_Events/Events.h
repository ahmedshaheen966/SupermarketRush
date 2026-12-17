// Owner: Shahin
// Task: Concrete Event Classes (T7) - Customer, Product & Transaction Events
// File: Shahin_Events/Events.h

#ifndef EVENTS_H
#define EVENTS_H

#include "Shahin_Events/Event.h"
#include <string>

// ---------------- Customer Events ----------------

class CheckInEvent : public Event {
public:
    struct CartItem {
        int productId;
        int quantity;
    };

    char type;        // 'R' or 'E'
    int  customerId;
    int  lineCount;
    CartItem* items;  // dynamically allocated array of size lineCount

    CheckInEvent(int ts, char typ, int id, int k, CartItem* cartItems)
        : Event(ts), type(typ), customerId(id), lineCount(k), items(cartItems) {}

    ~CheckInEvent() override {
        delete[] items;
    }

    void execute() override {}
};

class LeaveEvent : public Event {
public:
    int customerId;
    LeaveEvent(int ts, int id) : Event(ts), customerId(id) {}
    void execute() override {}
};

class UrgentEvent : public Event {
public:
    int customerId;
    UrgentEvent(int ts, int id) : Event(ts), customerId(id) {}
    void execute() override {}
};

// ---------------- Product Events ----------------

class AddProductEvent : public Event {
public:
    int productId, price, stock;
    std::string name, category;

    AddProductEvent(int ts, int pid, const std::string& n, const std::string& cat, int p, int s)
        : Event(ts), productId(pid), price(p), stock(s), name(n), category(cat) {}

    void execute() override {}
};

class DeleteProductEvent : public Event {
public:
    int productId;
    DeleteProductEvent(int ts, int pid) : Event(ts), productId(pid) {}
    void execute() override {}
};

class UpdateProductEvent : public Event {
public:
    int productId, newPrice, newStock;
    UpdateProductEvent(int ts, int pid, int p, int s)
        : Event(ts), productId(pid), newPrice(p), newStock(s) {}
    void execute() override {}
};

class RestockProductEvent : public Event {
public:
    int productId, qty;
    RestockProductEvent(int ts, int pid, int q)
        : Event(ts), productId(pid), qty(q) {}
    void execute() override {}
};

class FindByIdEvent : public Event {
public:
    int productId;
    FindByIdEvent(int ts, int pid) : Event(ts), productId(pid) {}
    void execute() override {}
};

class FindByNameEvent : public Event {
public:
    std::string name;
    FindByNameEvent(int ts, const std::string& n) : Event(ts), name(n) {}
    void execute() override {}
};

class SortReportEvent : public Event {
public:
    char key;    // 'P' (price) or 'S' (stock)
    char order;  // 'A' (asc) or 'D' (desc)
    SortReportEvent(int ts, char k, char o) : Event(ts), key(k), order(o) {}
    void execute() override {}
};

// ---------------- Transaction Event ----------------

class UndoEvent : public Event {
public:
    UndoEvent(int ts) : Event(ts) {}
    void execute() override {}
};

#endif
