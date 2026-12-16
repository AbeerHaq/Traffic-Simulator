#include "HashTable.h"
#include "TextUtils.h"

HashTable::HashTable()
{
    for (int i = 0; i < SIZE; i++)
        buckets[i] = nullptr;
}

HashTable::~HashTable()
{
    clear();
}

int HashTable::hashFunction(const std::string& key) const
{
    int hash = 0;
    for (size_t i = 0; i < key.size(); i++)
        hash = (hash * 31 + key[i]) % SIZE;
    if (hash < 0)
        hash = -hash;
    return hash;
}

void HashTable::insert(const std::string& name, int value)
{
    std::string key = cleanName(name);
    int index = hashFunction(key);

    for (HashNode* node = buckets[index]; node != nullptr; node = node->next)
    {
        if (node->key == key)
        {
            node->value = value;
            return;
        }
    }

    HashNode* newNode = new HashNode;
    newNode->key = key;
    newNode->value = value;
    newNode->next = buckets[index];
    buckets[index] = newNode;
}

int HashTable::find(const std::string& name) const
{
    std::string key = cleanName(name);
    if (key.empty())
        return -1;

    int index = hashFunction(key);
    for (HashNode* node = buckets[index]; node != nullptr; node = node->next)
    {
        if (node->key == key)
            return node->value;
    }
    return -1;
}

void HashTable::clear()
{
    for (int i = 0; i < SIZE; i++)
    {
        HashNode* node = buckets[i];
        while (node != nullptr)
        {
            HashNode* nextNode = node->next;
            delete node;
            node = nextNode;
        }
        buckets[i] = nullptr;
    }
}
