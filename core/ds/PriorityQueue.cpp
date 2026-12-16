
#include "PriorityQueue.h"
#include <iostream>

PriorityQueue::PriorityQueue() {
    capacity = 100;
    count = 0;
    heap = new Alert[capacity];
}

PriorityQueue::~PriorityQueue() {
    delete[] heap;
}

bool PriorityQueue::higherPriority(
    const Alert& a, const Alert& b) const {

    if (a.severity != b.severity) {
        return a.severity > b.severity;
    }

    if (a.riskScore != b.riskScore) {
        return a.riskScore > b.riskScore;
    }

    if (a.timeStep != b.timeStep) {
        return a.timeStep < b.timeStep;
    }

    return a.transactionID < b.transactionID;
}

void PriorityQueue::swapAlerts(int a, int b) {
    Alert temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

void PriorityQueue::increaseCapacity() {
    int newCapacity = capacity * 2;
    Alert* newHeap = new Alert[newCapacity];

    for (int i = 0; i < count; i++) {
        newHeap[i] = heap[i];
    }

    delete[] heap;
    heap = newHeap;
    capacity = newCapacity;
}

void PriorityQueue::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;

        if (!higherPriority(heap[index], heap[parent])) {
            break;
        }

        swapAlerts(index, parent);
        index = parent;
    }
}

void PriorityQueue::heapifyDown(int index) {
    while (true) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int highest = index;

        if (left < count &&
            higherPriority(heap[left], heap[highest])) {
            highest = left;
        }

        if (right < count &&
            higherPriority(heap[right], heap[highest])) {
            highest = right;
        }

        if (highest == index) {
            break;
        }

        swapAlerts(index, highest);
        index = highest;
    }
}

bool PriorityQueue::insert(
    const std::string& id,
    int severity,
    int riskScore,
    int timeStep) {

    if (id.empty() ||
        severity < 1 || severity > 5 ||
        riskScore < 0 || riskScore > 100 ||
        timeStep < 0) {
        return false;
    }

    if (count == capacity) {
        increaseCapacity();
    }

    heap[count].transactionID = id;
    heap[count].severity = severity;
    heap[count].riskScore = riskScore;
    heap[count].timeStep = timeStep;

    heapifyUp(count);
    count++;

    return true;
}

bool PriorityQueue::peek(
    std::string& id, int& severity,
    int& riskScore, int& timeStep) const {

    if (isEmpty()) {
        return false;
    }

    id = heap[0].transactionID;
    severity = heap[0].severity;
    riskScore = heap[0].riskScore;
    timeStep = heap[0].timeStep;

    return true;
}

bool PriorityQueue::removeHighestPriority(
    std::string& id, int& severity,
    int& riskScore, int& timeStep) {

    if (isEmpty()) {
        return false;
    }

    id = heap[0].transactionID;
    severity = heap[0].severity;
    riskScore = heap[0].riskScore;
    timeStep = heap[0].timeStep;

    count--;

    if (count > 0) {
        heap[0] = heap[count];
        heapifyDown(0);
    }

    return true;
}

int PriorityQueue::size() const {
    return count;
}

bool PriorityQueue::isEmpty() const {
    return count == 0;
}

void PriorityQueue::display() const {
    if (isEmpty()) {
        std::cout << "Priority Queue is empty.\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        std::cout << "Transaction: " << heap[i].transactionID
                  << " | Severity: " << heap[i].severity
                  << " | Risk: " << heap[i].riskScore
                  << " | Time Step: " << heap[i].timeStep
                  << '\n';
    }
}

void PriorityQueue::clear() {
    count = 0;
}
