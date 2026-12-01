#pragma once

template <typename T>
struct SingleNode {
    T value;
    SingleNode* next = nullptr;
};

template <typename T>
struct DoubleNode {
    T value;
    DoubleNode* next = nullptr;
    DoubleNode* prev = nullptr;
};

template <typename T, typename Node = SingleNode<T>>
class SinglyLinkedList {
public:
    SinglyLinkedList() = default;
    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

    virtual ~SinglyLinkedList();
    bool empty() const;

protected:
    void addToTail(const T& value);

    Node* head = nullptr;
    Node* tail = nullptr;
};

template <typename T>
class DoublyLinkedList : public SinglyLinkedList<T, DoubleNode<T>> {
protected:
    void addToTail(const T& value);
    void remove(DoubleNode<T>* node);
};

template <typename T>
class Queue : public DoublyLinkedList<T> {
public:
    void push(const T& value);
    T pop();
};

#include "Queue.tpp"
