#ifndef LINKED_QUEUE_H
#define LINKED_QUEUE_H

template <typename T>
class LinkedQueue
{
private:
    struct Node
    {
        T item;
        Node* prev;
        Node* next;
        explicit Node(const T& value) : item(value), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int count;

public:
    LinkedQueue() : head(nullptr), tail(nullptr), count(0) {}
    ~LinkedQueue()
    {
        while (head)
        {
            Node* next = head->next;
            delete head;
            head = next;
        }
    }

    LinkedQueue(const LinkedQueue&) = delete;
    LinkedQueue& operator=(const LinkedQueue&) = delete;

    void enqueue(const T& item)
    {
        Node* node = new Node(item);
        node->prev = tail;
        if (tail)
            tail->next = node;
        else
            head = node;
        tail = node;
        count++;
    }

    bool dequeue(T& out)
    {
        if (!head)
            return false;
        Node* node = head;
        out = node->item;
        head = node->next;
        if (head)
            head->prev = nullptr;
        else
            tail = nullptr;
        delete node;
        count--;
        return true;
    }

    bool front(T& out) const
    {
        if (!head)
            return false;
        out = head->item;
        return true;
    }

    bool remove(const T& value)
    {
        for (Node* cur = head; cur; cur = cur->next)
        {
            if (cur->item == value)
            {
                if (cur->prev) cur->prev->next = cur->next; else head = cur->next;
                if (cur->next) cur->next->prev = cur->prev; else tail = cur->prev;
                delete cur;
                count--;
                return true;
            }
        }
        return false;
    }

    int size() const { return count; }
    bool isEmpty() const { return count == 0; }

    template <typename F>
    void forEach(F visit) const
    {
        for (Node* cur = head; cur; cur = cur->next)
            visit(cur->item);
    }
};

#endif
