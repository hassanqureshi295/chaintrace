
#ifndef MIN_HEAP_H
#define MIN_HEAP_H

#include <string>

class MinHeap {
private:
    struct HeapNode {
        std::string id;
        int priority;
    };

    HeapNode* heap;
    int capacity;
    int count;

    void swapNodes(int a, int b);
    void heapifyUp(int index);
    void heapifyDown(int index);
    void increaseCapacity();

public:
    MinHeap();
    MinHeap(const MinHeap& other) = delete;
    MinHeap& operator=(const MinHeap& other) = delete;
    ~MinHeap();

    bool insert(const std::string& id, int priority);
    bool getMinimum(std::string& id, int& priority) const;
    bool removeMinimum(std::string& id, int& priority);

    int size() const;
    bool isEmpty() const;
    void display() const;
};

#endif
