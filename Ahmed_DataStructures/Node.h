// Owner: Ahmed
// Task: T1 - Node + LinkedList
// File: Ahmed_DataStructures/Node.h

#ifndef NODE_H
#define NODE_H

template <typename T>
struct Node
{
    T data;
    Node<T>* next;

    Node(const T& value)
        : data(value), next(nullptr)
    {
    }
};

#endif
