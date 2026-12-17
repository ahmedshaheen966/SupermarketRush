
// Owner: Kareem
// Task: Record Queue (owning queue for Operations Log)
// File: Kareem_Products/RecordQueue.h

#ifndef RECORD_QUEUE_H
#define RECORD_QUEUE_H

template <typename T>
class RecordQueue
{
private:
    struct Node
    {
        T* data;
        Node* next;

        Node(T* d) : data(d), next(0) {}
    };

    Node* head;
    Node* tail;

public:
    RecordQueue() : head(0), tail(0) {}

    RecordQueue(const RecordQueue&) = delete;
    RecordQueue& operator=(const RecordQueue&) = delete;

    ~RecordQueue()
    {
        while (head)
        {
            Node* nxt = head->next;

            delete head->data;
            delete head;

            head = nxt;
        }

        tail = 0;
    }

    void enqueue(T* item)
    {
        Node* n = new Node(item);

        if (tail)
            tail->next = n;
        else
            head = n;

        tail = n;
    }

    template <typename Visitor>
    void forEach(Visitor visit) const
    {
        for (Node* cur = head; cur; cur = cur->next)
            visit(*cur->data);
    }
};

#endif
