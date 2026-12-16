#include "AVLTree.h"

AVLTree::AVLTree()
{
    root = nullptr;
    count = 0;
}

AVLTree::~AVLTree()
{
    clear();
}

void AVLTree::clear()
{
    destroy(root);
    root = nullptr;
    count = 0;
}

void AVLTree::destroy(AVLNode* node)
{
    if (node == nullptr)
        return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

int AVLTree::heightOf(AVLNode* node) const
{
    if (node == nullptr)
        return 0;
    return node->height;
}

void AVLTree::updateHeight(AVLNode* node)
{
    int leftHeight = heightOf(node->left);
    int rightHeight = heightOf(node->right);
    node->height = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

int AVLTree::balanceOf(AVLNode* node) const
{
    if (node == nullptr)
        return 0;
    return heightOf(node->left) - heightOf(node->right);
}

bool AVLTree::isSmaller(const TrafficRecord& a, const TrafficRecord& b) const
{
    if (a.score != b.score)
        return a.score < b.score;
    return a.roadId < b.roadId;
}

AVLNode* AVLTree::rotateRight(AVLNode* y)
{
    AVLNode* x = y->left;
    y->left = x->right;
    x->right = y;
    updateHeight(y);
    updateHeight(x);
    return x;
}

AVLNode* AVLTree::rotateLeft(AVLNode* x)
{
    AVLNode* y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

AVLNode* AVLTree::insertNode(AVLNode* node, const TrafficRecord& record)
{
    if (node == nullptr)
    {
        AVLNode* newNode = new AVLNode;
        newNode->data = record;
        newNode->height = 1;
        newNode->left = nullptr;
        newNode->right = nullptr;
        count++;
        return newNode;
    }

    if (isSmaller(record, node->data))
        node->left = insertNode(node->left, record);
    else if (isSmaller(node->data, record))
        node->right = insertNode(node->right, record);
    else
    {
        node->data = record;
        return node;
    }

    updateHeight(node);
    int balance = balanceOf(node);

    if (balance > 1 && isSmaller(record, node->left->data))
        return rotateRight(node);

    if (balance < -1 && isSmaller(node->right->data, record))
        return rotateLeft(node);

    if (balance > 1)
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1)
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

void AVLTree::insert(const TrafficRecord& record)
{
    root = insertNode(root, record);
}

void AVLTree::collectTop(AVLNode* node, int n, TrafficRecord result[], int& filled) const
{
    if (node == nullptr || filled >= n)
        return;

    collectTop(node->right, n, result, filled);
    if (filled < n)
    {
        result[filled] = node->data;
        filled++;
    }
    collectTop(node->left, n, result, filled);
}

int AVLTree::getTop(int n, TrafficRecord result[]) const
{
    int filled = 0;
    collectTop(root, n, result, filled);
    return filled;
}
