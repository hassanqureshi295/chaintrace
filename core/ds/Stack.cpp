
#include "Stack.h"
#include <iostream>

Stack::Stack() {
    capacity = 100;
    topIndex = -1;
    data = new std::string[capacity];
}

Stack::~Stack() {
    delete[] data;
}

void Stack::increaseCapacity() {
    int newCapacity = capacity * 2;
    std::string* newData = new std::string[newCapacity];

    for (int i = 0; i <= topIndex; i++) {
        newData[i] = data[i];
    }

    delete[] data;
    data = newData;
    capacity = newCapacity;
}

bool Stack::push(const std::string& value) {
    if (topIndex + 1 == capacity) {
        increaseCapacity();
    }

    topIndex++;
    data[topIndex] = value;
    return true;
}

bool Stack::pop(std::string& value) {
    if (isEmpty()) {
        return false;
    }

    value = data[topIndex];
    topIndex--;
    return true;
}

bool Stack::peek(std::string& value) const {
    if (isEmpty()) {
        return false;
    }

    value = data[topIndex];
    return true;
}

int Stack::size() const {
    return topIndex + 1;
}

bool Stack::isEmpty() const {
    return topIndex == -1;
}

void Stack::clear() {
    topIndex = -1;
}

void Stack::display() const {
    if (isEmpty()) {
        std::cout << "Stack is empty.\n";
        return;
    }

    for (int i = topIndex; i >= 0; i--) {
        std::cout << data[i] << '\n';
    }
}
