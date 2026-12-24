#ifndef CHECKOUT_ROUTER_H
#define CHECKOUT_ROUTER_H

#include "Ahmed_DataStructures/Comparator.h"
#include "Ahmed_DataStructures/HeapPosition.h"
#include "Ahmed_DataStructures/Heap.h"

template <typename CustomerT, typename CounterT, typename QueueT>
class CheckoutRouter
{
public:
	typedef Heap<CustomerT*, ExpressComparator<CustomerT*>, CustomerHeapPosition<CustomerT*>> ExpressQueue;

private:
	CounterT** counters;
	int counterCount;
	ExpressQueue expressQueue;
	QueueT holdingList;
	int autoEscalatedCount;
	int urgentEscalatedCount;

	static bool removeFromQueue(QueueT& queue, CustomerT* target)
	{
		bool found = false;
		int n = queue.size();
		for (int i = 0; i < n; i++)
		{
			CustomerT* c = nullptr;
			queue.dequeue(c);
			if (!found && c == target)
			{
				found = true;
				continue;
			}
			queue.enqueue(c);
		}
		return found;
	}

	bool removeFromLines(CustomerT* c)
	{
		for (int i = 0; i < counterCount; i++)
			if (counters[i]->getIncoming() == c)   // left / urgent while walking
			{
				counters[i]->clearIncoming();
				return true;
			}
		for (int i = 0; i < counterCount; i++)
			if (removeFromQueue(counters[i]->getQueue(), c))
				return true;
		return removeFromQueue(holdingList, c);
	}

	static int load(CounterT* counter)
	{
		int extra = (counter->isBusy() || counter->isOnBreak() || counter->getIncoming()) ? 1 : 0;
		return counter->getQueue().size() + extra;
	}

	static bool isBetterLine(CounterT* a, CounterT* b)
	{
		int loadA = load(a);
		int loadB = load(b);
		if (loadA != loadB)
			return loadA < loadB;
		if (a->isExpressCounter() != b->isExpressCounter())
			return !a->isExpressCounter();
		return a->getNumber() < b->getNumber();
	}

	CounterT* chooseLine() const
	{
		CounterT* best = nullptr;
		for (int i = 0; i < counterCount; i++)
		{
			CounterT* candidate = counters[i];
			if (candidate->isOpen() && (best == nullptr || isBetterLine(candidate, best)))
				best = candidate;
		}
		return best;
	}

	void joinRegularLine(CustomerT* c)
	{
		CounterT* line = chooseLine();
		if (line != nullptr)
			line->getQueue().enqueue(c);
		else
			holdingList.enqueue(c);
	}

	bool escalate(CustomerT* c)
	{
		if (c == nullptr || c->isExpress() || !removeFromLines(c))
			return false;
		c->setExpress();
		return expressQueue.enqueue(c);
	}

	void escalateOverdue(QueueT& queue, int now, int autoE)
	{
		int n = queue.size();
		for (int i = 0; i < n; i++)
		{
			CustomerT* c = nullptr;
			queue.dequeue(c);
			if (now - c->getCheckInTime() > autoE)
			{
				c->setExpress();
				expressQueue.enqueue(c);
				autoEscalatedCount++;
			}
			else
			{
				queue.enqueue(c);
			}
		}
	}

public:
	CheckoutRouter(CounterT** counterList, int count, int expressItemWeight = 1)
		: counters(counterList),
		  counterCount((counterList != nullptr && count > 0) ? count : 0),
		  expressQueue(ExpressComparator<CustomerT*>(expressItemWeight)),
		  autoEscalatedCount(0),
		  urgentEscalatedCount(0)
	{
	}

	CheckoutRouter(const CheckoutRouter&) = delete;
	CheckoutRouter& operator=(const CheckoutRouter&) = delete;

	bool checkIn(CustomerT* c)
	{
		if (c == nullptr)
			return false;
		if (c->isExpress())
			return expressQueue.enqueue(c);
		joinRegularLine(c);
		return true;
	}

	bool leave(CustomerT* c)
	{
		if (c == nullptr)
			return false;
		if (c->isExpress())
			return expressQueue.remove(c);
		return removeFromLines(c);
	}

	bool urgent(CustomerT* c)
	{
		if (!escalate(c))
			return false;
		urgentEscalatedCount++;
		return true;
	}

	template <typename RegistryT>
	bool leave(int id, const RegistryT& registry)
	{
		return leave(registry.find(id));
	}

	template <typename RegistryT>
	bool urgent(int id, const RegistryT& registry)
	{
		return urgent(registry.find(id));
	}

	void autoEscalate(int now, int autoE)
	{
		for (int i = 0; i < counterCount; i++)
			escalateOverdue(counters[i]->getQueue(), now, autoE);
		escalateOverdue(holdingList, now, autoE);
	}

	int releaseHolding()
	{
		if (chooseLine() == nullptr)
			return 0;
		int n = holdingList.size();
		for (int i = 0; i < n; i++)
		{
			CustomerT* c = nullptr;
			holdingList.dequeue(c);
			joinRegularLine(c);
		}
		return n;
	}

	ExpressQueue& getExpressQueue() { return expressQueue; }
	const ExpressQueue& getExpressQueue() const { return expressQueue; }
	int getHoldingCount() const { return holdingList.size(); }
	int getAutoEscalatedCount() const { return autoEscalatedCount; }
	int getUrgentEscalatedCount() const { return urgentEscalatedCount; }
};

#endif
