// Owner: Integration Adapter (connects Khattab's CheckoutRouter to Eyad's Simulator & Esmail's ConsoleUI)
// File: Khattab_Customers/CheckoutQueues.h

#ifndef CHECKOUT_QUEUES_H
#define CHECKOUT_QUEUES_H

#include "Khattab_Customers/CheckoutRouter.h"
#include "Khattab_Customers/Customer.h"
#include "Eyad_Engine/Counter.h"
#include "Ahmed_DataStructures/LinkedQueue.h"
#include "Shared/Config.h"

class CheckoutQueues
{
private:
    CheckoutRouter<Customer, Counter, LinkedQueue<Customer*>> router;
    const Config& config;

public:
    CheckoutQueues(Counter** counterList, int count, const Config& cfg, int expressItemWeight = 1)
        : router(counterList, count, expressItemWeight), config(cfg)
    {
    }

    int expressCount() const
    {
        return router.getExpressQueue().getCount();
    }

    int holdingCount() const
    {
        return router.getHoldingCount();
    }

    bool nextExpress(Customer*& out)
    {
        return router.getExpressQueue().dequeue(out);
    }

    void autoEscalate(int t)
    {
        router.autoEscalate(t, config.getAutoEscalateAfter());
    }

    void releaseHolding()
    {
        router.releaseHolding();
    }

    // Read-only helper for ConsoleUI (T21) using Heap::getSortedItems
    int getExpressInOrder(Customer** outList, int maxCount) const
    {
        int n = router.getExpressQueue().getCount();
        if (n <= 0 || outList == nullptr || maxCount <= 0)
            return 0;

        Customer** sorted = new Customer*[n];
        router.getExpressQueue().getSortedItems(sorted);

        int k = (n < maxCount) ? n : maxCount;
        for (int i = 0; i < k; ++i)
            outList[i] = sorted[i];

        delete[] sorted;
        return k;
    }

    CheckoutRouter<Customer, Counter, LinkedQueue<Customer*>>& getRouter() { return router; }
    const CheckoutRouter<Customer, Counter, LinkedQueue<Customer*>>& getRouter() const { return router; }
};

#endif
