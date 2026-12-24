#include "Shahin_Events/Events.h"
#include "Shahin_Events/SimContext.h"
#include "Khattab_Customers/CustomerRegistry.h"
#include "Khattab_Customers/CheckoutQueues.h"
#include "Kareem_Products/TransactionManager.h"

void CheckInEvent::execute(SimContext& context) {
    int* ids = new int[lineCount > 0 ? lineCount : 1];
    int* quantities = new int[lineCount > 0 ? lineCount : 1];
    for (int i = 0; i < lineCount; ++i) {
        ids[i] = items[i].productId;
        quantities[i] = items[i].quantity;
    }
    Customer* c = new Customer(customerId, timestamp, type == 'E', lineCount, ids, quantities);
    delete[] ids;
    delete[] quantities;

    if (context.customers.add(c))
        context.queues.getRouter().checkIn(c);
    else
        delete c;
}

void LeaveEvent::execute(SimContext& context) {
    Customer* c = context.customers.find(customerId);
    if (c && c->isWaiting() && context.queues.getRouter().leave(c))
        c->markLeft();
}

void UrgentEvent::execute(SimContext& context) {
    Customer* c = context.customers.find(customerId);
    if (c && c->isWaiting())
        context.queues.getRouter().urgent(c);
}

void AddProductEvent::execute(SimContext& context) {
    context.operations.add(timestamp, productId, name, category, price, stock);
}

void DeleteProductEvent::execute(SimContext& context) {
    context.operations.remove(timestamp, productId);
}

void UpdateProductEvent::execute(SimContext& context) {
    context.operations.update(timestamp, productId, newPrice, newStock);
}

void RestockProductEvent::execute(SimContext& context) {
    context.operations.restock(timestamp, productId, qty);
}

void FindByIdEvent::execute(SimContext& context) {
    context.operations.findById(timestamp, productId);
}

void FindByNameEvent::execute(SimContext& context) {
    context.operations.findByName(timestamp, name);
}

void SortReportEvent::execute(SimContext& context) {
    context.sorter.createReport(context.catalogue, timestamp, key, order == 'A');
}

void UndoEvent::execute(SimContext& context) {
    context.transactions.undoLast(timestamp);
}
