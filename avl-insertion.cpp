#include <algorithm>
#include <iostream>
#include <vector>

struct Node
{
    int key;
    Node *left;
    Node *right;
    int height;

    explicit Node(int val) : key(val), left(nullptr), right(nullptr), height(1) {}
};

int getHeight(Node *node)
{
    return node ? node->height : 0;
}

int getBalance(Node *node)
{
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

void updateHeight(Node *node)
{
    if (node)
    {
        node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
    }
}

// Right Rotation (LL fix)
Node *rotateRight(Node *y)
{
    Node *x = y->left;
    Node *T2 = x->right;

    x->right = y;
    y->left = T2;

    updateHeight(y);
    updateHeight(x);

    return x;
}

// Left Rotation (RR fix)
Node *rotateLeft(Node *x)
{
    Node *y = x->right;
    Node *T2 = y->left;

    y->left = x;
    x->right = T2;

    updateHeight(x);
    updateHeight(y);

    return y;
}

Node *insertAVL(Node *node, int key, bool verbose = false)
{
    if (!node)
    {
        return new Node(key);
    }

    if (key < node->key)
    {
        node->left = insertAVL(node->left, key, verbose);
    }
    else if (key > node->key)
    {
        node->right = insertAVL(node->right, key, verbose);
    }
    else
    {
        return node; // Duplicate keys ignored
    }

    updateHeight(node);
    int balance = getBalance(node);

    if (verbose && (balance > 1 || balance < -1))
    {
        std::cout << "[Imbalance detected at node " << node->key
                  << " with BF = " << balance << "]\n";
    }

    // Left-Left (LL)
    if (balance > 1 && key < node->left->key)
    {
        if (verbose)
            std::cout << "Applying Right Rotation (LL) at " << node->key << "\n";
        return rotateRight(node);
    }

    // Right-Right (RR)
    if (balance < -1 && key > node->right->key)
    {
        if (verbose)
            std::cout << "Applying Left Rotation (RR) at " << node->key << "\n";
        return rotateLeft(node);
    }

    // Left-Right (LR)
    if (balance > 1 && key > node->left->key)
    {
        if (verbose)
            std::cout << "Applying Left-Right Rotation (LR) at " << node->key << "\n";
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    // Right-Left (RL)
    if (balance < -1 && key < node->right->key)
    {
        if (verbose)
            std::cout << "Applying Right-Left Rotation (RL) at " << node->key << "\n";
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

void printPreOrder(Node *root)
{
    if (!root)
        return;
    std::cout << root->key << "(bf=" << getBalance(root) << ") ";
    printPreOrder(root->left);
    printPreOrder(root->right);
}

void printInOrder(Node *root)
{
    if (!root)
        return;
    printInOrder(root->left);
    std::cout << root->key << " ";
    printInOrder(root->right);
}

int main()
{
    Node *root = nullptr;
    std::vector<int> initialElements = {40, 30, 50, 20, 60, 35, 45, 46, 41, 70};

    for (int val : initialElements)
    {
        root = insertAVL(root, val, false);
    }

    std::cout << "Initial AVL Pre-order (with BF):\n";
    printPreOrder(root);
    std::cout << "\n\nInserting 44...\n";

    root = insertAVL(root, 44, true);

    std::cout << "\nBalanced AVL Pre-order (with BF):\n";
    printPreOrder(root);
    std::cout << "\nBalanced AVL In-order (sorted check):\n";
    printInOrder(root);
    std::cout << "\n";

    return 0;
}