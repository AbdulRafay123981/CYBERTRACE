#pragma once

#include <vector>

struct AccountRecord
{
    int id;
    const char *name;
    const char *role;
    const char *privilege;
};

class AccountBST
{
private:
    struct Node
    {
        AccountRecord account;
        Node *left = nullptr;
        Node *right = nullptr;

        explicit Node(const AccountRecord &record) : account(record) {}
    };

    Node *root = nullptr;

    Node *insert(Node *current, const AccountRecord &account);
    Node *remove(Node *current, int id);
    void clear(Node *current);
    void collectInOrder(Node *current, std::vector<AccountRecord> &result) const;

public:
    AccountBST() = default;
    AccountBST(const AccountBST &) = delete;
    AccountBST &operator=(const AccountBST &) = delete;
    ~AccountBST();

    bool insert(const AccountRecord &account);
    bool remove(int id);
    const AccountRecord *find(int id) const;
    const AccountRecord *lowerBound(int id) const;
    std::vector<AccountRecord> inOrder() const;
};
