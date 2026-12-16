#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <string>
#include "Graph.h"
#include "HashTable.h"
#include "AVLTree.h"
#include "Queue.h"

struct Settings
{
    int hour;
    bool raining;
    bool event;
};

class FileManager
{
public:
    static bool loadMap(const std::string& fileName, Graph& graph,
                        HashTable& names, std::string& error);
    static bool saveMap(const std::string& fileName, const Graph& graph);

    static bool loadTrafficLog(const std::string& fileName, Graph& graph,
                               AVLTree& tree, Settings& settings);
    static bool saveTrafficLog(const std::string& fileName, const Graph& graph,
                               const Settings& settings, const AVLTree& tree);

    static int loadQueue(const std::string& fileName, Queue& queue,
                         const HashTable& names);
    static bool saveQueue(const std::string& fileName, const Queue& queue,
                          const Graph& graph);

    static bool appendHistory(const std::string& fileName, const std::string& line);
};

#endif
