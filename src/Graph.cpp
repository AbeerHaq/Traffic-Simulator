#include "Graph.h"

const float INFINITE_TIME = 1000000.0f;

Graph::Graph()
{
    numNodes = 0;
    numRoads = 0;
}

Graph::~Graph()
{
    clear();
}

void Graph::clear()
{
    for (int i = 0; i < numNodes; i++)
    {
        RoadLink* link = nodes[i].firstLink;
        while (link != nullptr)
        {
            RoadLink* nextLink = link->next;
            delete link;
            link = nextLink;
        }
        nodes[i].firstLink = nullptr;
    }
    numNodes = 0;
    numRoads = 0;
}

int Graph::addNode(const std::string& name, float x, float y)
{
    if (numNodes >= MAX_NODES)
        return -1;

    nodes[numNodes].name = name;
    nodes[numNodes].x = x;
    nodes[numNodes].y = y;
    nodes[numNodes].firstLink = nullptr;
    numNodes++;
    return numNodes - 1;
}

void Graph::addLink(int nodeId, int roadId)
{
    RoadLink* link = new RoadLink;
    link->roadId = roadId;
    link->next = nodes[nodeId].firstLink;
    nodes[nodeId].firstLink = link;
}

int Graph::addRoad(int from, int to, float distance, float baseTime,
                   bool mainRoad, bool nearEvent, bool closed)
{
    if (numRoads >= MAX_ROADS)
        return -1;
    if (from < 0 || from >= numNodes || to < 0 || to >= numNodes || from == to)
        return -1;

    Road& r = roads[numRoads];
    r.from = from;
    r.to = to;
    r.distance = distance;
    r.baseTime = baseTime;
    r.closed = closed;
    r.mainRoad = mainRoad;
    r.nearEvent = nearEvent;
    r.level = LEVEL_FREE;

    addLink(from, numRoads);
    addLink(to, numRoads);
    numRoads++;
    return numRoads - 1;
}

float Graph::travelTime(int roadId) const
{
    const Road& r = roads[roadId];
    return r.baseTime * levelFactor(r.level);
}

Route Graph::shortestPath(int start, int end) const
{
    Route route;
    float dist[MAX_NODES];
    int previous[MAX_NODES];
    bool done[MAX_NODES];

    for (int i = 0; i < numNodes; i++)
    {
        dist[i] = INFINITE_TIME;
        previous[i] = -1;
        done[i] = false;
    }
    dist[start] = 0;

    for (int step = 0; step < numNodes; step++)
    {
        int u = -1;
        for (int i = 0; i < numNodes; i++)
        {
            if (!done[i] && dist[i] < INFINITE_TIME && (u == -1 || dist[i] < dist[u]))
                u = i;
        }
        if (u == -1 || u == end)
            break;
        done[u] = true;

        for (RoadLink* link = nodes[u].firstLink; link != nullptr; link = link->next)
        {
            const Road& r = roads[link->roadId];
            if (r.closed)
                continue;

            int v = (r.from == u) ? r.to : r.from;
            float newTime = dist[u] + travelTime(link->roadId);
            if (newTime < dist[v])
            {
                dist[v] = newTime;
                previous[v] = u;
            }
        }
    }

    if (dist[end] >= INFINITE_TIME)
        return route;

    int backwards[MAX_NODES];
    int count = 0;
    for (int at = end; at != -1; at = previous[at])
        backwards[count++] = at;

    route.found = true;
    route.totalTime = dist[end];
    route.nodeCount = count;
    for (int i = 0; i < count; i++)
        route.nodes[i] = backwards[count - 1 - i];
    return route;
}
