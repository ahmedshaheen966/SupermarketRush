#ifndef LINKED_STACK_H
#define LINKED_STACK_H

template <typename T>
class Stack {
private:
    struct Node {
        T data;
        Node* next;
    };

    Node* top;
    int itemCount;

public:
    Stack() {
        top = nullptr;
        itemCount = 0;
    }

    ~Stack() {
        T temp;
        while (pop(temp)) { }
    }

    void push(T value) {
        Node* newNode = new Node;
        newNode->data = value;
        newNode->next = top;
        top = newNode;
        itemCount++;
    }

    bool pop(T& result) {
        if (top == nullptr) {
            return false;
        }
        Node* temp = top;
        result = temp->data;
        top = top->next;
        delete temp;
        itemCount--;
        return true;
    }

    bool peek(T& result) const {
        if (top == nullptr) {
            return false;
        }
        result = top->data;
        return true;
    }

    // Visits items from top to bottom (read only).
    template <typename F>
    void forEach(F visit) const {
        for (Node* cur = top; cur; cur = cur->next) visit(cur->data);
    }

    bool isEmpty() const { return itemCount == 0; }
    int size() const { return itemCount; }
    int count() const { return itemCount; }
};

#endif
