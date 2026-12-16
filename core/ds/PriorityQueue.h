
#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include <string>

class PriorityQueue {
private:
    struct Alert {
        std::string transactionID;
        int severity;
        int riskScore;
        int timeStep;
    };

    Alert* heap;
    int capacity;
    int count;

    bool higherPriority(const Alert& a, const Alert& b) const;
    void swapAlerts(int a, int b);
    void heapifyUp(int index);
    void heapifyDown(int index);
    void increaseCapacity();

public:
    PriorityQueue();
    PriorityQueue(const PriorityQueue&) = delete;
    PriorityQueue& operator=(const PriorityQueue&) = delete;
    ~PriorityQueue();

    bool insert(const std::string& id, int severity,
                int riskScore, int timeStep);

    bool peek(std::string& id, int& severity,
              int& riskScore, int& timeStep) const;

    bool removeHighestPriority(std::string& id, int& severity,
                               int& riskScore, int& timeStep);

    int size() const;
    bool isEmpty() const;
    void display() const;
    void clear();
};

#endif
