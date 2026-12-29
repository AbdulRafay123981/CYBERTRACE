#include "account_avl.h"

AccountAVL::~AccountAVL()
{
    clear(root);
}

int AccountAVL::height(Node *node) const
{
    return node ? node->height : 0;
}

int AccountAVL::balance(Node *node) const
{
    return node ? height(node->left) - height(node->right) : 0;
}

void AccountAVL::updateHeight(Node *node)
{
    node->height = 1 + (height(node->left) > height(node->right)
                            ? height(node->left)
                            : height(node->right));
}

AccountAVL::Node *AccountAVL::rotateRight(Node *node)
{
    Node *newRoot = node->left;
    Node *middle = newRoot->right;
    newRoot->right = node;
    node->left = middle;
    updateHeight(node);
    updateHeight(newRoot);
    return newRoot;
}

AccountAVL::Node *AccountAVL::rotateLeft(Node *node)
{
    Node *newRoot = node->right;
    Node *middle = newRoot->left;
    newRoot->left = node;
    node->right = middle;
    updateHeight(node);
    updateHeight(newRoot);
    return newRoot;
}

AccountAVL::Node *AccountAVL::rebalance(Node *node)
{
    if (!node)
        return nullptr;

    updateHeight(node);
    const int factor = balance(node);

    if (factor > 1)
    {
        if (balance(node->left) < 0)
            node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (factor < -1)
    {
        if (balance(node->right) > 0)
            node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

AccountAVL::Node *AccountAVL::insert(Node *node, const AccountRecord &account)
{
    if (!node)
        return new Node(account);

    if (account.id < node->account.id)
        node->left = insert(node->left, account);
    else if (account.id > node->account.id)
        node->right = insert(node->right, account);

    return rebalance(node);
}

bool AccountAVL::insert(const AccountRecord &account)
{
    if (find(account.id))
        return false;

    root = insert(root, account);
    return true;
}

AccountAVL::Node *AccountAVL::remove(Node *node, int id)
{
    if (!node)
        return nullptr;

    if (id < node->account.id)
        node->left = remove(node->left, id);
    else if (id > node->account.id)
        node->right = remove(node->right, id);
    else
    {
        if (!node->left || !node->right)
        {
            Node *child = node->left ? node->left : node->right;
            delete node;
            return child;
        }

        Node *successor = node->right;
        while (successor->left)
            successor = successor->left;

        node->account = successor->account;
        node->right = remove(node->right, successor->account.id);
    }

    return rebalance(node);
}

bool AccountAVL::remove(int id)
{
    if (!find(id))
        return false;

    root = remove(root, id);
    return true;
}

const AccountRecord *AccountAVL::find(int id) const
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

int AccountAVL::height() const
{
    return height(root);
}

void AccountAVL::collectInOrder(Node *node, std::vector<AccountRecord> &result) const
{
    if (!node)
        return;

    collectInOrder(node->left, result);
    result.push_back(node->account);
    collectInOrder(node->right, result);
}

std::vector<AccountRecord> AccountAVL::inOrder() const
{
    std::vector<AccountRecord> result;
    collectInOrder(root, result);
    return result;
}

void AccountAVL::clear(Node *node)
{
    if (!node)
        return;

    clear(node->left);
    clear(node->right);
    delete node;
}
