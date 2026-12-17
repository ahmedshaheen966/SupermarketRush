// Owner: Kareem
// Task: Catalogue Operations (Logged Wrappers)
// File: Kareem_Products/CatalogueOperations.h

#ifndef CATALOGUE_OPERATIONS_H
#define CATALOGUE_OPERATIONS_H

#include "Kareem_Products/Catalogue.h"
#include "Kareem_Products/OperationsLog.h"

template <typename ProductT>
class CatalogueOperations
{
public:
    using KeyType = typename ProductT::KeyType;
    using TextType = typename ProductT::TextType;
    using PriceType = typename ProductT::PriceType;
    using QtyType = typename ProductT::QtyType;

    using Entry = typename OperationsLog<ProductT>::Entry;

private:
    ProductCatalogue<ProductT>& catalogue;
    OperationsLog<ProductT>& log;

    static Entry make(OpType type, int time)
    {
        Entry e;

        e.type = type;
        e.time = time;

        return e;
    }

    bool record(Entry& e, bool ok)
    {
        e.ok = ok;
        log.add(e);

        return ok;
    }

    ProductT* recordFind(Entry& e, ProductT* p)
    {
        if (p)
        {
            e.id = p->getId();
            e.name = p->getName();
            e.price = p->getPrice();
            e.stock = p->getStock();
        }

        record(e, p != 0);

        return p;
    }

public:
    CatalogueOperations(ProductCatalogue<ProductT>& c,
        OperationsLog<ProductT>& l)
        : catalogue(c), log(l) {
    }

    bool add(int time, const KeyType& id,
        const TextType& name, const TextType& category,
        const PriceType& price, const QtyType& stock)
    {
        Entry e = make(OpType::Add, time);

        e.id = id;
        e.name = name;

        bool ok = catalogue.addProduct(
            id, name, category, price, stock, e.reason
        );

        return record(e, ok);
    }

    bool remove(int time, const KeyType& id)
    {
        Entry e = make(OpType::Delete, time);

        e.id = id;

        bool ok = catalogue.removeProduct(id, e.reason);

        return record(e, ok);
    }

    bool update(int time, const KeyType& id,
        const PriceType& price, const QtyType& stock)
    {
        Entry e = make(OpType::Update, time);

        e.id = id;
        e.price = price;
        e.qty = stock;

        bool ok = catalogue.updateProduct(
            id, price, stock, e.reason
        );

        return record(e, ok);
    }

    bool restock(int time, const KeyType& id,
        const QtyType& qty)
    {
        Entry e = make(OpType::Restock, time);

        e.id = id;
        e.qty = qty;

        bool ok = catalogue.restockProduct(id, qty, e.reason);

        if (ok)
            e.stock = catalogue.findById(id)->getStock();

        return record(e, ok);
    }

    ProductT* findById(int time, const KeyType& id)
    {
        Entry e = make(OpType::FindId, time);

        e.id = id;

        return recordFind(e, catalogue.findById(id));
    }

    ProductT* findByName(int time, const TextType& name)
    {
        Entry e = make(OpType::FindName, time);

        e.name = name;

        return recordFind(e, catalogue.findByName(name));
    }
};

#endif
