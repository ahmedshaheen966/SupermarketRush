
// Owner: Khattab
// Task: Customer Registry Implementation (N3 - Customer Storage & Binary Search)
// File: Khattab_Customers/CustomerRegistry.cpp

#include "Khattab_Customers/CustomerRegistry.h"

CustomerRegistry::CustomerRegistry(int initialCapacity)
	: count(0), capacity(initialCapacity > 0 ? initialCapacity : 32)
{
	customers = new Customer*[capacity];
}

CustomerRegistry::~CustomerRegistry()
{
	for (int i = 0; i < count; i++)
		delete customers[i];
	delete[] customers;
}

void CustomerRegistry::grow()
{
	int newCapacity = capacity * 2;
	Customer** bigger = new Customer*[newCapacity];
	for (int i = 0; i < count; i++)
		bigger[i] = customers[i];
	delete[] customers;
	customers = bigger;
	capacity = newCapacity;
}

int CustomerRegistry::findPosition(int id) const
{
	int low = 0;
	int high = count;
	while (low < high)
	{
		int mid = low + (high - low) / 2;
		if (customers[mid]->getID() < id)
			low = mid + 1;
		else
			high = mid;
	}
	return low;
}

bool CustomerRegistry::add(Customer* c)
{
	if (c == nullptr)
		return false;

	int pos = count;
	if (count > 0 && c->getID() <= customers[count - 1]->getID())
	{
		pos = findPosition(c->getID());
		if (customers[pos]->getID() == c->getID())
			return false;
	}

	if (count == capacity)
		grow();
	for (int i = count; i > pos; i--)
		customers[i] = customers[i - 1];
	customers[pos] = c;
	count++;
	return true;
}

Customer* CustomerRegistry::find(int id) const
{
	int pos = findPosition(id);
	if (pos < count && customers[pos]->getID() == id)
		return customers[pos];
	return nullptr;
}

Customer* CustomerRegistry::getAt(int index) const
{
	if (index < 0 || index >= count)
		return nullptr;
	return customers[index];
}
