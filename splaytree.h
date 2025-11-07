#ifndef SPLAYTREE_H_
#define SPLAYTREE_H_

#include <iostream>

template <typename K>
class SplayTree {
private:
    // Node structure for the Splay Tree
    struct Node {
        K key;
        Node* left;
        Node* right;
        Node(const K& k) : key(k), left(nullptr), right(nullptr) {}
    };

    Node* root = nullptr;

    // Helper function to print the tree (in-order traversal)
    void PrintInOrder(Node* n, int level) const {
        if (!n) return;
        PrintInOrder(n->left, level + 1);
        std::cout << n->key << " (" << level << "), ";
        PrintInOrder(n->right, level + 1);
    }

    // Left rotation
    void RotateLeft(Node*& n) {
        Node* r = n->right;
        n->right = r->left;
        r->left = n;
        n = r;
    }

    // Right rotation
    void RotateRight(Node*& n) {
        Node* l = n->left;
        n->left = l->right;
        l->right = n;
        n = l;
    }

    // Recursive splay function
    void Splay(Node*& n, const K& key) {
        if (!n) return;

        // Case 1: Key is in the left subtree
        if (key < n->key) {
            if (!n->left) return;

            // Zig-Zig (Left Left)
            if (key < n->left->key) {
                Splay(n->left->left, key);
                RotateRight(n);
            }
            // Zig-Zag (Left Right)
            else if (key > n->left->key) {
                Splay(n->left->right, key);
                if (n->left->right)
                    RotateLeft(n->left);
            }

            if (n->left)
                RotateRight(n);
        }
        // Case 2: Key is in the right subtree
        else if (key > n->key) {
            if (!n->right) return;

            // Zig-Zig (Right Right)
            if (key > n->right->key) {
                Splay(n->right->right, key);
                RotateLeft(n);
            }
            // Zig-Zag (Right Left)
            else if (key < n->right->key) {
                Splay(n->right->left, key);
                if (n->right->left)
                    RotateRight(n->right);
            }

            if (n->right)
                RotateLeft(n);
        }
        // If key == n->key, it's already at root (done)
    }

    // Helper for inserting a new key
    void InsertNode(Node*& n, const K& key) {
        if (!n) {
            n = new Node(key);
            return;
        }
        if (key < n->key)
            InsertNode(n->left, key);
        else if (key > n->key)
            InsertNode(n->right, key);
        // No duplicates handled — same key is ignored
    }

public:
    // Check if tree contains the key
    bool Contains(const K& key) {
        if (!root) return false;

        Splay(root, key);

        // After splaying, the key (if exists) will be at root
        return root && root->key == key;
    }

    // Insert a new key
    void Insert(const K& key) {
        if (!root) {
            root = new Node(key);
            return;
        }

        Splay(root, key);

        // Key already exists
        if (root->key == key)
            return;

        Node* newNode = new Node(key);

        // If new key is smaller than root
        if (key < root->key) {
            newNode->right = root;
            newNode->left = root->left;
            root->left = nullptr;
        }
        else {
            newNode->left = root;
            newNode->right = root->right;
            root->right = nullptr;
        }

        root = newNode;
    }

    // Print the tree (in-order traversal)
    void Print() {
        PrintInOrder(root, 0);
    }
};

// Q2.1: What are the different splay rotation cases that must be considered?
// Answer:
// 1. Zig – single rotation (node is child of root)
// 2. Zig-Zig – double rotation in same direction (Left-Left or Right-Right)
// 3. Zig-Zag – double rotation in opposite directions (Left-Right or Right-Left)

#endif // SPLAYTREE_H_
