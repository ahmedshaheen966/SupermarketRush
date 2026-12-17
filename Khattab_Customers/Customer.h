// Owner: Khattab
// Task: Customer (T6b - Customer State, Cart & Billing)
// File: Khattab_Customers/Customer.h

#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "Khattab_Customers/CartLine.h"
#include "Ahmed_DataStructures/HeapPosition.h"

enum CustomerStatus { WAITING, IN_SERVICE, DONE, LEFT, UNSERVED };

class Customer
{
private:
	int id;
	int checkInTime;
	bool expressAtCheckIn;
	bool express;

	CartLine* cart;
	int lineCount;
	int numItems;

	int heapIndex;
	CustomerStatus status;
	bool undone;

	int counterNumber;
	int assignTime;
	int serviceTime;
	int acceptedItems;
	int billTotal;

public:
	Customer(int customerID, int ct, bool isExpress, int lines, const int* productIDs, const int* quantities);
	~Customer();
	Customer(const Customer&) = delete;
	Customer& operator=(const Customer&) = delete;

	int getID() const { return id; }
	int getCheckInTime() const { return checkInTime; }
	int getNumItems() const { return numItems; }

	int getHeapIndex() const { return heapIndex; }
	void setHeapIndex(int index) { heapIndex = index; }

	bool isExpress() const { return express; }
	bool wasExpressAtCheckIn() const { return expressAtCheckIn; }
	void setExpress() { express = true; }

	int getLineCount() const { return lineCount; }
	CartLine* getLine(int i);
	const CartLine* getLine(int i) const;

	CustomerStatus getStatus() const { return status; }
	bool isWaiting() const { return status == WAITING; }
	bool isDone() const { return status == DONE; }
	bool hasLeft() const { return status == LEFT; }
	bool isUnserved() const { return status == UNSERVED; }
	void markLeft() { status = LEFT; }
	void markUnserved() { status = UNSERVED; }

	void startService(int now, int counter, int duration);
	void finishService() { status = DONE; }

	void markUndone() { undone = true; }
	bool isUndone() const { return undone; }

	int getCounterNumber() const { return counterNumber; }
	int getWaitingTime() const { return assignTime - checkInTime; }
	int getServiceTime() const { return serviceTime; }
	int getFinishTime() const { return assignTime + serviceTime; }
	int getAcceptedItems() const { return acceptedItems; }
	int getRejectedItems() const { return numItems - acceptedItems; }
	int getBillTotal() const { return billTotal; }

	void updateBill();
};

#endif
