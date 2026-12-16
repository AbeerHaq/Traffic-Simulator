#ifndef MAPVIEW_H
#define MAPVIEW_H

#include <SFML/Graphics.hpp>
#include "Simulator.h"

class MapView
{
public:
    MapView(const sf::Font& font);

    void draw(sf::RenderWindow& window, const Simulator& sim,
              int selectedRoad, int startNode, int endNode);
    int nodeAt(const Graph& graph, float x, float y) const;
    int roadAt(const Graph& graph, float x, float y) const;

private:
    const sf::Font& font;

    sf::Vector2f nodePosition(const Graph& graph, int nodeId) const;
    sf::Color levelColor(int level) const;
    void drawLine(sf::RenderWindow& window, sf::Vector2f a, sf::Vector2f b,
                  float thickness, sf::Color color) const;
    void drawLabel(sf::RenderWindow& window, const std::string& text,
                   sf::Vector2f center, unsigned int size) const;
    void drawRoads(sf::RenderWindow& window, const Simulator& sim, int selectedRoad) const;
    void drawRoute(sf::RenderWindow& window, const Simulator& sim) const;
    void drawNodes(sf::RenderWindow& window, const Simulator& sim, int startNode, int endNode) const;
    void drawLegend(sf::RenderWindow& window) const;
};

#endif
