
// Owner: Shahin
// Task: EventList (T7/T8) - FIFO ordered queue matching Eyad's Simulator CONTRACT
// File: Shahin_Events/EventList.h

#ifndef EVENT_LIST_H
#define EVENT_LIST_H

#include "Shahin_Events/Event.h"

class EventList {
private:
    struct Node {
        Event* data;
        Node*  next;
        Node(Event* e) : data(e), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int   count;

    EventList(const EventList&) = delete;
    EventList& operator=(const EventList&) = delete;

public:
    EventList() : head(nullptr), tail(nullptr), count(0) {}

    ~EventList() {
        destroyAll();
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    int size() const {
        return count;
    }

    void enqueue(Event* e) {
        if (!e) return;
        Node* n = new Node(e);
        if (!tail) {
            head = tail = n;
        } else {
            tail->next = n;
            tail = n;
        }
        ++count;
    }

    int nextTimestamp() const {
        return head ? head->data->getTimestamp() : -1;
    }

    Event* dequeue() {
        if (!head) return nullptr;
        Node* old = head;
        Event* e = old->data;
        head = head->next;
        if (!head) tail = nullptr;
        delete old;
        --count;
        return e;
    }

    int destroyAll() {
        int deleted = 0;
        while (head) {
            Node* old = head;
            head = head->next;
            delete old->data;
            delete old;
            ++deleted;
        }
        tail = nullptr;
        count = 0;
        return deleted;
    }
};

#endif
