
#include "AVLTree.h"
#include <iostream>

AVLTree::Node::Node(int value) {
    timeStep = value;
    occurrences = 1;
    height = 1;
    left = nullptr;
    right = nullptr;
}

AVLTree::AVLTree() {
    root = nullptr;
    count = 0;
    distinctCount = 0;
}

AVLTree::~AVLTree() {
    clearTree(root);
}

int AVLTree::getHeight(Node* node) const {
    return node == nullptr ? 0 : node->height;
}

int AVLTree::getBalance(Node* node) const {
    if (node == nullptr) {
        return 0;
    }

    return getHeight(node->left) - getHeight(node->right);
}

int AVLTree::maximum(int a, int b) const {
    return a > b ? a : b;
}

void AVLTree::updateHeight(Node* node) {
    if (node != nullptr) {
        node->height = 1 + maximum(
            getHeight(node->left),
            getHeight(node->right)
        );
    }
}

AVLTree::Node* AVLTree::rotateRight(Node* y) {
    Node* x = y->left;
    Node* temp = x->right;

    x->right = y;
    y->left = temp;

    updateHeight(y);
    updateHeight(x);

    return x;
}

AVLTree::Node* AVLTree::rotateLeft(Node* x) {
    Node* y = x->right;
    Node* temp = y->left;

    y->left = x;
    x->right = temp;

    updateHeight(x);
    updateHeight(y);

    return y;
}

AVLTree::Node* AVLTree::insertNode(Node* node, int value) {
    if (node == nullptr) {
        distinctCount++;
        count++;
        return new Node(value);
    }

    if (value < node->timeStep) {
        node->left = insertNode(node->left, value);
    }
    else if (value > node->timeStep) {
        node->right = insertNode(node->right, value);
    }
    else {
        node->occurrences++;
        count++;
        return node;
    }

    updateHeight(node);

    int balance = getBalance(node);

    if (balance > 1 && value < node->left->timeStep) {
        return rotateRight(node);
    }

    if (balance < -1 && value > node->right->timeStep) {
        return rotateLeft(node);
    }

    if (balance > 1 && value > node->left->timeStep) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1 && value < node->right->timeStep) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

AVLTree::Node* AVLTree::findMinimum(Node* node) const {
    while (node != nullptr && node->left != nullptr) {
        node = node->left;
    }

    return node;
}

