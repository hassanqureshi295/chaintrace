
#ifndef MAX_HEAP_H
#define MAX_HEAP_H

#include <string>

class MaxHeap {
private:
    struct HeapNode {
        std::string id;
        int riskScore;
    };

    HeapNode* heap;
    int capacity;
    int count;

    void swapNodes(int a, int b);
    void heapifyUp(int index);
    void heapifyDown(int index);
    void increaseCapacity();

public:
    MaxHeap();
    MaxHeap(const MaxHeap& other) = delete;
    MaxHeap& operator=(const MaxHeap& other) = delete;
    ~MaxHeap();

    bool insert(const std::string& id, int riskScore);
    bool getHighestRisk(std::string& id, int& riskScore) const;
    bool removeHighestRisk(std::string& id, int& riskScore);

    int size() const;
    bool isEmpty() const;
    void display() const;
};

#endif
