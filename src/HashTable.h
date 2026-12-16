#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>

struct HashNode
{
    std::string key;
    int value;
    HashNode* next;
};

class HashTable
{
public:
    HashTable();
    ~HashTable();
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    void insert(const std::string& name, int value);
    int find(const std::string& name) const;
    void clear();

private:
    static const int SIZE = 31;
    HashNode* buckets[SIZE];

    int hashFunction(const std::string& key) const;
};

#endif
