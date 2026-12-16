
#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include "Transaction.h"

class DynamicArray {
private:
    Transaction* data;
    int capacity;
    int count;

    void increaseCapacity();

public:
    DynamicArray();
    DynamicArray(const DynamicArray& other);
    DynamicArray& operator=(const DynamicArray& other);
    ~DynamicArray();

    bool insert(const Transaction& value);
    bool insertAt(int index, const Transaction& value);
    bool remove(int index);
    bool update(int index, const Transaction& value);
    int search(const std::string& id) const;
    bool get(int index, Transaction& value) const;

    int size() const;
    int getCapacity() const;
    bool isEmpty() const;
    void display() const;
    void clear();
};

#endif
