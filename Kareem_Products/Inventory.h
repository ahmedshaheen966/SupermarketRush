// Owner: Kareem
// Task: Inventory Management
// File: Kareem_Products/Inventory.h

#ifndef INVENTORY_H
#define INVENTORY_H

#include "Kareem_Products/Catalogue.h"

template <typename ProductT>
class Inventory
{
public:
    using KeyType = typename ProductT::KeyType;
    using PriceType = typename ProductT::PriceType;
    using QtyType = typename ProductT::QtyType;

private:
    ProductCatalogue<ProductT>& catalogue;
    QtyType rejectedUnits;

public:
    Inventory(ProductCatalogue<ProductT>& c)
        : catalogue(c), rejectedUnits(QtyType()) {
    }

    QtyType takeLine(const KeyType& id,
        const QtyType& requested, PriceType& unitPrice)
    {
        unitPrice = PriceType();

        if (!(requested > QtyType()))
            return QtyType();

        ProductT* p = catalogue.findById(id);

        if (!p)
        {
            rejectedUnits += requested;
            return QtyType();
        }

        unitPrice = p->getPrice();

        QtyType accepted = p->deduct(requested);

        rejectedUnits += requested - accepted;

        return accepted;
    }

    bool returnLine(const KeyType& id, const QtyType& qty)
    {
        ProductT* p = catalogue.findById(id);

        if (!p)
            return false;

        p->returnUnits(qty);

        return true;
    }

    const QtyType& getRejectedUnits() const
    {
        return rejectedUnits;
    }
};

#endif
