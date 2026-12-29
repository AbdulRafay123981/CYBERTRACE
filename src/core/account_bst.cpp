#include "account_bst.h"

AccountBST::~AccountBST()
{
    clear(root);
}

AccountBST::Node *AccountBST::insert(Node *current, const AccountRecord &account)
{
    if (!current)
        return new Node(account);

    if (account.id < current->account.id)
        current->left = insert(current->left, account);
    else if (account.id > current->account.id)
        current->right = insert(current->right, account);

    return current;
}

bool AccountBST::insert(const AccountRecord &account)
{
    if (find(account.id))
        return false;

    root = insert(root, account);
    return true;
}

AccountBST::Node *AccountBST::remove(Node *current, int id)
{
    if (!current)
        return nullptr;

    if (id < current->account.id)
        current->left = remove(current->left, id);
    else if (id > current->account.id)
        current->right = remove(current->right, id);
    else
    {
        if (!current->left)
        {
            Node *replacement = current->right;
            delete current;
            return replacement;
        }

        if (!current->right)
        {
            Node *replacement = current->left;
            delete current;
            return replacement;
        }

        Node *successor = current->right;
        while (successor->left)
            successor = successor->left;

        current->account = successor->account;
        current->right = remove(current->right, successor->account.id);
    }

    return current;
}

bool AccountBST::remove(int id)
{
    if (!find(id))
        return false;

    root = remove(root, id);
    return true;
}

const AccountRecord *AccountBST::find(int id) const
{
    Node *current = root;

    while (current)
    {
        if (id == current->account.id)
            return &current->account;

        current = id < current->account.id ? current->left : current->right;
    }

    return nullptr;
}

const AccountRecord *AccountBST::lowerBound(int id) const
{
    Node *current = root;
    Node *candidate = nullptr;

    while (current)
    {
        if (current->account.id >= id)
        {
            candidate = current;
            current = current->left;
        }
        else
            current = current->right;
    }

    return candidate ? &candidate->account : nullptr;
}

void AccountBST::collectInOrder(Node *current, std::vector<AccountRecord> &result) const
{
    if (!current)
        return;

    collectInOrder(current->left, result);
    result.push_back(current->account);
    collectInOrder(current->right, result);
}

std::vector<AccountRecord> AccountBST::inOrder() const
{
    std::vector<AccountRecord> result;
    collectInOrder(root, result);
    return result;
}

void AccountBST::clear(Node *current)
{
    if (!current)
        return;

    clear(current->left);
    clear(current->right);
    delete current;
}
