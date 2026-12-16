#include "Simulator.h"
#include "TextUtils.h"

static const std::string ROADS_FILE = "data/roads.txt";
static const std::string TREE_FILE = "data/decision_tree.txt";
static const std::string LOG_FILE = "data/traffic_log.txt";
static const std::string QUEUE_FILE = "data/emergency_queue.txt";
static const std::string HISTORY_FILE = "data/dispatch_history.txt";

Simulator::Simulator()
{
    settings.hour = 8;
    settings.raining = false;
    settings.event = false;
    routeShown = false;
    errorMessage = false;
}

void Simulator::setMessage(const std::string& text, bool isError)
{
    message = text;
    errorMessage = isError;
}

bool Simulator::loadAll()
{
    std::string error;
    if (!FileManager::loadMap(ROADS_FILE, graph, names, error))
    {
        setMessage(error, true);
        return false;
    }

    std::string problems;

    if (!tree.loadFromFile(TREE_FILE))
        problems += "Could not read " + TREE_FILE + " (prediction is off). ";

    if (!FileManager::loadTrafficLog(LOG_FILE, graph, report, settings))
    {
        problems += "Could not read " + LOG_FILE + " (starting fresh). ";
        for (int i = 0; i < graph.roadCount(); i++)
            graph.road(i).level = LEVEL_FREE;
        report.clear();
    }

    int skipped = FileManager::loadQueue(QUEUE_FILE, queue, names);
    if (skipped > 0)
        problems += "Some lines in " + QUEUE_FILE + " were ignored. ";

    if (problems.empty())
        setMessage("Ready. Set the time, weather and event, then press Update Traffic.", false);
    else
        setMessage(problems, true);
    return true;
}

void Simulator::saveAll()
{
    FileManager::saveMap(ROADS_FILE, graph);
    FileManager::saveTrafficLog(LOG_FILE, graph, settings, report);
    FileManager::saveQueue(QUEUE_FILE, queue, graph);
    tree.saveToFile(TREE_FILE);
}

bool Simulator::isRushHour() const
{
    int h = settings.hour;
    return (h >= 7 && h <= 9) || (h >= 16 && h <= 18);
}

void Simulator::changeHour(int delta)
{
    settings.hour = (settings.hour + delta + 24) % 24;
    setMessage("Settings changed. Press Update Traffic to apply them.", false);
}

void Simulator::toggleRain()
{
    settings.raining = !settings.raining;
    setMessage("Settings changed. Press Update Traffic to apply them.", false);
}

void Simulator::toggleEvent()
{
    settings.event = !settings.event;
    setMessage("Settings changed. Press Update Traffic to apply them.", false);
}

void Simulator::updateTraffic()
{
    if (tree.isEmpty())
    {
        setMessage("The decision tree is not loaded, so traffic cannot be predicted.", true);
        return;
    }

    report.clear();
    for (int i = 0; i < graph.roadCount(); i++)
    {
        Road& r = graph.road(i);

        RoadSituation situation;
        situation.rushHour = isRushHour();
        situation.raining = settings.raining;
        situation.eventNearby = settings.event && r.nearEvent;
        situation.mainRoad = r.mainRoad;
        r.level = tree.predict(situation);

        TrafficRecord record;
        record.roadId = i;
        record.score = (int)(r.baseTime * (levelFactor(r.level) - 1.0f) * 10 + 0.5f);
        record.hour = settings.hour;
        report.insert(record);
    }

    clearRoute();
    FileManager::saveTrafficLog(LOG_FILE, graph, settings, report);
    setMessage("Traffic updated for " + hourText(settings.hour) + ".", false);
}

void Simulator::clearRoute()
{
    routeShown = false;
    route.found = false;
    route.nodeCount = 0;
}

int Simulator::lookupPlace(const std::string& text) const
{
    return names.find(text);
}

bool Simulator::readPlace(const std::string& text, const std::string& label, int& id)
{
    if (cleanName(text).empty())
    {
        setMessage("Please type the " + label + " place.", true);
        return false;
    }
    id = names.find(text);
    if (id < 0)
    {
        setMessage("Unknown place: " + text, true);
        return false;
    }
    return true;
}

bool Simulator::readTwoPlaces(const std::string& startText, const std::string& endText,
                              int& start, int& end)
{
    if (!readPlace(startText, "start", start) || !readPlace(endText, "destination", end))
        return false;
    if (start == end)
    {
        setMessage("Start and destination are the same place.", true);
        return false;
    }
    return true;
}

std::string Simulator::routeText(const Route& r) const
{
    std::string text;
    for (int i = 0; i < r.nodeCount; i++)
    {
        if (i > 0)
            text += " > ";
        text += prettyName(graph.node(r.nodes[i]).name);
    }
    return text;
}

bool Simulator::planRoute(int start, int end)
{
    route = graph.shortestPath(start, end);
    if (!route.found)
    {
        routeShown = false;
        setMessage("No open road connects these places right now.", true);
        return false;
    }
    routeShown = true;
    return true;
}

bool Simulator::findRoute(const std::string& startText, const std::string& endText)
{
    int start, end;
    if (!readTwoPlaces(startText, endText, start, end))
        return false;
    if (!planRoute(start, end))
        return false;

    setMessage("Fastest route: " + routeText(route) + "  (" + formatMinutes(route.totalTime) + " min)", false);
    return true;
}

void Simulator::toggleRoad(int roadId)
{
    if (roadId < 0 || roadId >= graph.roadCount())
    {
        setMessage("Click a road on the map first.", true);
        return;
    }

    Road& r = graph.road(roadId);
    r.closed = !r.closed;
    clearRoute();
    FileManager::saveMap(ROADS_FILE, graph);

    if (r.closed)
        setMessage(roadName(roadId) + " is now CLOSED. Press Find Route again.", false);
    else
        setMessage(roadName(roadId) + " is open again.", false);
}

std::string Simulator::roadName(int roadId) const
{
    const Road& r = graph.road(roadId);
    return prettyName(graph.node(r.from).name) + " - " + prettyName(graph.node(r.to).name);
}

bool Simulator::addRequest(RequestType type, const std::string& startText, const std::string& endText)
{
    int start, end;
    if (!readTwoPlaces(startText, endText, start, end))
        return false;
    if (queue.size() >= MAX_REQUESTS)
    {
        setMessage("The request list is full.", true);
        return false;
    }

    EmergencyRequest request;
    request.type = type;
    request.location = start;
    request.destination = end;
    queue.enqueue(request);
    FileManager::saveQueue(QUEUE_FILE, queue, graph);

    setMessage(requestName(type) + " request added. Waiting: " + std::to_string(queue.size()), false);
    return true;
}

void Simulator::dispatchNext()
{
    EmergencyRequest request;
    if (!queue.peek(request))
    {
        setMessage("No requests are waiting.", true);
        return;
    }

    if (!planRoute(request.location, request.destination))
    {
        setMessage("Cannot reach the destination now. The request stays in the list.", true);
        return;
    }

    queue.dequeue(request);
    FileManager::saveQueue(QUEUE_FILE, queue, graph);

    std::string text = routeText(route);
    std::string time = formatMinutes(route.totalTime);
    FileManager::appendHistory(HISTORY_FILE, requestCode(request.type) + " | " + text +
                               " | " + time + " min | traffic at " + hourText(settings.hour));
    setMessage(requestName(request.type) + " sent: " + text + "  (" + time + " min)", false);
}

int Simulator::getTopRoads(int n, TrafficRecord result[]) const
{
    return report.getTop(n, result);
}
