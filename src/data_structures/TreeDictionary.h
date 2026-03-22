#ifndef TREEDICTIONARY_H
#define TREEDICTIONARY_H

#include "AVLTree.h"
#include <stdexcept>

// Dictionary based on AVL-tree
template<typename TKey, typename TValue>
class TreeDictionary {
private:
    AVLTree<TKey, TValue> tree;

public:
    // Add element
    void add(const TKey& key, const TValue& value) {
        tree.insert(key, value);
    }

    // Get element
    TValue get(const TKey& key) {
        TValue* result = tree.find(key);
        if (!result) {
            throw std::runtime_error("Key not found");
        }
        return *result;
    }

    // Check if key exists
    bool containsKey(const TKey& key) {
        return tree.find(key) != nullptr;
    }

    // Remove element
    void remove(const TKey& key) {
        tree.remove(key);
    }

    // Get size
    int getCount() const {
        return tree.getSize();
    }

    // Check if empty
    bool isEmpty() const {
        return tree.isEmpty();
    }

    // Clear dictionary
    void clear() {
        tree.clear();
    }
};

#endif // TREEDICTIONARY_H
