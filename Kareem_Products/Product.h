// Owner: Kareem
// Task: Product Model
// File: Kareem_Products/Product.h

#ifndef PRODUCT_H
#define PRODUCT_H

template <typename KeyT, typename TextT,
    typename PriceT = int, typename QtyT = int>
class Product
{
public:
    using KeyType = KeyT;
    using TextType = TextT;
    using PriceType = PriceT;
    using QtyType = QtyT;

private:
    KeyT id;
    TextT name;
    TextT category;
    PriceT price;
    QtyT stock;

public:
    Product(const KeyT& pid, const TextT& pname, const TextT& pcat,
        const PriceT& pprice, const QtyT& pstock)
        : id(pid), name(pname), category(pcat),
        price(pprice), stock(pstock) {
    }

    Product(const Product&) = delete;
    Product& operator=(const Product&) = delete;

    const KeyT& getId() const { return id; }
    const TextT& getName() const { return name; }
    const TextT& getCategory() const { return category; }
    const PriceT& getPrice() const { return price; }
    const QtyT& getStock() const { return stock; }

    static bool isValidPrice(const PriceT& p)
    {
        return p > PriceT();
    }

    static bool isValidStock(const QtyT& s)
    {
        return !(s < QtyT());
    }

    bool isOutOfStock() const
    {
        return stock == QtyT();
    }

    bool update(const PriceT& newPrice, const QtyT& newStock)
    {
        if (!isValidPrice(newPrice) || !isValidStock(newStock))
            return false;

        price = newPrice;
        stock = newStock;
        return true;
    }

    bool restock(const QtyT& qty)
    {
        if (!(qty > QtyT()))
            return false;

        stock += qty;
        return true;
    }

    QtyT deduct(const QtyT& requestedQty)
    {
        if (!(requestedQty > QtyT()))
            return QtyT();

        QtyT accepted =
            (requestedQty < stock) ? requestedQty : stock;

        stock -= accepted;
        return accepted;
    }

    void returnUnits(const QtyT& qty)
    {
        if (qty > QtyT())
            stock += qty;
    }
};

#endif
