#ifndef EVENTS_H
#define EVENTS_H

#include "Shahin_Events/Event.h"
#include <string>

class CheckInEvent : public Event {
public:
    struct CartItem {
        int productId;
        int quantity;
    };

    char type;
    int  customerId;
    int  lineCount;
    CartItem* items;

    CheckInEvent(int ts, char typ, int id, int k, CartItem* cartItems)
        : Event(ts), type(typ), customerId(id), lineCount(k), items(cartItems) {}

    ~CheckInEvent() override {
        delete[] items;
    }

    void execute(SimContext& context) override;
};

class LeaveEvent : public Event {
public:
    int customerId;
    LeaveEvent(int ts, int id) : Event(ts), customerId(id) {}
    void execute(SimContext& context) override;
};

class UrgentEvent : public Event {
public:
    int customerId;
    UrgentEvent(int ts, int id) : Event(ts), customerId(id) {}
    void execute(SimContext& context) override;
};

class AddProductEvent : public Event {
public:
    int productId, price, stock;
    std::string name, category;

    AddProductEvent(int ts, int pid, const std::string& n, const std::string& cat, int p, int s)
        : Event(ts), productId(pid), price(p), stock(s), name(n), category(cat) {}

    void execute(SimContext& context) override;
};

class DeleteProductEvent : public Event {
public:
    int productId;
    DeleteProductEvent(int ts, int pid) : Event(ts), productId(pid) {}
    void execute(SimContext& context) override;
};

class UpdateProductEvent : public Event {
public:
    int productId, newPrice, newStock;
    UpdateProductEvent(int ts, int pid, int p, int s)
        : Event(ts), productId(pid), newPrice(p), newStock(s) {}
    void execute(SimContext& context) override;
};

class RestockProductEvent : public Event {
public:
    int productId, qty;
    RestockProductEvent(int ts, int pid, int q)
        : Event(ts), productId(pid), qty(q) {}
    void execute(SimContext& context) override;
};

class FindByIdEvent : public Event {
public:
    int productId;
    FindByIdEvent(int ts, int pid) : Event(ts), productId(pid) {}
    void execute(SimContext& context) override;
};

class FindByNameEvent : public Event {
public:
    std::string name;
    FindByNameEvent(int ts, const std::string& n) : Event(ts), name(n) {}
    void execute(SimContext& context) override;
};

class SortReportEvent : public Event {
public:
    char key;
    char order;
    SortReportEvent(int ts, char k, char o) : Event(ts), key(k), order(o) {}
    void execute(SimContext& context) override;
};

class UndoEvent : public Event {
public:
    UndoEvent(int ts) : Event(ts) {}
    void execute(SimContext& context) override;
};

#endif
