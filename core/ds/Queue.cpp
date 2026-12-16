
#include "Queue.h"
#include <iostream>

Queue::Queue() {
    capacity = 100;
    front = 0;
    rear = -1;
    count = 0;
    data = new std::string[capacity];
}

Queue::~Queue() {
    delete[] data;
}

void Queue::increaseCapacity() {
    int newCapacity = capacity * 2;
    std::string* newData = new std::string[newCapacity];

    for (int i = 0; i < count; i++) {
        newData[i] = data[(front + i) % capacity];
    }

    delete[] data;

    data = newData;
    capacity = newCapacity;
    front = 0;
    rear = count - 1;
}

bool Queue::enqueue(const std::string& id) {
    if (count == capacity) {
        increaseCapacity();
    }

    rear = (rear + 1) % capacity;
    data[rear] = id;
    count++;

    return true;
}

bool Queue::dequeue(std::string& id) {
    if (count == 0) {
        return false;
    }

    id = data[front];
    front = (front + 1) % capacity;
    count--;

    if (count == 0) {
        front = 0;
        rear = -1;
    }

    return true;
}

bool Queue::getFront(std::string& id) const {
    if (count == 0) {
        return false;
    }

    id = data[front];
    return true;
}

int Queue::size() const {
    return count;
}

bool Queue::isEmpty() const {
    return count == 0;
}

void Queue::display() const {
    if (count == 0) {
        std::cout << "Queue is empty.\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        std::cout << data[(front + i) % capacity] << '\n';
    }
}

void Queue::clear() {
    front = 0;
    rear = -1;
    count = 0;
}
