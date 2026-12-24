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

    template <typename CustomerT>
    int checkout(CustomerT* c)
    {
        for (int i = 0; i < c->getLineCount(); i++)
        {
            auto* line = c->getLine(i);
            PriceType price;
            QtyType got = takeLine(line->getProductID(), line->getRequested(), price);
            line->accept(got, price);
        }
        c->updateBill();
        return c->getAcceptedItems();
    }

    int destroyAll()
    {
        return catalogue.destroyAll();
    }

    const ProductCatalogue<ProductT>& getCatalogue() const
    {
        return catalogue;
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
