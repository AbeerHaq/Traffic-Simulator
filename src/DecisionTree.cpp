#include "DecisionTree.h"
#include "Config.h"

DecisionTree::DecisionTree()
{
    root = nullptr;
}

DecisionTree::~DecisionTree()
{
    destroy(root);
}

void DecisionTree::destroy(TreeNode* node)
{
    if (node == nullptr)
        return;
    destroy(node->yes);
    destroy(node->no);
    delete node;
}

static const char* questionNames[] = { "RUSH", "RAIN", "EVENT", "MAIN" };

TreeNode* DecisionTree::readNode(std::ifstream& in, bool& ok)
{
    std::string kind;
    in >> kind;
    if (!in)
    {
        ok = false;
        return nullptr;
    }

    TreeNode* node = new TreeNode;
    node->isLeaf = false;
    node->question = 0;
    node->level = 0;
    node->yes = nullptr;
    node->no = nullptr;

    if (kind == "L")
    {
        node->isLeaf = true;
        in >> node->level;
        if (!in || node->level < LEVEL_FREE || node->level > LEVEL_JAMMED)
            ok = false;
    }
    else if (kind == "Q")
    {
        std::string name;
        in >> name;
        bool known = false;
        for (int i = 0; i < 4; i++)
        {
            if (name == questionNames[i])
            {
                node->question = i;
                known = true;
            }
        }
        if (!known)
        {
            ok = false;
            return node;
        }
        node->yes = readNode(in, ok);
        if (ok)
            node->no = readNode(in, ok);
    }
    else
    {
        ok = false;
    }
    return node;
}

bool DecisionTree::loadFromFile(const std::string& fileName)
{
    std::ifstream in(fileName);
    if (!in)
        return false;

    destroy(root);
    root = nullptr;

    bool ok = true;
    root = readNode(in, ok);
    if (!ok)
    {
        destroy(root);
        root = nullptr;
        return false;
    }
    return true;
}

void DecisionTree::writeNode(const TreeNode* node, std::ofstream& out) const
{
    if (node == nullptr)
        return;

    if (node->isLeaf)
    {
        out << "L " << node->level << "\n";
        return;
    }
    out << "Q " << questionNames[node->question] << "\n";
    writeNode(node->yes, out);
    writeNode(node->no, out);
}

bool DecisionTree::saveToFile(const std::string& fileName) const
{
    if (root == nullptr)
        return false;
    std::ofstream out(fileName);
    if (!out)
        return false;
    writeNode(root, out);
    return true;
}

bool DecisionTree::answer(int question, const RoadSituation& situation) const
{
    if (question == ASK_RUSH)  return situation.rushHour;
    if (question == ASK_RAIN)  return situation.raining;
    if (question == ASK_EVENT) return situation.eventNearby;
    return situation.mainRoad;
}

int DecisionTree::predictFrom(const TreeNode* node, const RoadSituation& situation) const
{
    if (node->isLeaf)
        return node->level;

    if (answer(node->question, situation))
        return predictFrom(node->yes, situation);
    return predictFrom(node->no, situation);
}

int DecisionTree::predict(const RoadSituation& situation) const
{
    if (root == nullptr)
        return LEVEL_FREE;
    return predictFrom(root, situation);
}
