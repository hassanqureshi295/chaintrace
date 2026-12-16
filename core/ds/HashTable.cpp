
#include "HashTable.h"
#include <iostream>

HashTable::Entry::Entry(const std::string& k, int v) {
    key = k;
    value = v;
    next = nullptr;
}

HashTable::HashTable() {
    capacity = 101;
    count = 0;
    buckets = new Entry*[capacity];

    for (int i = 0; i < capacity; i++) {
        buckets[i] = nullptr;
    }
}

HashTable::~HashTable() {
    clear();
    delete[] buckets;
}

unsigned long HashTable::hashFunction(
    const std::string& key) const {

    unsigned long hash = 5381;

    for (int i = 0; i < static_cast<int>(key.length()); i++) {
        hash = ((hash << 5) + hash) +
               static_cast<unsigned char>(key[i]);
    }

    return hash % capacity;
}

void HashTable::rehash() {
    int oldCapacity = capacity;
    Entry** oldBuckets = buckets;

    capacity = capacity * 2 + 1;
    buckets = new Entry*[capacity];

    for (int i = 0; i < capacity; i++) {
        buckets[i] = nullptr;
    }

    for (int i = 0; i < oldCapacity; i++) {
        Entry* current = oldBuckets[i];

        while (current != nullptr) {
            Entry* nextNode = current->next;

            unsigned long index = hashFunction(current->key);

            current->next = buckets[index];
            buckets[index] = current;

            current = nextNode;
        }
    }

    delete[] oldBuckets;
}

bool HashTable::insert(const std::string& key, int value) {
    if (key.empty()) {
        return false;
    }

    unsigned long index = hashFunction(key);
    Entry* current = buckets[index];

    while (current != nullptr) {
        if (current->key == key) {
            current->value = value;
            return true;
        }

        current = current->next;
    }

    Entry* newEntry = new Entry(key, value);
    newEntry->next = buckets[index];
    buckets[index] = newEntry;
    count++;

    if (loadFactor() >= 0.75) {
        rehash();
    }

    return true;
}

bool HashTable::search(
    const std::string& key, int& value) const {

    if (key.empty()) {
        return false;
    }

    unsigned long index = hashFunction(key);
    Entry* current = buckets[index];

    while (current != nullptr) {
        if (current->key == key) {
            value = current->value;
            return true;
        }

        current = current->next;
    }

    return false;
}

bool HashTable::remove(const std::string& key) {
    if (key.empty()) {
        return false;
    }

    unsigned long index = hashFunction(key);
    Entry* current = buckets[index];
    Entry* previous = nullptr;

    while (current != nullptr) {
        if (current->key == key) {
            if (previous == nullptr) {
                buckets[index] = current->next;
            } else {
                previous->next = current->next;
            }

            delete current;
            count--;
            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}

int HashTable::size() const {
    return count;
}

int HashTable::getCapacity() const {
    return capacity;
}

double HashTable::loadFactor() const {
    return static_cast<double>(count) / capacity;
}

bool HashTable::isEmpty() const {
    return count == 0;
}

void HashTable::display() const {
    for (int i = 0; i < capacity; i++) {
        Entry* current = buckets[i];

        if (current != nullptr) {
            std::cout << "Bucket " << i << ": ";

            while (current != nullptr) {
                std::cout << "(" << current->key
                          << ", " << current->value << ") -> ";

                current = current->next;
            }

            std::cout << "NULL\n";
        }
    }
}

void HashTable::clear() {
    for (int i = 0; i < capacity; i++) {
        Entry* current = buckets[i];

        while (current != nullptr) {
            Entry* temp = current;
            current = current->next;
            delete temp;
        }

        buckets[i] = nullptr;
    }

    count = 0;
}
