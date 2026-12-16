// Console test for the logic layer (no SFML needed).
// Build: g++ -std=c++11 tests/test_logic.cpp src/Simulator.cpp src/FileManager.cpp src/Graph.cpp
//        src/HashTable.cpp src/AVLTree.cpp src/DecisionTree.cpp src/Queue.cpp src/TextUtils.cpp -Isrc -o test_logic
#include <iostream>
#include "Simulator.h"
#include "TextUtils.h"

void show(Simulator& sim)
{
    std::cout << (sim.messageIsError() ? "[ERROR] " : "[OK]    ") << sim.getMessage() << "\n";
}

int main()
{
    Simulator sim;
    if (!sim.loadAll())
    {
        show(sim);
        return 1;
    }
    show(sim);

    std::cout << "\n--- 12:00, clear weather ---\n";
    sim.changeHour(4);
    sim.updateTraffic();
    sim.findRoute("Sector A", "City Hospital");
    show(sim);

    std::cout << "\n--- block Bridge - City Hospital ---\n";
    sim.toggleRoad(12);
    show(sim);
    sim.findRoute("Sector A", "City Hospital");
    show(sim);
    sim.toggleRoad(12);

    std::cout << "\n--- 08:00 and raining ---\n";
    sim.changeHour(-4);
    sim.toggleRain();
    sim.updateTraffic();
    sim.findRoute("sector a", "city hospital");
    show(sim);

    std::cout << "\n--- congestion report ---\n";
    TrafficRecord top[5];
    int n = sim.getTopRoads(5, top);
    for (int i = 0; i < n; i++)
        std::cout << i + 1 << ". " << sim.roadName(top[i].roadId) << "  "
                  << levelName(sim.getGraph().road(top[i].roadId).level)
                  << "  +" << formatMinutes(top[i].score / 10.0f) << " min\n";

    std::cout << "\n--- queue and dispatch ---\n";
    sim.addRequest(AMBULANCE, "Sector A", "City Hospital");
    sim.addRequest(FIRE, "Stadium", "Station");
    show(sim);
    sim.dispatchNext();
    show(sim);
    sim.dispatchNext();
    show(sim);
    sim.dispatchNext();
    show(sim);

    std::cout << "\n--- bad input ---\n";
    sim.findRoute("", "Mall");              show(sim);
    sim.findRoute("Nowhere", "Mall");       show(sim);
    sim.findRoute("Mall", "mall");          show(sim);
    sim.toggleRoad(-1);                     show(sim);
    sim.addRequest(POLICE, "Park", "Park"); show(sim);
    return 0;
}
