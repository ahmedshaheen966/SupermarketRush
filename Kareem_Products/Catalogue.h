#ifndef PRODUCT_CATALOGUE_H
#define PRODUCT_CATALOGUE_H

#include "Kareem_Products/Product.h"

template <typename ProductT>
class ProductCatalogue
{
public:
    using KeyType = typename ProductT::KeyType;
    using TextType = typename ProductT::TextType;
    using PriceType = typename ProductT::PriceType;
    using QtyType = typename ProductT::QtyType;

private:
    struct ProductNode
    {
        ProductT* data;
        ProductNode* next;

        ProductNode(ProductT* p)
            : data(p), next(0) {
        }
    };

    ProductNode* head;
    int count;

    mutable ProductNode* cacheNode;
    mutable int cacheIdx;

    ProductCatalogue(const ProductCatalogue&) = delete;
    ProductCatalogue& operator=(const ProductCatalogue&) = delete;

    ProductNode* walkTo(const KeyType& id, ProductNode*& prev) const
    {
        prev = 0;
        ProductNode* cur = head;

        while (cur && cur->data->getId() < id)
        {
            prev = cur;
            cur = cur->next;
        }

        return cur;
    }

    void invalidateCache()
    {
        cacheNode = 0;
        cacheIdx = -1;
    }

public:
    ProductCatalogue()
        : head(0), count(0), cacheNode(0), cacheIdx(-1) {
    }

    ~ProductCatalogue()
    {
        destroyAll();
    }

    int destroyAll()
    {
        int deleted = count;
        ProductNode* cur = head;

        while (cur)
        {
            ProductNode* nxt = cur->next;

            delete cur->data;
            delete cur;

            cur = nxt;
        }

        head = 0;
        count = 0;
        invalidateCache();
        return deleted;
    }

    int size() const
    {
        return count;
    }

    const ProductT* at(int index) const
    {
        if (index < 0 || index >= count)
            return 0;

        ProductNode* cur = head;
        int i = 0;

        if (cacheNode && cacheIdx <= index)
        {
            cur = cacheNode;
            i = cacheIdx;
        }

        while (i < index)
        {
            cur = cur->next;
            i++;
        }

        cacheNode = cur;
        cacheIdx = index;

        return cur->data;
    }

    ProductT* findById(const KeyType& id) const
    {
        ProductNode* prev;
        ProductNode* n = walkTo(id, prev);

        return (n && n->data->getId() == id)
            ? n->data : 0;
    }

    ProductT* findByName(const TextType& name) const
    {
        for (ProductNode* cur = head; cur; cur = cur->next)
        {
            if (cur->data->getName() == name)
                return cur->data;
        }

        return 0;
    }

    bool addProduct(const KeyType& id, const TextType& name,
        const TextType& category, const PriceType& price,
        const QtyType& stock, const char*& reason)
    {
        if (!ProductT::isValidPrice(price))
        {
            reason = "invalid price";
            return false;
        }

        if (!ProductT::isValidStock(stock))
        {
            reason = "invalid stock";
            return false;
        }

        ProductNode* prev;
        ProductNode* n = walkTo(id, prev);

        if (n && n->data->getId() == id)
        {
            reason = "ID already exists";
            return false;
        }

        ProductNode* fresh =
            new ProductNode(
                new ProductT(id, name, category, price, stock)
            );

        fresh->next = n;

        if (prev)
            prev->next = fresh;
        else
            head = fresh;

        count++;
        invalidateCache();

        return true;
    }

    bool removeProduct(const KeyType& id, const char*& reason)
    {
        ProductNode* prev;
        ProductNode* n = walkTo(id, prev);

        if (!n || n->data->getId() != id)
        {
            reason = "ID does not exist";
            return false;
        }

        if (prev)
            prev->next = n->next;
        else
            head = n->next;

        delete n->data;
        delete n;

        count--;
        invalidateCache();

        return true;
    }

    bool updateProduct(const KeyType& id,
        const PriceType& newPrice,
        const QtyType& newStock,
        const char*& reason)
    {
        ProductT* p = findById(id);

        if (!p)
        {
            reason = "ID does not exist";
            return false;
        }

        if (!ProductT::isValidStock(newStock))
        {
            reason = "negative stock";
            return false;
        }

        if (!ProductT::isValidPrice(newPrice))
        {
            reason = "invalid price";
            return false;
        }

        return p->update(newPrice, newStock);
    }

    bool restockProduct(const KeyType& id,
        const QtyType& qty, const char*& reason)
    {
        ProductT* p = findById(id);

        if (!p)
        {
            reason = "ID does not exist";
            return false;
        }

        if (!p->restock(qty))
        {
            reason = "invalid quantity";
            return false;
        }

        return true;
    }

    void collect(ProductT** out) const
    {
        int i = 0;

        for (ProductNode* cur = head; cur; cur = cur->next)
            out[i++] = cur->data;
    }
};

#endif
