#include <iostream>
#include <string>
using namespace std;

class BST {
private:
    struct Node {
        string transactionID;
        Node *left;
        Node *right;

        Node(string id) {
            transactionID = id;
            left = NULL;
            right = NULL;
        }
    };

    Node *root;
    int count;

    Node* insertNode(Node *current, string id) {
        if (current == NULL) {
            count++;
            return new Node(id);
        }

        if (id < current->transactionID) {
            current->left = insertNode(current->left, id);
        }
        else if (id > current->transactionID) {
            current->right = insertNode(current->right, id);
        }

        return current;
    }

    bool searchNode(Node *current, string id) {
        if (current == NULL) {
            return false;
        }

        if (current->transactionID == id) {
            return true;
        }

        if (id < current->transactionID) {
            return searchNode(current->left, id);
        }

        return searchNode(current->right, id);
    }

    Node* findMinimum(Node *current) {
        while (current != NULL && current->left != NULL) {
            current = current->left;
        }

        return current;
    }

    Node* removeNode(Node *current, string id) {
        if (current == NULL) {
            return NULL;
        }

        if (id < current->transactionID) {
            current->left = removeNode(current->left, id);
        }
        else if (id > current->transactionID) {
            current->right = removeNode(current->right, id);
        }
        else {
            if (current->left == NULL) {
                Node *temp = current->right;
                delete current;
                count--;
                return temp;
            }
            else if (current->right == NULL) {
                Node *temp = current->left;
                delete current;
                count--;
                return temp;
            }

            Node *temp = findMinimum(current->right);
            current->transactionID = temp->transactionID;
            current->right = removeNode(current->right, temp->transactionID);
        }

        return current;
    }

    void inorder(Node *current) {
        if (current != NULL) {
            inorder(current->left);
            cout << current->transactionID << endl;
            inorder(current->right);
        }
    }

    void preorder(Node *current) {
        if (current != NULL) {
            cout << current->transactionID << endl;
            preorder(current->left);
            preorder(current->right);
        }
    }

    void postorder(Node *current) {
        if (current != NULL) {
            postorder(current->left);
            postorder(current->right);
            cout << current->transactionID << endl;
        }
    }

    void clearTree(Node *current) {
        if (current != NULL) {
            clearTree(current->left);
            clearTree(current->right);
            delete current;
        }
    }

public:
    BST() {
        root = NULL;
        count = 0;
    }

    ~BST() {
        clearTree(root);
    }

    bool insert(string id) {
        if (search(id)) {
            return false;
        }

        root = insertNode(root, id);
        return true;
    }

    bool search(string id) {
        return searchNode(root, id);
    }

    bool remove(string id) {
        if (!search(id)) {
            return false;
        }

        root = removeNode(root, id);
        return true;
    }

    void displayInOrder() {
        if (root == NULL) {
            cout << "BST is empty." << endl;
            return;
        }

        inorder(root);
    }

    void displayPreOrder() {
        if (root == NULL) {
            cout << "BST is empty." << endl;
            return;
        }

        preorder(root);
    }

    void displayPostOrder() {
        if (root == NULL) {
            cout << "BST is empty." << endl;
            return;
        }

        postorder(root);
    }

    int size() {
        return count;
    }

    bool isEmpty() {
        return root == NULL;
    }
};