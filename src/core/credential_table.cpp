#include "credential_table.h"

CredentialTable::CredentialTable(std::size_t capacity)
    : buckets(capacity == 0 ? 1 : capacity, nullptr)
{
}

CredentialTable::~CredentialTable()
{
    for (Entry *head : buckets)
    {
        while (head)
        {
            Entry *next = head->next;
            delete head;
            head = next;
        }
    }
}

std::size_t CredentialTable::hash(const std::string &key) const
{
    std::size_t value = 0;

    for (unsigned char character : key)
        value = value * 31 + character;

    return value % buckets.size();
}

bool CredentialTable::insert(const std::string &key, const std::string &value)
{
    const std::size_t index = hash(key);

    for (Entry *current = buckets[index]; current; current = current->next)
    {
        if (current->credential.key == key)
        {
            current->credential.value = value;
            return false;
        }
    }

    Entry *entry = new Entry({key, value});
    entry->next = buckets[index];
    buckets[index] = entry;
    ++count;
    return true;
}

const std::string *CredentialTable::find(const std::string &key) const
{
    for (Entry *current = buckets[hash(key)]; current; current = current->next)
    {
        if (current->credential.key == key)
            return &current->credential.value;
    }

    return nullptr;
}

bool CredentialTable::erase(const std::string &key)
{
    Entry *current = buckets[hash(key)];
    Entry *previous = nullptr;

    while (current)
    {
        if (current->credential.key == key)
        {
            if (previous)
                previous->next = current->next;
            else
                buckets[hash(key)] = current->next;

            delete current;
            --count;
            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}

std::size_t CredentialTable::size() const
{
    return count;
}
