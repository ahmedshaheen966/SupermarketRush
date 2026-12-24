#include "Eyad_Engine/Simulator.h"
#include "Khattab_Customers/Customer.h"
#include "Shahin_Events/Event.h"
#include "Shahin_Events/EventList.h"
#include "Khattab_Customers/CheckoutQueues.h"
#include "Kareem_Products/Inventory.h"
#include "Kareem_Products/TransactionManager.h"

Simulator::Simulator(const Config& config, Array<Counter*>& counters, EventList& events,
                     CheckoutQueues& queues, StoreInventory& inventory,
                     TransactionManager& transactions, SimContext& context)
    : config(config), counters(counters), events(events), queues(queues),
      inventory(inventory), transactions(transactions), context(context),
      currentTime(-1), doneCount(0), unservedCount(0)
{
}

void Simulator::step()
{
    ++currentTime;

    finishServices();
    updateCounters();
    runEvents();
    queues.autoEscalate(currentTime);
    startArrivals();
    assignCounters();
    if (distances) {
        switchLanes();
        startArrivals();   // distance 0 means service starts now
    }
}

void Simulator::run()
{
    while (!isFinished())
        step();
}

bool Simulator::isFinished() const
{
    bool nothingLeftToDo = events.isEmpty() && !hasWaiting() && inServiceCount() == 0;
    bool stuck = hasWaiting() && !canMakeProgress();
    return nothingLeftToDo || stuck;
}

void Simulator::finishServices()
{
    for (int i = 0; i < counters.size(); ++i) {
        Counter* c = counters[i];
        if (!c->isServiceDue(currentTime))
            continue;

        Customer* done = c->finishService(currentTime);
        done->finishService();
        transactions.record(done, c->getNumber(), done->getFinishTime());
        ++doneCount;
    }
}

void Simulator::updateCounters()
{
    bool someCounterOpened = false;

    for (int i = 0; i < counters.size(); ++i) {
        Counter* c = counters[i];
        c->endBreakIfDue(currentTime);
        if (c->openIfDue(currentTime))
            someCounterOpened = true;
    }

    if (someCounterOpened && queues.holdingCount() > 0)
        queues.releaseHolding();
}

void Simulator::runEvents()
{
    while (!events.isEmpty() && events.nextTimestamp() <= currentTime) {
        Event* e = events.dequeue();
        e->execute(context);
        delete e;
    }
}

Counter* Simulator::firstAvailable(CounterType type)
{
    for (int i = 0; i < counters.size(); ++i) {
        Counter* c = counters[i];
        if (c->getType() == type && c->isFree())
            return c;
    }
    return NULL;
}

bool Simulator::tryStartService(Counter* c, Customer* cust)
{
    int accepted = inventory.checkout(cust);

    if (accepted == 0) {
        cust->markUnserved();
        ++unservedCount;
        return false;
    }

    int serviceTime = config.serviceTime(c->getType(), accepted);
    cust->startService(currentTime, c->getNumber(), serviceTime);
    c->beginService(cust, currentTime + serviceTime);
    return true;
}

void Simulator::assignCounters()
{
    while (queues.expressCount() > 0) {
        Counter* c = firstAvailable(EXPRESS_COUNTER);
        if (c == NULL)
            c = firstAvailable(STANDARD_COUNTER);
        if (c == NULL)
            break;

        Customer* x = NULL;
        queues.nextExpress(x);
        tryStartService(c, x);
    }

    for (int i = 0; i < counters.size(); ++i) {
        Counter* c = counters[i];
        while (c->isFree()) {
            Customer* next = NULL;
            if (!c->getLine().dequeue(next))
                break;
            tryStartService(c, next);
        }
    }
}

int Simulator::inServiceCount() const
{
    int n = 0;
    for (int i = 0; i < counters.size(); ++i)
        if (counters[i]->isBusy())
            ++n;
    return n;
}

bool Simulator::hasWaiting() const
{
    if (queues.expressCount() > 0 || queues.holdingCount() > 0)
        return true;
    for (int i = 0; i < counters.size(); ++i)
        if (!counters[i]->getLine().isEmpty() || counters[i]->getIncoming())
            return true;
    return false;
}

bool Simulator::canMakeProgress() const
{
    if (!events.isEmpty())
        return true;
    for (int i = 0; i < counters.size(); ++i)
        if (counters[i]->getState() != FREE || counters[i]->getIncoming())
            return true;
    return false;
}

// A switched customer's service starts on arrival, so WT includes the walk.
void Simulator::startArrivals() {
    for (int i = 0; i < counters.size(); ++i) {
        Counter* c = counters[i];
        if (!c->getIncoming() || c->getArrivalTime() > currentTime)
            continue;
        Customer* cust = c->getIncoming();
        c->clearIncoming();
        tryStartService(c, cust);
    }
}

// The longest-waiting eligible Regular customer chooses first. Target: a free counter,
// Standard before Express, then nearest, then lowest number.
// Cost per switch: O(W) to pick the customer (W waiting) + O(N) nearest-counter search.
void Simulator::switchLanes() {
    while (true) {
        Customer* pick = NULL;
        Counter* from = NULL;
        for (int i = 0; i < counters.size(); ++i) {
            counters[i]->getLine().forEach([&](Customer* c) {
                if (currentTime - c->getCheckInTime() <= switchThreshold) return;
                if (!pick || c->getCheckInTime() < pick->getCheckInTime() ||
                    (c->getCheckInTime() == pick->getCheckInTime() && c->getID() < pick->getID())) {
                    pick = c;
                    from = counters[i];
                }
            });
        }
        if (!pick) return;

        Counter* best = NULL;
        int bestDistance = 0;
        for (int i = 0; i < counters.size(); ++i) {
            Counter* c = counters[i];
            if (c == from || !c->isFree()) continue;
            int d = distances->get(from->getNumber(), c->getNumber());
            bool better = !best;
            if (best && c->isExpressCounter() != best->isExpressCounter())
                better = !c->isExpressCounter();
            else if (best)
                better = d < bestDistance;
            if (better) { best = c; bestDistance = d; }
        }
        if (!best) return;

        from->getLine().remove(pick);
        best->reserve(pick, currentTime + bestDistance);
        ++switchCount;
        walkingTotal += bestDistance;
    }
}
