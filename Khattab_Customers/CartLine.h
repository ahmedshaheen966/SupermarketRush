
// Owner: Khattab
// Task: Cart Line (T6b - Product Line in Customer Cart)
// File: Khattab_Customers/CartLine.h

#ifndef CART_LINE_H
#define CART_LINE_H

class CartLine
{
private:
	int productID;
	int requested;
	int accepted;
	int unitPrice;

public:
	CartLine() : productID(0), requested(0), accepted(0), unitPrice(0) {}
	CartLine(int pid, int qty) : productID(pid), requested(qty > 0 ? qty : 0), accepted(0), unitPrice(0) {}

	int getProductID() const { return productID; }
	int getRequested() const { return requested; }
	int getAccepted() const { return accepted; }
	int getRejected() const { return requested - accepted; }
	int getUnitPrice() const { return unitPrice; }
	int getLineTotal() const { return accepted * unitPrice; }

	void accept(int qty, int price)
	{
		if (qty < 0) qty = 0;
		if (qty > requested) qty = requested;
		accepted = qty;
		unitPrice = price;
	}

	void reject()
	{
		accepted = 0;
		unitPrice = 0;
	}
};

#endif
