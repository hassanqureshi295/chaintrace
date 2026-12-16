
#include "MinHeap.h"
#include <iostream>

MinHeap::MinHeap() {
    capacity = 100;
    count = 0;
    heap = new HeapNode[capacity];
}

MinHeap::~MinHeap() {
    delete[] heap;
}

void MinHeap::swapNodes(int a, int b) {
    HeapNode temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

void MinHeap::increaseCapacity() {
    int newCapacity = capacity * 2;
    HeapNode* newHeap = new HeapNode[newCapacity];

    for (int i = 0; i < count; i++) {
        newHeap[i] = heap[i];
    }

    delete[] heap;
    heap = newHeap;
    capacity = newCapacity;
}

void MinHeap::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;

        if (heap[index].priority < heap[parent].priority) {
            swapNodes(index, parent);
            index = parent;
        } else {
            break;
        }
    }
}

void MinHeap::heapifyDown(int index) {
    while (true) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smallest = index;

        if (left < count &&
            heap[left].priority < heap[smallest].priority) {
            smallest = left;
        }

        if (right < count &&
            heap[right].priority < heap[smallest].priority) {
            smallest = right;
        }

        if (smallest == index) {
            break;
        }

        swapNodes(index, smallest);
        index = smallest;
    }
}

bool MinHeap::insert(const std::string& id, int priority) {
    if (id.empty()) {
        return false;
    }

    if (count == capacity) {
        increaseCapacity();
    }

    heap[count].id = id;
    heap[count].priority = priority;

    heapifyUp(count);
    count++;

    return true;
}

bool MinHeap::getMinimum(
    std::string& id, int& priority) const {

    if (count == 0) {
        return false;
    }

    id = heap[0].id;
    priority = heap[0].priority;
    return true;
}

bool MinHeap::removeMinimum(
    std::string& id, int& priority) {

    if (count == 0) {
        return false;
    }

    id = heap[0].id;
    priority = heap[0].priority;

    heap[0] = heap[count - 1];
    count--;

    if (count > 0) {
        heapifyDown(0);
    }

    return true;
}

int MinHeap::size() const {
    return count;
}

bool MinHeap::isEmpty() const {
    return count == 0;
}

void MinHeap::display() const {
    for (int i = 0; i < count; i++) {
        std::cout << heap[i].id
                  << " : " << heap[i].priority << '\n';
    }
}
