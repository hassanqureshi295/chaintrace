
#ifndef AVL_TREE_H
#define AVL_TREE_H

class AVLTree {
private:
    struct Node {
        int timeStep;
        int occurrences;
        int height;
        Node* left;
        Node* right;

        Node(int value);
    };

    Node* root;
    int count;
    int distinctCount;

    int getHeight(Node* node) const;
    int getBalance(Node* node) const;
    int maximum(int a, int b) const;
    void updateHeight(Node* node);

    Node* rotateRight(Node* node);
    Node* rotateLeft(Node* node);

    Node* insertNode(Node* node, int value);
    Node* removeNode(Node* node, int value, bool& removed);
    Node* removeWholeNode(Node* node, int value);
    Node* findMinimum(Node* node) const;

    void clearTree(Node* node);
    void inorder(Node* node) const;
    void rangeSearch(Node* node, int low, int high) const;
    bool validateNode(Node* node, int& calculatedHeight,
                      int& totalOccurrences,
                      int& totalDistinct) const;

public:
    AVLTree();
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;
    ~AVLTree();

    void insert(int value);
    bool search(int value) const;
    bool remove(int value);

    int getOccurrences(int value) const;
    int size() const;
    int distinctSize() const;
    int height() const;

    bool isEmpty() const;
    bool isBalanced() const;

    void displayInOrder() const;
    void displayRange(int low, int high) const;
    void clear();
};

#endif
