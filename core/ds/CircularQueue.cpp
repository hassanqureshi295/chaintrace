
#include "CircularQueue.h"
#include <iostream>

CircularQueue::CircularQueue(int initialCapacity) {
    if (initialCapacity < 1) {
        initialCapacity = 100;
    }

    capacity = initialCapacity;
    front = 0;
    rear = -1;
    count = 0;
    data = new std::string[capacity];
}

CircularQueue::~CircularQueue() {
    delete[] data;
}

bool CircularQueue::enqueue(const std::string& id) {
    if (isFull() || id.empty()) {
        return false;
    }

    rear = (rear + 1) % capacity;
    data[rear] = id;
    count++;

    return true;
}

bool CircularQueue::dequeue(std::string& id) {
    if (isEmpty()) {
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

bool CircularQueue::getFront(std::string& id) const {
    if (isEmpty()) {
        return false;
    }

    id = data[front];
    return true;
}

int CircularQueue::size() const {
    return count;
}

int CircularQueue::getCapacity() const {
    return capacity;
}

bool CircularQueue::isEmpty() const {
    return count == 0;
}

bool CircularQueue::isFull() const {
    return count == capacity;
}

void CircularQueue::display() const {
    if (isEmpty()) {
        std::cout << "Circular Queue is empty.\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        int index = (front + i) % capacity;
        std::cout << data[index] << '\n';
    }
}

void CircularQueue::clear() {
    front = 0;
    rear = -1;
    count = 0;
}
