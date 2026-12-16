
#ifndef STACK_H
#define STACK_H

#include <string>

class Stack {
private:
    std::string* data;
    int capacity;
    int topIndex;

    void increaseCapacity();

public:
    Stack();
    Stack(const Stack& other) = delete;
    Stack& operator=(const Stack& other) = delete;
    ~Stack();

    bool push(const std::string& value);
    bool pop(std::string& value);
    bool peek(std::string& value) const;

    int size() const;
    bool isEmpty() const;

    void clear();
    void display() const;
};

#endif
