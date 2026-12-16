#include "FileManager.h"
#include "TextUtils.h"
#include <fstream>
#include <sstream>

static bool readNodes(std::ifstream& in, Graph& graph, HashTable& names, std::string& error)
{
    std::string word;
    int count;
    in >> word >> count;
    if (!in || word != "NODES" || count < 1 || count > MAX_NODES)
    {
        error = "roads file: the NODES line is missing or wrong.";
        return false;
    }

    for (int i = 0; i < count; i++)
    {
        std::string name;
        float x, y;
        in >> name >> x >> y;
        if (!in)
        {
            error = "roads file: a node line is incomplete.";
            return false;
        }
        if (names.find(name) != -1)
        {
            error = "roads file: place '" + name + "' is written twice.";
            return false;
        }
        names.insert(name, graph.addNode(name, x, y));
    }
    return true;
}

static bool readRoads(std::ifstream& in, Graph& graph, const HashTable& names, std::string& error)
{
    std::string word;
    int count;
    in >> word >> count;
    if (!in || word != "ROADS" || count < 0 || count > MAX_ROADS)
    {
        error = "roads file: the ROADS line is missing or wrong.";
        return false;
    }

    for (int i = 0; i < count; i++)
    {
        std::string from, to, type, status, nearby;
        float distance, baseTime;
        in >> from >> to >> distance >> baseTime >> type >> status >> nearby;
        if (!in)
        {
            error = "roads file: a road line is incomplete.";
            return false;
        }

        int a = names.find(from);
        int b = names.find(to);
        if (a < 0 || b < 0)
        {
            error = "roads file: road uses an unknown place (" + from + " - " + to + ").";
            return false;
        }
        if (a == b || distance <= 0 || baseTime <= 0)
        {
            error = "roads file: bad numbers on road " + from + " - " + to + ".";
            return false;
        }
        if ((type != "main" && type != "side") ||
            (status != "open" && status != "closed") ||
            (nearby != "event" && nearby != "normal"))
        {
            error = "roads file: unknown word on road " + from + " - " + to + ".";
            return false;
        }

        graph.addRoad(a, b, distance, baseTime, type == "main",
                      nearby == "event", status == "closed");
    }
    return true;
}

bool FileManager::loadMap(const std::string& fileName, Graph& graph,
                          HashTable& names, std::string& error)
{
    std::ifstream in(fileName);
    if (!in)
    {
        error = "Cannot open " + fileName + ". Run the program from the project folder.";
        return false;
    }

    graph.clear();
    names.clear();
    if (!readNodes(in, graph, names, error) || !readRoads(in, graph, names, error))
    {
        graph.clear();
        names.clear();
        return false;
    }
    return true;
}

bool FileManager::saveMap(const std::string& fileName, const Graph& graph)
{
    std::ofstream out(fileName);
    if (!out)
        return false;

    out << "NODES " << graph.nodeCount() << "\n";
    for (int i = 0; i < graph.nodeCount(); i++)
    {
        const Node& n = graph.node(i);
        out << n.name << " " << n.x << " " << n.y << "\n";
    }

    out << "ROADS " << graph.roadCount() << "\n";
    for (int i = 0; i < graph.roadCount(); i++)
    {
        const Road& r = graph.road(i);
        out << graph.node(r.from).name << " " << graph.node(r.to).name << " "
            << r.distance << " " << r.baseTime << " "
            << (r.mainRoad ? "main" : "side") << " "
            << (r.closed ? "closed" : "open") << " "
            << (r.nearEvent ? "event" : "normal") << "\n";
    }
    return true;
}

bool FileManager::loadTrafficLog(const std::string& fileName, Graph& graph,
                                 AVLTree& tree, Settings& settings)
{
    std::ifstream in(fileName);
    if (!in)
        return true;

    std::string word;
    int raining, event;
    in >> word;
    if (in.eof())
        return true;

    in >> settings.hour >> raining >> event;
    if (!in || word != "SETTINGS" || settings.hour < 0 || settings.hour > 23)
        return false;
    settings.raining = (raining != 0);
    settings.event = (event != 0);

    TrafficRecord record;
    int level;
    while (in >> record.roadId >> level >> record.score >> record.hour)
    {
        if (record.roadId < 0 || record.roadId >= graph.roadCount() ||
            level < LEVEL_FREE || level > LEVEL_JAMMED)
            return false;
        graph.road(record.roadId).level = level;
        tree.insert(record);
    }
    return in.eof();
}

bool FileManager::saveTrafficLog(const std::string& fileName, const Graph& graph,
                                 const Settings& settings, const AVLTree& tree)
{
    std::ofstream out(fileName);
    if (!out)
        return false;

    out << "SETTINGS " << settings.hour << " " << (settings.raining ? 1 : 0)
        << " " << (settings.event ? 1 : 0) << "\n";

    if (tree.size() == 0)
        return true;

    TrafficRecord records[MAX_ROADS];
    int n = tree.getTop(MAX_ROADS, records);
    for (int i = 0; i < n; i++)
    {
        out << records[i].roadId << " " << graph.road(records[i].roadId).level << " "
            << records[i].score << " " << records[i].hour << "\n";
    }
    return true;
}

int FileManager::loadQueue(const std::string& fileName, Queue& queue, const HashTable& names)
{
    std::ifstream in(fileName);
    if (!in)
        return 0;

    int skipped = 0;
    std::string line;
    while (std::getline(in, line))
    {
        if (line.find_first_not_of(" \t\r\n") == std::string::npos)
            continue;

        std::istringstream words(line);
        std::string code, from, to;
        words >> code >> from >> to;

        EmergencyRequest request;
        request.location = names.find(from);
        request.destination = names.find(to);
        bool valid = parseRequestCode(code, request.type) &&
                     request.location >= 0 && request.destination >= 0 &&
                     request.location != request.destination &&
                     queue.size() < MAX_REQUESTS;
        if (valid)
            queue.enqueue(request);
        else
            skipped++;
    }
    return skipped;
}

bool FileManager::saveQueue(const std::string& fileName, const Queue& queue, const Graph& graph)
{
    std::ofstream out(fileName);
    if (!out)
        return false;

    EmergencyRequest request;
    for (int i = 0; i < queue.size(); i++)
    {
        queue.getAt(i, request);
        out << requestCode(request.type) << " "
            << graph.node(request.location).name << " "
            << graph.node(request.destination).name << "\n";
    }
    return true;
}

bool FileManager::appendHistory(const std::string& fileName, const std::string& line)
{
    std::ofstream out(fileName, std::ios::app);
    if (!out)
        return false;
    out << line << "\n";
    return true;
}
