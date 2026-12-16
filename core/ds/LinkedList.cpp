
#include "LinkedList.h"
#include <iostream>

LinkedList::Node::Node(const std::string& value) {
    data = value;
    next = nullptr;
}

LinkedList::LinkedList() {
    head = nullptr;
    tail = nullptr;
    count = 0;
}

LinkedList::~LinkedList() {
    clear();
}

bool LinkedList::insertAtStart(const std::string& value) {
    Node* newNode = new Node(value);

    newNode->next = head;
    head = newNode;

    if (tail == nullptr) {
        tail = newNode;
    }

    count++;
    return true;
}

bool LinkedList::insertAtEnd(const std::string& value) {
    Node* newNode = new Node(value);

    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }

    count++;
    return true;
}

bool LinkedList::insertAt(int index, const std::string& value) {
    if (index < 0 || index > count) {
        return false;
    }

    if (index == 0) {
        return insertAtStart(value);
    }

    if (index == count) {
        return insertAtEnd(value);
    }

    Node* current = head;

    for (int i = 0; i < index - 1; i++) {
        current = current->next;
    }

    Node* newNode = new Node(value);
    newNode->next = current->next;
    current->next = newNode;

    count++;
    return true;
}

bool LinkedList::remove(const std::string& value) {
    if (head == nullptr) {
        return false;
    }

    if (head->data == value) {
        Node* temp = head;
        head = head->next;

        if (head == nullptr) {
            tail = nullptr;
        }

        delete temp;
        count--;
        return true;
    }

    Node* current = head;

    while (current->next != nullptr &&
           current->next->data != value) {
        current = current->next;
    }

    if (current->next == nullptr) {
        return false;
    }

    Node* temp = current->next;
    current->next = temp->next;

    if (temp == tail) {
        tail = current;
    }

    delete temp;
    count--;
    return true;
}

bool LinkedList::removeAt(int index) {
    if (index < 0 || index >= count) {
        return false;
    }

    if (index == 0) {
        Node* temp = head;
        head = head->next;

        if (head == nullptr) {
            tail = nullptr;
        }

        delete temp;
        count--;
        return true;
    }

    Node* current = head;

    for (int i = 0; i < index - 1; i++) {
        current = current->next;
    }

    Node* temp = current->next;
    current->next = temp->next;

    if (temp == tail) {
        tail = current;
    }

    delete temp;
    count--;
    return true;
}

bool LinkedList::search(const std::string& value) const {
    Node* current = head;

    while (current != nullptr) {
        if (current->data == value) {
            return true;
        }

        current = current->next;
    }

    return false;
}

bool LinkedList::get(int index, std::string& value) const {
    if (index < 0 || index >= count) {
        return false;
    }

    Node* current = head;

    for (int i = 0; i < index; i++) {
        current = current->next;
    }

    value = current->data;
    return true;
}

int LinkedList::size() const {
    return count;
}

bool LinkedList::isEmpty() const {
    return head == nullptr;
}

void LinkedList::display() const {
    Node* current = head;

    while (current != nullptr) {
        std::cout << current->data << " -> ";
        current = current->next;
    }

    std::cout << "NULL\n";
}

void LinkedList::clear() {
    Node* current = head;

    while (current != nullptr) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }

    head = nullptr;
    tail = nullptr;
    count = 0;
}
