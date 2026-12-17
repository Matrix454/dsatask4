///this is an impelementation of an AVL tree which performs balance checks after addition of new elements.
#include <algorithm>
#include <iostream>

using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
    int height;

    Node(int val) : key(val), left(nullptr), right(nullptr), height(1) {}
};

// Safely get height of a node (empty/null node has height 0)
int getHeight(Node* node) {
    return node ? node->height : 0;
}

// Balance factor = left height - right height
// Healthy range is -1, 0, or 1
int getBalance(Node* node) {
    if (!node) return 0;
    return getHeight(node->left) - getHeight(node->right);
}

// Update a node's height based on its children
void updateHeight(Node* node) {
    if (node) {
        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    }
}

// Right rotation (used when the tree leans too far left)
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* movedSubtree = x->right;

    // Perform rotation
    x->right = y;
    y->left = movedSubtree;

    // Update heights (child first, then new parent)
    updateHeight(y);
    updateHeight(x);

    return x; // New root of this subtree
}

// Left rotation (used when the tree leans too far right)
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* movedSubtree = y->left;

    // Perform rotation
    y->left = x;
    x->right = movedSubtree;

    // Update heights (child first, then new parent)
    updateHeight(x);
    updateHeight(y);

    return y; // New root of this subtree
}

// Check balance and fix imbalances around `node`
Node* balanceNode(Node* node, int insertedKey) {
    int balance = getBalance(node);

    // 1. Left-Left case
    if (balance > 1 && insertedKey < node->left->key) {
        return rightRotate(node);
    }

    // 2. Right-Right case
    if (balance < -1 && insertedKey > node->right->key) {
        return leftRotate(node);
    }

    // 3. Left-Right case
    if (balance > 1 && insertedKey > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // 4. Right-Left case
    if (balance < -1 && insertedKey < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node; // Already balanced!
}

// Insert a key and rebalance on the way back up
Node* insert(Node* node, int key) {
    // Step 1: Normal BST insertion
    if (!node) {
        return new Node(key);
    }

    if (key < node->key) {
        node->left = insert(node->left, key);
    } else if (key > node->key) {
        node->right = insert(node->right, key);
    } else {
        // Duplicate keys aren't inserted in this simple version
        return node;
    }

    // Step 2: Update this node's height
    updateHeight(node);

    // Step 3: Check if imbalanced and fix it
    return balanceNode(node, key);
}

// Print keys in sorted order along with their balance factors
void printInOrder(Node* root) {
    if (!root) return;
    printInOrder(root->left);
    cout << root->key << "(bf:" << getBalance(root) << ") ";
    printInOrder(root->right);
}

// Clean up allocated memory
void freeTree(Node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    Node* root = nullptr;

    // Inserting 10, 20, 30 in ascending order would make a straight line
    // in a normal BST, but the AVL tree rotates to stay balanced.
    int values[] = {10, 20, 30, 40, 50, 25};

    for (int val : values) {
        root = insert(root, val);
        cout << "After inserting " << val << " -> ";
        printInOrder(root);
        cout << "(root: " << root->key << ")\n";
    }

    freeTree(root);
    return 0;
}
