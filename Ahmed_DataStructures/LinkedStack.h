// Owner: Ahmed
// Task: T4 - LinkedStack with count()
// File: Ahmed_DataStructures/LinkedStack.h

#ifndef LINKED_STACK_H
#define LINKED_STACK_H

template <typename T>
class Stack {
private:
    // Node æÇÍÏÉ Ýí ÇáÜ Stack
    struct Node {
        T data;        // ÇáÏÇÊÇ
        Node* next;    // pointer ááÜ Node Çááí ÊÍÊåÇ
    };

    Node* top;         // Ãæá ÚäÕÑ (ÝæÞ)
    int itemCount;     // ÚÏÏ ÇáÚäÇÕÑ

public:
    Stack() {
        top = nullptr;
        itemCount = 0;
    }

    ~Stack() {
        T temp;
        while (pop(temp)) { }      // äÝÖøí ÇáÜ Stack
    }

    // push: äÖíÝ ÝæÞ - O(1)
    void push(T value) {
        Node* newNode = new Node;
        newNode->data = value;
        newNode->next = top;       // ÇáÌÏíÏÉ ÊÔÇæÑ Úáì ÇáÞÏíãÉ
        top = newNode;             // ÇáÌÏíÏÉ ÈÞÊ ÝæÞ
        itemCount++;
    }

    // pop: äÔíá ãä ÝæÞ - O(1)
    bool pop(T& result) {
        if (top == nullptr) {
            return false;          // ÇáÜ Stack ÝÇÖí
        }
        Node* temp = top;
        result = temp->data;
        top = top->next;
        delete temp;
        itemCount--;
        return true;
    }

    // peek: äÈÕ Úáì ÝæÞ ãä ÛíÑ ãÇ äÔíá - O(1)
    bool peek(T& result) const {
        if (top == nullptr) {
            return false;
        }
        result = top->data;
        return true;
    }

    bool isEmpty() const { return itemCount == 0; }
    int size() const { return itemCount; }
    int count() const { return itemCount; }
};

#endif
