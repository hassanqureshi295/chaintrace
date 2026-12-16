
#include "MaxHeap.h"
#include <iostream>

MaxHeap::MaxHeap() {
    capacity = 100;
    count = 0;
    heap = new HeapNode[capacity];
}

MaxHeap::~MaxHeap() {
    delete[] heap;
}

void MaxHeap::swapNodes(int a, int b) {
    HeapNode temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

void MaxHeap::increaseCapacity() {
    int newCapacity = capacity * 2;
    HeapNode* newHeap = new HeapNode[newCapacity];

    for (int i = 0; i < count; i++) {
        newHeap[i] = heap[i];
    }

    delete[] heap;
    heap = newHeap;
    capacity = newCapacity;
}

void MaxHeap::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;

        if (heap[index].riskScore > heap[parent].riskScore) {
            swapNodes(index, parent);
            index = parent;
        } else {
            break;
        }
    }
}

void MaxHeap::heapifyDown(int index) {
    while (true) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int largest = index;

        if (left < count &&
            heap[left].riskScore > heap[largest].riskScore) {
            largest = left;
        }

        if (right < count &&
            heap[right].riskScore > heap[largest].riskScore) {
            largest = right;
        }

        if (largest == index) {
            break;
        }

        swapNodes(index, largest);
        index = largest;
    }
}

bool MaxHeap::insert(const std::string& id, int riskScore) {
    if (id.empty() || riskScore < 0 || riskScore > 100) {
        return false;
    }

    if (count == capacity) {
        increaseCapacity();
    }

    heap[count].id = id;
    heap[count].riskScore = riskScore;

    heapifyUp(count);
    count++;

    return true;
}

bool MaxHeap::getHighestRisk(
    std::string& id, int& riskScore) const {

    if (count == 0) {
        return false;
    }

    id = heap[0].id;
    riskScore = heap[0].riskScore;
    return true;
}

bool MaxHeap::removeHighestRisk(
    std::string& id, int& riskScore) {

    if (count == 0) {
        return false;
    }

    id = heap[0].id;
    riskScore = heap[0].riskScore;

    heap[0] = heap[count - 1];
    count--;

    if (count > 0) {
        heapifyDown(0);
    }

    return true;
}

int MaxHeap::size() const {
    return count;
}

bool MaxHeap::isEmpty() const {
    return count == 0;
}

void MaxHeap::display() const {
    for (int i = 0; i < count; i++) {
        std::cout << heap[i].id
                  << " : " << heap[i].riskScore << '\n';
    }
}
