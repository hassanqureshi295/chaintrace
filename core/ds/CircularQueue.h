
#ifndef CIRCULAR_QUEUE_H
#define CIRCULAR_QUEUE_H

#include <string>

class CircularQueue {
private:
    std::string* data;
    int capacity;
    int front;
    int rear;
    int count;

public:
    explicit CircularQueue(int initialCapacity = 100);
    CircularQueue(const CircularQueue&) = delete;
    CircularQueue& operator=(const CircularQueue&) = delete;
    ~CircularQueue();

    bool enqueue(const std::string& id);
    bool dequeue(std::string& id);
    bool getFront(std::string& id) const;

    int size() const;
    int getCapacity() const;
    bool isEmpty() const;
    bool isFull() const;

    void display() const;
    void clear();
};

#endif
