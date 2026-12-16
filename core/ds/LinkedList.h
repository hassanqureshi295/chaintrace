
#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <string>

class LinkedList {
private:
    struct Node {
        std::string data;
        Node* next;

        Node(const std::string& value);
    };

    Node* head;
    Node* tail;
    int count;

public:
    LinkedList();
    LinkedList(const LinkedList& other) = delete;
    LinkedList& operator=(const LinkedList& other) = delete;
    ~LinkedList();

    bool insertAtStart(const std::string& value);
    bool insertAtEnd(const std::string& value);
    bool insertAt(int index, const std::string& value);

    bool remove(const std::string& value);
    bool removeAt(int index);

    bool search(const std::string& value) const;
    bool get(int index, std::string& value) const;

    int size() const;
    bool isEmpty() const;

    void display() const;
    void clear();
};

#endif