AVLTree::Node* AVLTree::removeWholeNode(Node* node, int value) {
    if (node == nullptr) {
        return nullptr;
    }

    if (value < node->timeStep) {
        node->left = removeWholeNode(node->left, value);
    }
    else if (value > node->timeStep) {
        node->right = removeWholeNode(node->right, value);
    }
    else {
        if (node->left == nullptr) {
            Node* temp = node->right;
            delete node;
            return temp;
        }

        if (node->right == nullptr) {
            Node* temp = node->left;
            delete node;
            return temp;
        }
    }

    updateHeight(node);

    int balance = getBalance(node);

    if (balance > 1 && getBalance(node->left) >= 0) {
        return rotateRight(node);
    }

    if (balance > 1 && getBalance(node->left) < 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1 && getBalance(node->right) <= 0) {
        return rotateLeft(node);
    }

    if (balance < -1 && getBalance(node->right) > 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

AVLTree::Node* AVLTree::removeNode(
    Node* node, int value, bool& removed) {

    if (node == nullptr) {
        return nullptr;
    }

    if (value < node->timeStep) {
        node->left = removeNode(node->left, value, removed);
    }
    else if (value > node->timeStep) {
        node->right = removeNode(node->right, value, removed);
    }
    else {
        removed = true;
        count--;

        if (node->occurrences > 1) {
            node->occurrences--;
            return node;
        }

        distinctCount--;

        if (node->left == nullptr || node->right == nullptr) {
            Node* child = node->left != nullptr
                ? node->left
                : node->right;

            delete node;
            return child;
        }

        Node* successor = findMinimum(node->right);

        node->timeStep = successor->timeStep;
        node->occurrences = successor->occurrences;

        node->right = removeWholeNode(
            node->right,
            successor->timeStep
        );

        distinctCount--;
    }

    updateHeight(node);

    int balance = getBalance(node);

    if (balance > 1 && getBalance(node->left) >= 0) {
        return rotateRight(node);
    }

    if (balance > 1 && getBalance(node->left) < 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1 && getBalance(node->right) <= 0) {
        return rotateLeft(node);
    }

    if (balance < -1 && getBalance(node->right) > 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

void AVLTree::insert(int value) {
    root = insertNode(root, value);
}

bool AVLTree::search(int value) const {
    Node* current = root;

    while (current != nullptr) {
        if (current->timeStep == value) {
            return true;
        }

        if (value < current->timeStep) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    return false;
}

bool AVLTree::remove(int value) {
    bool removed = false;
    root = removeNode(root, value, removed);
    return removed;
}

int AVLTree::getOccurrences(int value) const {
    Node* current = root;

    while (current != nullptr) {
        if (current->timeStep == value) {
            return current->occurrences;
        }

        current = value < current->timeStep
            ? current->left
            : current->right;
    }

    return 0;
}

int AVLTree::size() const {
    return count;
}

int AVLTree::distinctSize() const {
    return distinctCount;
}

int AVLTree::height() const {
    return getHeight(root);
}

bool AVLTree::isEmpty() const {
    return root == nullptr;
}

void AVLTree::inorder(Node* node) const {
    if (node == nullptr) {
        return;
    }

    inorder(node->left);

    std::cout << "Time Step: " << node->timeStep
              << " | Transactions: " << node->occurrences
              << '\n';

    inorder(node->right);
}

void AVLTree::displayInOrder() const {
    if (isEmpty()) {
        std::cout << "AVL Tree is empty.\n";
        return;
    }

    inorder(root);
}

void AVLTree::rangeSearch(Node* node, int low, int high) const {
    if (node == nullptr) {
        return;
    }

    if (node->timeStep > low) {
        rangeSearch(node->left, low, high);
    }

    if (node->timeStep >= low && node->timeStep <= high) {
        std::cout << "Time Step: " << node->timeStep
                  << " | Transactions: " << node->occurrences
                  << '\n';
    }

    if (node->timeStep < high) {
        rangeSearch(node->right, low, high);
    }
}

void AVLTree::displayRange(int low, int high) const {
    if (low > high) {
        std::cout << "Invalid range.\n";
        return;
    }

    rangeSearch(root, low, high);
}

bool AVLTree::validateNode(
    Node* node,
    int& calculatedHeight,
    int& totalOccurrences,
    int& totalDistinct) const {

    if (node == nullptr) {
        calculatedHeight = 0;
        return true;
    }

    int leftHeight = 0;
    int rightHeight = 0;

    if (!validateNode(node->left, leftHeight,
                      totalOccurrences, totalDistinct)) {
        return false;
    }

    if (!validateNode(node->right, rightHeight,
                      totalOccurrences, totalDistinct)) {
        return false;
    }

    calculatedHeight = 1 + maximum(leftHeight, rightHeight);

    totalOccurrences += node->occurrences;
    totalDistinct++;

    if (node->height != calculatedHeight) {
        return false;
    }

    int balance = leftHeight - rightHeight;

    return balance >= -1 && balance <= 1;
}

bool AVLTree::isBalanced() const {
    int calculatedHeight = 0;
    int totalOccurrences = 0;
    int totalDistinct = 0;

    bool valid = validateNode(
        root,
        calculatedHeight,
        totalOccurrences,
        totalDistinct
    );

    return valid &&
           totalOccurrences == count &&
           totalDistinct == distinctCount;
}

void AVLTree::clearTree(Node* node) {
    if (node == nullptr) {
        return;
    }

    clearTree(node->left);
    clearTree(node->right);
    delete node;
}

void AVLTree::clear() {
    clearTree(root);
    root = nullptr;
    count = 0;
    distinctCount = 0;
}
