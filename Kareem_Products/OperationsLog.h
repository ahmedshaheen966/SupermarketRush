
// Owner: Kareem
// Task: Operations Log
// File: Kareem_Products/OperationsLog.h

#ifndef OPERATIONS_LOG_H
#define OPERATIONS_LOG_H

#include <ostream>
#include "Kareem_Products/RecordQueue.h"

enum class OpType
{
    Add,
    Delete,
    Update,
    Restock,
    FindId,
    FindName,
    Undo,
    Discard
};

template <typename ProductT>
class OperationsLog
{
public:
    using KeyType = typename ProductT::KeyType;
    using TextType = typename ProductT::TextType;
    using PriceType = typename ProductT::PriceType;
    using QtyType = typename ProductT::QtyType;

    struct Entry
    {
        OpType type = OpType::Add;
        int time = 0;

        KeyType id = KeyType();
        TextType name = TextType();

        PriceType price = PriceType();
        QtyType qty = QtyType();
        QtyType stock = QtyType();

        int transactionNo = 0;
        int customerId = 0;

        bool ok = true;
        const char* reason = "";
    };

private:
    RecordQueue<Entry> entries;

    static void printEntry(std::ostream& out, const Entry& e)
    {
        out << "[t=" << e.time << "] ";

        switch (e.type)
        {
        case OpType::Add:
            out << "ADD " << e.id << " " << e.name;
            break;

        case OpType::Delete:
            out << "DELETE " << e.id;
            break;

        case OpType::Update:
            out << "UPDATE " << e.id
                << " price=" << e.price
                << " stock=" << e.qty;
            break;

        case OpType::Restock:
            out << "RESTOCK " << e.id << " +" << e.qty;
            break;

        case OpType::FindId:
            out << "FIND " << e.id;
            break;

        case OpType::FindName:
            out << "FIND " << e.name;
            break;

        case OpType::Undo:
            if (e.ok)
                out << "UNDO T" << e.transactionNo
                << " (customer " << e.customerId << ")";
            else
                out << "UNDO";
            break;

        case OpType::Discard:
            out << "DISCARD " << e.id
                << " x" << e.qty
                << " (product no longer exists)\n";
            return;
        }

        if (!e.ok)
        {
            bool isFind =
                e.type == OpType::FindId ||
                e.type == OpType::FindName;

            if (isFind)
                out << " -> not found\n";
            else
                out << " -> REJECTED (" << e.reason << ")\n";

            return;
        }

        if (e.type == OpType::FindId ||
            e.type == OpType::FindName)
        {
            out << " -> " << e.id << " " << e.name
                << " price=" << e.price
                << " stock=" << e.stock << "\n";
        }
        else if (e.type == OpType::Restock)
        {
            out << " -> OK (stock " << e.stock << ")\n";
        }
        else
        {
            out << " -> OK\n";
        }
    }

public:
    void add(const Entry& e)
    {
        entries.enqueue(new Entry(e));
    }

    void logUndo(int time, int transactionNo, int customerId)
    {
        Entry e;

        e.type = OpType::Undo;
        e.time = time;
        e.transactionNo = transactionNo;
        e.customerId = customerId;

        add(e);
    }

    void logEmptyUndo(int time)
    {
        Entry e;

        e.type = OpType::Undo;
        e.time = time;
        e.ok = false;
        e.reason = "history is empty";

        add(e);
    }

    void logDiscard(int time, const KeyType& id,
        const QtyType& qty)
    {
        Entry e;

        e.type = OpType::Discard;
        e.time = time;
        e.id = id;
        e.qty = qty;

        add(e);
    }

    void print(std::ostream& out) const
    {
        out << "--- Operations Log ---\n";

        entries.forEach(
            [&out](const Entry& e)
            {
                printEntry(out, e);
            }
        );
    }
};

#endif
