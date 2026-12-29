#pragma once

#include <cstddef>

template <typename T>
class Queue
{
private:
    struct Node
    {
        T value;
        Node *next;

        explicit Node(const T &item) : value(item), next(nullptr) {}
    };

    Node *frontNode = nullptr;
    Node *backNode = nullptr;
    std::size_t count = 0;

public:
    Queue() = default;

    Queue(const Queue &) = delete;
    Queue &operator=(const Queue &) = delete;

    ~Queue()
    {
        clear();
    }

    bool empty() const
    {
        return frontNode == nullptr;
    }

    std::size_t size() const
    {
        return count;
    }

    void enqueue(const T &value)
    {
        Node *node = new Node(value);

        if (backNode)
            backNode->next = node;
        else
            frontNode = node;

        backNode = node;
        ++count;
    }

    T dequeue()
    {
        if (empty())
            return T{};

        Node *node = frontNode;
        T value = node->value;
        frontNode = frontNode->next;

        if (!frontNode)
            backNode = nullptr;

        delete node;
        --count;
        return value;
    }

    void clear()
    {
        while (!empty())
            dequeue();
    }
};
