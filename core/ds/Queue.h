
#ifndef QUEUE_H
#define QUEUE_H

#include <string>

class Queue {
private:
    std::string* data;
    int capacity;
    int front;
    int rear;
    int count;

    void increaseCapacity();

public:
    Queue();
    Queue(const Queue& other) = delete;
    Queue& operator=(const Queue& other) = delete;
    ~Queue();

    bool enqueue(const std::string& id);
    bool dequeue(std::string& id);
    bool getFront(std::string& id) const;

    int size() const;
    bool isEmpty() const;
    void display() const;
    void clear();
};

#endif
