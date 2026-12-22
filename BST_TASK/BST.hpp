#ifndef BST_HPP
#define BST_HPP

#include <iostream>
#include <ostream>
#include <cstddef>

template <typename T>
class BST {
private:
    struct Node {
        T data;
        Node* left;
        Node* right;

        explicit Node(const T& value)
            : data(value), left(nullptr), right(nullptr) {}
    };

    Node* root;
    std::size_t nodeCount;
    Node* insertNode(Node* node, const T& value) {
        if (node == nullptr) {
            ++nodeCount;
            return new Node(value);
        }
        if (value < node->data) {
            node->left = insertNode(node->left, value);
        } else if (value > node->data) {
            node->right = insertNode(node->right, value);
        }
        return node;
    }
    bool searchNode(Node* node, const T& value) const {
        if (node == nullptr) {
            return false;
        }
        if (value == node->data) {
            return true;
        }
        if (value < node->data) {
            return searchNode(node->left, value);
        }
        return searchNode(node->right, value);
    }
    Node* findMin(Node* node) const {
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }
    Node* deleteNode(Node* node, const T& value) {
        if (node == nullptr) {
            return nullptr;
        }
        if (value < node->data) {
            node->left = deleteNode(node->left, value);
        } else if (value > node->data) {
            node->right = deleteNode(node->right, value);
        } else {
            // Case 1: No children (leaf node)
            if (node->left == nullptr && node->right == nullptr) {
                delete node;
                --nodeCount;
                return nullptr;
            }
            // Case 2: One child
            if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                --nodeCount;
                return temp;
            }
            if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                --nodeCount;
                return temp;
            }
            // Case 3: Two children
            Node* successor = findMin(node->right);
            node->data = successor->data;
            node->right = deleteNode(node->right, successor->data);
        }
        return node;
    }
    void inOrderHelper(Node* node, std::ostream& out) const {
        if (node == nullptr) return;
        inOrderHelper(node->left, out);
        out << node->data << " ";
        inOrderHelper(node->right, out);
    }

    void preOrderHelper(Node* node, std::ostream& out) const {
        if (node == nullptr) return;
        out << node->data << " ";
        preOrderHelper(node->left, out);
        preOrderHelper(node->right, out);
    }

    void postOrderHelper(Node* node, std::ostream& out) const {
        if (node == nullptr) return;
        postOrderHelper(node->left, out);
        postOrderHelper(node->right, out);
        out << node->data << " ";
    }
    void destroyTree(Node* node) {
        if (node == nullptr) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
        --nodeCount;
    }

public:
    BST() : root(nullptr), nodeCount(0) {}
    ~BST() {
        clear();
    }
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete
    void insert(const T& value) {
        root = insertNode(root, value);
    }

    bool search(const T& value) const {
        return searchNode(root, value);
    }

    void remove(const T& value) {
        root = deleteNode(root, value);
    }

    void clear() {
        destroyTree(root);
        root = nullptr;
    }

    bool isEmpty() const {
        return root == nullptr;
    }

    std::size_t size() const {
        return nodeCount;
    }

    void printInOrder(std::ostream& out = std::cout) const {
        inOrderHelper(root, out);
        out << "\n";
    }

    void printPreOrder(std::ostream& out = std::cout) const {
        preOrderHelper(root, out);
        out << "\n";
    }

    void printPostOrder(std::ostream& out = std::cout) const {
        postOrderHelper(root, out);
        out << "\n";
    }
};

#endif