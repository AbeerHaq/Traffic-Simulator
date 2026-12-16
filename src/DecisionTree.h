#ifndef DECISIONTREE_H
#define DECISIONTREE_H

#include <fstream>
#include <string>

enum Question { ASK_RUSH, ASK_RAIN, ASK_EVENT, ASK_MAIN };

struct RoadSituation
{
    bool rushHour;
    bool raining;
    bool eventNearby;
    bool mainRoad;
};

struct TreeNode
{
    bool isLeaf;
    int question;
    int level;
    TreeNode* yes;
    TreeNode* no;
};

class DecisionTree
{
public:
    DecisionTree();
    ~DecisionTree();
    DecisionTree(const DecisionTree&) = delete;
    DecisionTree& operator=(const DecisionTree&) = delete;

    bool loadFromFile(const std::string& fileName);
    bool saveToFile(const std::string& fileName) const;
    int predict(const RoadSituation& situation) const;
    bool isEmpty() const { return root == nullptr; }

private:
    TreeNode* root;

    TreeNode* readNode(std::ifstream& in, bool& ok);
    void writeNode(const TreeNode* node, std::ofstream& out) const;
    int predictFrom(const TreeNode* node, const RoadSituation& situation) const;
    bool answer(int question, const RoadSituation& situation) const;
    void destroy(TreeNode* node);
};

#endif
