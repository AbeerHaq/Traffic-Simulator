#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include "Config.h"

struct Road
{
    int from;
    int to;
    float distance;
    float baseTime;
    bool closed;
    bool mainRoad;
    bool nearEvent;
    int level;
};

struct RoadLink
{
    int roadId;
    RoadLink* next;
};

struct Node
{
    std::string name;
    float x = 0;
    float y = 0;
    RoadLink* firstLink = nullptr;
};

struct Route
{
    bool found = false;
    int nodeCount = 0;
    int nodes[MAX_NODES];
    float totalTime = 0;
};

class Graph
{
public:
    Graph();
    ~Graph();
    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;

    int addNode(const std::string& name, float x, float y);
    int addRoad(int from, int to, float distance, float baseTime,
                bool mainRoad, bool nearEvent, bool closed);
    void clear();

    int nodeCount() const { return numNodes; }
    int roadCount() const { return numRoads; }
    const Node& node(int id) const { return nodes[id]; }
    Road& road(int id) { return roads[id]; }
    const Road& road(int id) const { return roads[id]; }

    float travelTime(int roadId) const;
    Route shortestPath(int start, int end) const;

private:
    Node nodes[MAX_NODES];
    Road roads[MAX_ROADS];
    int numNodes;
    int numRoads;

    void addLink(int nodeId, int roadId);
};

#endif
