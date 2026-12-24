#ifndef CUSTOMER_REGISTRY_H
#define CUSTOMER_REGISTRY_H

#include "Khattab_Customers/Customer.h"

class CustomerRegistry
{
private:
	Customer** customers;
	int count;
	int capacity;

	void grow();
	int findPosition(int id) const;

public:
	explicit CustomerRegistry(int initialCapacity = 32);
	~CustomerRegistry();
	CustomerRegistry(const CustomerRegistry&) = delete;
	CustomerRegistry& operator=(const CustomerRegistry&) = delete;

	int destroyAll();
	bool add(Customer* c);
	Customer* find(int id) const;
	Customer* getAt(int index) const;
	int getCount() const { return count; }
	bool isEmpty() const { return count == 0; }
};

#endif
