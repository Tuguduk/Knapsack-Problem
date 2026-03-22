#ifndef AVLTREE_H
#define AVLTREE_H

#include <algorithm>

template <typename Key, typename Value>
class AVLTree {
private:
    struct Node {
        Key key;
        Value value;
        Node* left;
        Node* right;
        int height;

        Node(const Key& k, const Value& v)
            : key(k), value(v), left(nullptr), right(nullptr), height(1) {}
    };

    Node* root;

    int height(Node* n) {
        return n ? n->height : 0;
    }

    int balanceFactor(Node* n) {
        return height(n->right) - height(n->left);
    }

    void fixHeight(Node* n) {
        int hl = height(n->left);
        int hr = height(n->right);
        n->height = (hl > hr ? hl : hr) + 1;
    }

    Node* rotateRight(Node* p) {
        Node* q = p->left;
        p->left = q->right;
        q->right = p;
        fixHeight(p);
        fixHeight(q);
        return q;
    }

    Node* rotateLeft(Node* q) {
        Node* p = q->right;
        q->right = p->left;
        p->left = q;
        fixHeight(q);
        fixHeight(p);
        return p;
    }

    Node* balance(Node* n) {
        fixHeight(n);
        if (balanceFactor(n) == 2) {
            if (balanceFactor(n->right) < 0)
                n->right = rotateRight(n->right);
            return rotateLeft(n);
        }
        if (balanceFactor(n) == -2) {
            if (balanceFactor(n->left) > 0)
                n->left = rotateLeft(n->left);
            return rotateRight(n);
        }
        return n;
    }

    Node* insert(Node* n, const Key& k, const Value& v) {
        if (!n) return new Node(k, v);
        if (k < n->key)
            n->left = insert(n->left, k, v);
        else if (k > n->key)
            n->right = insert(n->right, k, v);
        else
            n->value = v;
        return balance(n);
    }

    Node* findMin(Node* n) const {
        return n->left ? findMin(n->left) : n;
    }

    Node* removeMin(Node* n) {
        if (!n->left) return n->right;
        n->left = removeMin(n->left);
        return balance(n);
    }

    Node* remove(Node* n, const Key& k) {
        if (!n) return nullptr;
        if (k < n->key)
            n->left = remove(n->left, k);
        else if (k > n->key)
            n->right = remove(n->right, k);
        else {
            Node* l = n->left;
            Node* r = n->right;
            delete n;
            if (!r) return l;
            Node* min = findMin(r);
            min->right = removeMin(r);
            min->left = l;
            return balance(min);
        }
        return balance(n);
    }

    Value* find(Node* n, const Key& k) const {
        if (!n) return nullptr;
        if (k == n->key) return &n->value;
        if (k < n->key) return find(n->left, k);
        return find(n->right, k);
    }

    void clearHelper(Node* n) {
        if (!n) return;
        clearHelper(n->left);
        clearHelper(n->right);
        delete n;
    }

public:
    AVLTree() : root(nullptr) {}

    ~AVLTree() {
        clearHelper(root);
    }

    void clear() {
        clearHelper(root);
        root = nullptr;
    }

    void insert(const Key& k, const Value& v) {
        root = insert(root, k, v);
    }

    void remove(const Key& k) {
        root = remove(root, k);
    }

    Value* find(const Key& k) const {
        return find(root, k);
    }
};

#endif // AVLTREE_H
