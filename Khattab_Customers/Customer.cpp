// Owner: Khattab
// Task: Customer Implementation (T6b - Cart, Service & Billing)
// File: Khattab_Customers/Customer.cpp

#include "Khattab_Customers/Customer.h"

Customer::Customer(int customerID, int ct, bool isExpress, int lines, const int* productIDs, const int* quantities)
	: id(customerID), checkInTime(ct), expressAtCheckIn(isExpress), express(isExpress),
	  cart(nullptr), lineCount(0), numItems(0), heapIndex(NOT_IN_HEAP), status(WAITING), undone(false),
	  counterNumber(0), assignTime(ct), serviceTime(0), acceptedItems(0), billTotal(0)
{
	if (lines > 0 && productIDs != nullptr && quantities != nullptr)
	{
		lineCount = lines;
		cart = new CartLine[lines];
		for (int i = 0; i < lines; i++)
		{
			cart[i] = CartLine(productIDs[i], quantities[i]);
			numItems += cart[i].getRequested();
		}
	}
}

Customer::~Customer()
{
	delete[] cart;
}

CartLine* Customer::getLine(int i)
{
	if (i < 0 || i >= lineCount)
		return nullptr;
	return &cart[i];
}

const CartLine* Customer::getLine(int i) const
{
	if (i < 0 || i >= lineCount)
		return nullptr;
	return &cart[i];
}

void Customer::startService(int now, int counter, int duration)
{
	status = IN_SERVICE;
	counterNumber = counter;
	assignTime = now;
	serviceTime = duration;
}

void Customer::updateBill()
{
	acceptedItems = 0;
	billTotal = 0;
	for (int i = 0; i < lineCount; i++)
	{
		acceptedItems += cart[i].getAccepted();
		billTotal += cart[i].getLineTotal();
	}
}
