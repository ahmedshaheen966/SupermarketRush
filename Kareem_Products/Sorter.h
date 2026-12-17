// Owner: Kareem
// Task: Product Sorter (Merge Sort & Sort Reports)
// File: Kareem_Products/Sorter.h

#ifndef SORTER_H
#define SORTER_H

#include <ostream>
#include "Kareem_Products/Catalogue.h"
#include "Kareem_Products/RecordQueue.h"

template <typename ProductT>
class Sorter
{
public:
    using KeyType = typename ProductT::KeyType;
    using TextType = typename ProductT::TextType;
    using PriceType = typename ProductT::PriceType;
    using QtyType = typename ProductT::QtyType;

private:
    struct Line
    {
        KeyType id;
        TextType name;
        PriceType price;
        QtyType stock;
    };

    struct Report
    {
        int time;
        char key;
        bool ascending;
        int size;
        Line* lines;

        Report(int t, char k, bool asc, int n)
            : time(t), key(k), ascending(asc),
            size(n), lines(new Line[n]) {
        }

        ~Report()
        {
            delete[] lines;
        }

        Report(const Report&) = delete;
        Report& operator=(const Report&) = delete;
    };

    RecordQueue<Report> reports;

    static bool before(const ProductT* a,
        const ProductT* b, char key, bool asc)
    {
        if (key == 'P' && a->getPrice() != b->getPrice())
        {
            return asc
                ? (a->getPrice() < b->getPrice())
                : (b->getPrice() < a->getPrice());
        }

        if (key != 'P' && a->getStock() != b->getStock())
        {
            return asc
                ? (a->getStock() < b->getStock())
                : (b->getStock() < a->getStock());
        }

        return a->getId() < b->getId();
    }

    static void mergeSort(ProductT** arr, ProductT** tmp,
        int lo, int hi, char key, bool asc)
    {
        if (lo >= hi)
            return;

        int mid = lo + (hi - lo) / 2;

        mergeSort(arr, tmp, lo, mid, key, asc);
        mergeSort(arr, tmp, mid + 1, hi, key, asc);

        int i = lo;
        int j = mid + 1;
        int k = lo;

        while (i <= mid && j <= hi)
        {
            tmp[k++] =
                before(arr[j], arr[i], key, asc)
                ? arr[j++] : arr[i++];
        }

        while (i <= mid)
            tmp[k++] = arr[i++];

        while (j <= hi)
            tmp[k++] = arr[j++];

        for (k = lo; k <= hi; k++)
            arr[k] = tmp[k];
    }

public:
    void createReport(const ProductCatalogue<ProductT>& catalogue,
        int time, char key, bool asc)
    {
        int n = catalogue.size();

        ProductT** view = new ProductT * [n];
        ProductT** tmp = new ProductT * [n];

        catalogue.collect(view);

        mergeSort(view, tmp, 0, n - 1, key, asc);

        Report* r = new Report(time, key, asc, n);

        for (int i = 0; i < n; i++)
        {
            r->lines[i] =
            {
                view[i]->getId(),
                view[i]->getName(),
                view[i]->getPrice(),
                view[i]->getStock()
            };
        }

        reports.enqueue(r);

        delete[] view;
        delete[] tmp;
    }

    void print(std::ostream& out) const
    {
        reports.forEach(
            [&out](const Report& r)
            {
                out << "--- Sort Report (t=" << r.time << "): "
                    << (r.key == 'P' ? "price" : "stock")
                    << ", "
                    << (r.ascending ? "ascending" : "descending")
                    << " ---\n";

                for (int i = 0; i < r.size; i++)
                {
                    out << r.lines[i].id << " "
                        << r.lines[i].name << " "
                        << r.lines[i].price << " "
                        << r.lines[i].stock << "\n";
                }
            }
        );
    }
};

#endif
