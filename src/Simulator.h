#ifndef SIMULATOR_H
#define SIMULATOR_H

#include <string>
#include "Graph.h"
#include "HashTable.h"
#include "AVLTree.h"
#include "DecisionTree.h"
#include "Queue.h"
#include "FileManager.h"

class Simulator
{
public:
    Simulator();

    bool loadAll();
    void saveAll();

    void changeHour(int delta);
    void toggleRain();
    void toggleEvent();
    void updateTraffic();

    bool findRoute(const std::string& startText, const std::string& endText);
    void clearRoute();
    void toggleRoad(int roadId);
    bool addRequest(RequestType type, const std::string& startText, const std::string& endText);
    void dispatchNext();

    int lookupPlace(const std::string& text) const;
    std::string roadName(int roadId) const;
    int getTopRoads(int n, TrafficRecord result[]) const;

    const Graph& getGraph() const { return graph; }
    const Queue& getQueue() const { return queue; }
    const Route& getRoute() const { return route; }
    bool hasRoute() const { return routeShown; }
    int getHour() const { return settings.hour; }
    bool isRaining() const { return settings.raining; }
    bool isEventOn() const { return settings.event; }
    const std::string& getMessage() const { return message; }
    bool messageIsError() const { return errorMessage; }

private:
    Graph graph;
    HashTable names;
    DecisionTree tree;
    AVLTree report;
    Queue queue;
    Settings settings;
    Route route;
    bool routeShown;
    std::string message;
    bool errorMessage;

    void setMessage(const std::string& text, bool isError);
    bool readPlace(const std::string& text, const std::string& label, int& id);
    bool readTwoPlaces(const std::string& startText, const std::string& endText, int& start, int& end);
    bool planRoute(int start, int end);
    std::string routeText(const Route& r) const;
    bool isRushHour() const;
};

#endif
