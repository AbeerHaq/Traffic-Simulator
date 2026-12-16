#ifndef AVLTREE_H
#define AVLTREE_H

struct TrafficRecord
{
    int roadId;
    int score;
    int hour;
};

struct AVLNode
{
    TrafficRecord data;
    int height;
    AVLNode* left;
    AVLNode* right;
};

class AVLTree
{
public:
    AVLTree();
    ~AVLTree();
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    void insert(const TrafficRecord& record);
    void clear();
    int size() const { return count; }
    int height() const { return heightOf(root); }
    int getTop(int n, TrafficRecord result[]) const;

private:
    AVLNode* root;
    int count;

    int heightOf(AVLNode* node) const;
    void updateHeight(AVLNode* node);
    int balanceOf(AVLNode* node) const;
    bool isSmaller(const TrafficRecord& a, const TrafficRecord& b) const;
    AVLNode* rotateRight(AVLNode* y);
    AVLNode* rotateLeft(AVLNode* x);
    AVLNode* insertNode(AVLNode* node, const TrafficRecord& record);
    void destroy(AVLNode* node);
    void collectTop(AVLNode* node, int n, TrafficRecord result[], int& filled) const;
};

#endif
