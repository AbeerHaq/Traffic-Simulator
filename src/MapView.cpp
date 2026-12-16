#include "MapView.h"
#include "TextUtils.h"
#include <cmath>

const float PI = 3.14159265f;
const float NODE_RADIUS = 16.0f;

MapView::MapView(const sf::Font& f) : font(f)
{
}

sf::Vector2f MapView::nodePosition(const Graph& graph, int nodeId) const
{
    return sf::Vector2f(graph.node(nodeId).x, graph.node(nodeId).y);
}

sf::Color MapView::levelColor(int level) const
{
    if (level == LEVEL_BUSY) return sf::Color(240, 200, 40);
    if (level == LEVEL_JAMMED) return sf::Color(225, 60, 60);
    return sf::Color(70, 190, 90);
}

void MapView::drawLine(sf::RenderWindow& window, sf::Vector2f a, sf::Vector2f b,
                       float thickness, sf::Color color) const
{
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    float length = std::sqrt(dx * dx + dy * dy);

    sf::RectangleShape line(sf::Vector2f(length, thickness));
    line.setOrigin(0, thickness / 2);
    line.setPosition(a);
    line.setRotation(std::atan2(dy, dx) * 180.0f / PI);
    line.setFillColor(color);
    window.draw(line);
}

void MapView::drawLabel(sf::RenderWindow& window, const std::string& str,
                        sf::Vector2f center, unsigned int size) const
{
    sf::Text text(str, font, size);
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2, bounds.top + bounds.height / 2);
    text.setPosition(center);
    text.setFillColor(sf::Color::White);

    sf::RectangleShape back(sf::Vector2f(bounds.width + 8, bounds.height + 6));
    back.setOrigin(back.getSize().x / 2, back.getSize().y / 2);
    back.setPosition(center);
    back.setFillColor(sf::Color(28, 32, 40, 210));

    window.draw(back);
    window.draw(text);
}

void MapView::drawRoads(sf::RenderWindow& window, const Simulator& sim, int selectedRoad) const
{
    const Graph& graph = sim.getGraph();

    for (int i = 0; i < graph.roadCount(); i++)
    {
        const Road& r = graph.road(i);
        sf::Vector2f a = nodePosition(graph, r.from);
        sf::Vector2f b = nodePosition(graph, r.to);

        if (i == selectedRoad)
            drawLine(window, a, b, 14, sf::Color(255, 255, 255, 170));

        if (r.closed)
            drawLine(window, a, b, 4, sf::Color(100, 100, 100));
        else
            drawLine(window, a, b, 6, levelColor(r.level));
    }

    for (int i = 0; i < graph.roadCount(); i++)
    {
        const Road& r = graph.road(i);
        sf::Vector2f mid = (nodePosition(graph, r.from) + nodePosition(graph, r.to)) / 2.0f;

        if (r.closed)
        {
            drawLine(window, mid + sf::Vector2f(-9, -9), mid + sf::Vector2f(9, 9), 4, sf::Color(255, 70, 70));
            drawLine(window, mid + sf::Vector2f(-9, 9), mid + sf::Vector2f(9, -9), 4, sf::Color(255, 70, 70));
        }
        else
        {
            drawLabel(window, formatMinutes(graph.travelTime(i)), mid, 12);
        }
    }
}

void MapView::drawRoute(sf::RenderWindow& window, const Simulator& sim) const
{
    if (!sim.hasRoute())
        return;

    const Route& route = sim.getRoute();
    for (int i = 0; i + 1 < route.nodeCount; i++)
    {
        sf::Vector2f a = nodePosition(sim.getGraph(), route.nodes[i]);
        sf::Vector2f b = nodePosition(sim.getGraph(), route.nodes[i + 1]);
        drawLine(window, a, b, 20, sf::Color(70, 170, 255, 210));
    }
}

void MapView::drawNodes(sf::RenderWindow& window, const Simulator& sim, int startNode, int endNode) const
{
    const Graph& graph = sim.getGraph();

    for (int i = 0; i < graph.nodeCount(); i++)
    {
        sf::CircleShape circle(NODE_RADIUS);
        circle.setOrigin(NODE_RADIUS, NODE_RADIUS);
        circle.setPosition(nodePosition(graph, i));
        circle.setFillColor(sf::Color(235, 238, 245));
        circle.setOutlineThickness(4);

        if (i == startNode)
            circle.setOutlineColor(sf::Color(80, 230, 120));
        else if (i == endNode)
            circle.setOutlineColor(sf::Color(255, 120, 60));
        else
            circle.setOutlineColor(sf::Color(60, 65, 85));
        window.draw(circle);

        sf::Vector2f labelPosition = nodePosition(graph, i) + sf::Vector2f(0, NODE_RADIUS + 14);
        drawLabel(window, prettyName(graph.node(i).name), labelPosition, 14);
    }
}

void MapView::drawLegend(sf::RenderWindow& window) const
{
    const char* names[] = { "Free", "Busy", "Jammed", "Closed", "Route" };
    sf::Color colors[] = { levelColor(LEVEL_FREE), levelColor(LEVEL_BUSY), levelColor(LEVEL_JAMMED),
                           sf::Color(100, 100, 100), sf::Color(70, 170, 255) };

    for (int i = 0; i < 5; i++)
    {
        float x = 20.0f + i * 95.0f;
        sf::RectangleShape box(sf::Vector2f(18, 10));
        box.setPosition(x, MAP_HEIGHT - 26);
        box.setFillColor(colors[i]);
        window.draw(box);

        sf::Text text(names[i], font, 13);
        text.setFillColor(sf::Color(200, 205, 215));
        text.setPosition(x + 24, MAP_HEIGHT - 31);
        window.draw(text);
    }
}

void MapView::draw(sf::RenderWindow& window, const Simulator& sim,
                   int selectedRoad, int startNode, int endNode)
{
    sf::RectangleShape background(sf::Vector2f(MAP_WIDTH, MAP_HEIGHT));
    background.setFillColor(sf::Color(30, 34, 44));
    window.draw(background);

    drawRoute(window, sim);
    drawRoads(window, sim, selectedRoad);
    drawNodes(window, sim, startNode, endNode);
    drawLegend(window);
}

int MapView::nodeAt(const Graph& graph, float x, float y) const
{
    for (int i = 0; i < graph.nodeCount(); i++)
    {
        float dx = x - graph.node(i).x;
        float dy = y - graph.node(i).y;
        if (std::sqrt(dx * dx + dy * dy) <= NODE_RADIUS + 4)
            return i;
    }
    return -1;
}

int MapView::roadAt(const Graph& graph, float x, float y) const
{
    int best = -1;
    float bestDistance = 10.0f;

    for (int i = 0; i < graph.roadCount(); i++)
    {
        sf::Vector2f a = nodePosition(graph, graph.road(i).from);
        sf::Vector2f b = nodePosition(graph, graph.road(i).to);
        float dx = b.x - a.x;
        float dy = b.y - a.y;

        float t = ((x - a.x) * dx + (y - a.y) * dy) / (dx * dx + dy * dy);
        if (t < 0) t = 0;
        if (t > 1) t = 1;

        float px = a.x + t * dx - x;
        float py = a.y + t * dy - y;
        float distance = std::sqrt(px * px + py * py);
        if (distance < bestDistance)
        {
            bestDistance = distance;
            best = i;
        }
    }
    return best;
}
