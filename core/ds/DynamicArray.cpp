
#include "DynamicArray.h"
#include <iostream>

DynamicArray::DynamicArray() {
    capacity = 100;
    count = 0;
    data = new Transaction[capacity];
}

DynamicArray::DynamicArray(const DynamicArray& other) {
    capacity = other.capacity;
    count = other.count;
    data = new Transaction[capacity];

    for (int i = 0; i < count; i++) {
        data[i] = other.data[i];
    }
}

DynamicArray& DynamicArray::operator=(const DynamicArray& other) {
    if (this == &other) {
        return *this;
    }

    Transaction* newData = new Transaction[other.capacity];

    for (int i = 0; i < other.count; i++) {
        newData[i] = other.data[i];
    }

    delete[] data;

    data = newData;
    capacity = other.capacity;
    count = other.count;

    return *this;
}

DynamicArray::~DynamicArray() {
    delete[] data;
}

void DynamicArray::increaseCapacity() {
    int newCapacity = capacity * 2;
    Transaction* newData = new Transaction[newCapacity];

    for (int i = 0; i < count; i++) {
        newData[i] = data[i];
    }

    delete[] data;
    data = newData;
    capacity = newCapacity;
}

bool DynamicArray::insert(const Transaction& value) {
    if (count == capacity) {
        increaseCapacity();
    }

    data[count] = value;
    count++;
    return true;
}

bool DynamicArray::insertAt(int index, const Transaction& value) {
    if (index < 0 || index > count) {
        return false;
    }

    if (count == capacity) {
        increaseCapacity();
    }

    for (int i = count; i > index; i--) {
        data[i] = data[i - 1];
    }

    data[index] = value;
    count++;
    return true;
}

bool DynamicArray::remove(int index) {
    if (index < 0 || index >= count) {
        return false;
    }

    for (int i = index; i < count - 1; i++) {
        data[i] = data[i + 1];
    }

    count--;
    return true;
}

bool DynamicArray::update(int index, const Transaction& value) {
    if (index < 0 || index >= count) {
        return false;
    }

    data[index] = value;
    return true;
}

int DynamicArray::search(const std::string& id) const {
    for (int i = 0; i < count; i++) {
        if (data[i].id == id) {
            return i;
        }
    }

    return -1;
}

bool DynamicArray::get(int index, Transaction& value) const {
    if (index < 0 || index >= count) {
        return false;
    }

    value = data[index];
    return true;
}

int DynamicArray::size() const {
    return count;
}

int DynamicArray::getCapacity() const {
    return capacity;
}

bool DynamicArray::isEmpty() const {
    return count == 0;
}

void DynamicArray::display() const {
    if (count == 0) {
        std::cout << "No transactions available.\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        std::cout << "Transaction ID: " << data[i].id
                  << " | Time Step: " << data[i].timeStep
                  << " | Risk Score: " << data[i].riskScore
                  << " | Label: " << data[i].label
                  << '\n';
    }
}

void DynamicArray::clear() {
    count = 0;
}
