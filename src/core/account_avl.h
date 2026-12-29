#pragma once

#include "account_bst.h"

class AccountAVL
{
private:
    struct Node
    {
        AccountRecord account;
        Node *left = nullptr;
        Node *right = nullptr;
        int height = 1;

        explicit Node(const AccountRecord &record) : account(record) {}
    };

    Node *root = nullptr;

    int height(Node *node) const;
    int balance(Node *node) const;
    void updateHeight(Node *node);
    Node *rotateLeft(Node *node);
    Node *rotateRight(Node *node);
    Node *rebalance(Node *node);
    Node *insert(Node *node, const AccountRecord &account);
    Node *remove(Node *node, int id);
    void clear(Node *node);
    void collectInOrder(Node *node, std::vector<AccountRecord> &result) const;

public:
    AccountAVL() = default;
    AccountAVL(const AccountAVL &) = delete;
    AccountAVL &operator=(const AccountAVL &) = delete;
    ~AccountAVL();

    bool insert(const AccountRecord &account);
    bool remove(int id);
    const AccountRecord *find(int id) const;
    int height() const;
    std::vector<AccountRecord> inOrder() const;
};
