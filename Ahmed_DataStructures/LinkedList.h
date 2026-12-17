// Owner: Ahmed
// Task: T1 - Node + LinkedList (recursive print/search/count)
// File: Ahmed_DataStructures/LinkedList.h

#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <iostream>
#include "Ahmed_DataStructures/Node.h"

// Singly linked list template.
// Note: when T is a pointer, deleting a Node does NOT delete the pointed-to object.
template <typename T>
class LinkedList
{
private:
    Node<T>* head;
    int listSize;

    void copyFrom(const LinkedList& other)
    {
        Node<T>* current = other.head;
        Node<T>* tail = nullptr;

        while (current != nullptr)
        {
            Node<T>* newNode = new Node<T>(current->data);
            if (head == nullptr)
            {
                head = newNode;
                tail = newNode;
            }
            else
            {
                tail->next = newNode;
                tail = newNode;
            }
            current = current->next;
            listSize++;
        }
    }

    void printHelper(Node<T>* current) const
    {
        if (current == nullptr)
        {
            return;
        }

        std::cout << current->data;
        if (current->next != nullptr)
        {
            std::cout << " -> ";
        }
        printHelper(current->next);
    }

    bool searchHelper(Node<T>* current, const T& target) const
    {
        if (current == nullptr)
        {
            return false;
        }
        if (current->data == target)
        {
            return true;
        }
        return searchHelper(current->next, target);
    }

    int countHelper(Node<T>* current) const
    {
        if (current == nullptr)
        {
            return 0;
        }
        return 1 + countHelper(current->next);
    }

public:
    LinkedList()
        : head(nullptr), listSize(0)
    {
    }

    LinkedList(const LinkedList& other)
        : head(nullptr), listSize(0)
    {
        copyFrom(other);
    }

    LinkedList& operator=(const LinkedList& other)
    {
        if (this == &other)
        {
            return *this;
        }

        clear();
        copyFrom(other);
        return *this;
    }

    ~LinkedList()
    {
        clear();
    }

    bool isEmpty() const
    {
        return head == nullptr;
    }

    int size() const
    {
        return listSize;
    }

    void insertAtBeginning(const T& value)
    {
        Node<T>* newNode = new Node<T>(value);
        newNode->next = head;
        head = newNode;
        listSize++;
    }

    void insertAtEnd(const T& value)
    {
        Node<T>* newNode = new Node<T>(value);

        if (head == nullptr)
        {
            head = newNode;
        }
        else
        {
            Node<T>* current = head;
            while (current->next != nullptr)
            {
                current = current->next;
            }
            current->next = newNode;
        }

        listSize++;
    }

    bool getAt(int index, T& result) const
    {
        if (index < 0 || index >= listSize)
        {
            return false;
        }

        Node<T>* current = head;
        for (int i = 0; i < index; i++)
        {
            current = current->next;
        }

        result = current->data;
        return true;
    }

    bool removeAt(int index)
    {
        if (index < 0 || index >= listSize)
        {
            return false;
        }

        Node<T>* nodeToDelete;

        if (index == 0)
        {
            nodeToDelete = head;
            head = head->next;
        }
        else
        {
            Node<T>* previous = head;
            for (int i = 0; i < index - 1; i++)
            {
                previous = previous->next;
            }

            nodeToDelete = previous->next;
            previous->next = nodeToDelete->next;
        }

        delete nodeToDelete;
        listSize--;
        return true;
    }

    void clear()
    {
        while (head != nullptr)
        {
            Node<T>* nodeToDelete = head;
            head = head->next;
            delete nodeToDelete;
        }
        listSize = 0;
    }

    // Recursive operations (required by T1)
    void print() const
    {
        if (head == nullptr)
        {
            std::cout << "Empty\n";
            return;
        }
        printHelper(head);
        std::cout << "\n";
    }

    bool search(const T& target) const
    {
        return searchHelper(head, target);
    }

    int count() const
    {
        return countHelper(head);
    }
};

#endif
