#pragma once

#include <cstddef>
#include <string>
#include <vector>

struct Credential
{
    std::string key;
    std::string value;
};

class CredentialTable
{
private:
    struct Entry
    {
        Credential credential;
        Entry *next = nullptr;

        explicit Entry(const Credential &item) : credential(item) {}
    };

    std::vector<Entry *> buckets;
    std::size_t count = 0;

    std::size_t hash(const std::string &key) const;

public:
    explicit CredentialTable(std::size_t capacity = 17);
    CredentialTable(const CredentialTable &) = delete;
    CredentialTable &operator=(const CredentialTable &) = delete;
    ~CredentialTable();

    bool insert(const std::string &key, const std::string &value);
    const std::string *find(const std::string &key) const;
    bool erase(const std::string &key);
    std::size_t size() const;
};
