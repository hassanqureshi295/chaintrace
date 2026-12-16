
#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <string>

class HashTable {
private:
    struct Entry {
        std::string key;
        int value;
        Entry* next;

        Entry(const std::string& k, int v);
    };

    Entry** buckets;
    int capacity;
    int count;

    unsigned long hashFunction(const std::string& key) const;
    void rehash();

public:
    HashTable();
    HashTable(const HashTable& other) = delete;
    HashTable& operator=(const HashTable& other) = delete;
    ~HashTable();

    bool insert(const std::string& key, int value);
    bool search(const std::string& key, int& value) const;
    bool remove(const std::string& key);

    int size() const;
    int getCapacity() const;
    double loadFactor() const;
    bool isEmpty() const;

    void display() const;
    void clear();
};

#endif
