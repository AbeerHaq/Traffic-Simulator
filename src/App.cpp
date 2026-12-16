#include "App.h"
#include "TextUtils.h"
#include <iostream>

const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;
const float PANEL_X = 920;
const float PANEL_WIDTH = 350;

const sf::Color TEXT_COLOR(235, 238, 245);
const sf::Color MUTED_COLOR(160, 168, 185);

App::App()
    : window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Emergency Traffic Simulator",
             sf::Style::Titlebar | sf::Style::Close),
      fontLoaded(false),
      mapView(font),
      selectedRoad(-1),
      timeMinus(1025, 38, 34, 28, "-"),
      timePlus(1145, 38, 34, 28, "+"),
      rainButton(PANEL_X, 72, 170, 28, ""),
      eventButton(1100, 72, 170, 28, ""),
      updateButton(PANEL_X, 108, PANEL_WIDTH, 30, "Update Traffic"),
      findButton(PANEL_X, 210, 170, 28, "Find Route"),
      clearButton(1100, 210, 170, 28, "Clear Route"),
      blockButton(PANEL_X, 264, PANEL_WIDTH, 28, "Block / Open Selected Road"),
      ambulanceButton(PANEL_X, 322, 110, 28, "Ambulance"),
      fireButton(1040, 322, 110, 28, "Fire"),
      policeButton(1160, 322, 110, 28, "Police"),
      dispatchButton(PANEL_X, 356, PANEL_WIDTH, 28, "Dispatch Next Request"),
      fromBox(980, 144, 290, 26),
      toBox(980, 176, 290, 26)
{
    window.setFramerateLimit(60);
    fontLoaded = loadFont();
    sim.loadAll();
    fromBox.setFocus(true);
}

bool App::loadFont()
{
    const char* paths[] = {
        "assets/font.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf"
    };
    for (int i = 0; i < 4; i++)
    {
        if (font.loadFromFile(paths[i]))
            return true;
    }
    std::cerr << "Could not find a font. Put a .ttf file at assets/font.ttf\n";
    return false;
}

void App::run()
{
    if (!fontLoaded)
        return;

    while (window.isOpen())
    {
        handleEvents();
        drawFrame();
    }
}

void App::closeApp()
{
    sim.saveAll();
    window.close();
}

void App::handleEvents()
{
    sf::Event event;
    while (window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
            closeApp();
        else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
            handleClick(event.mouseButton.x, event.mouseButton.y);
        else if (event.type == sf::Event::TextEntered)
        {
            fromBox.typeCharacter(event.text.unicode);
            toBox.typeCharacter(event.text.unicode);
        }
        else if (event.type == sf::Event::KeyPressed)
            handleKey(event.key.code);
    }
}

void App::handleKey(sf::Keyboard::Key key)
{
    if (key == sf::Keyboard::Return)
        sim.findRoute(fromBox.getText(), toBox.getText());
    else if (key == sf::Keyboard::Tab)
    {
        bool fromHadFocus = fromBox.hasFocus();
        fromBox.setFocus(!fromHadFocus);
        toBox.setFocus(fromHadFocus);
    }
}

void App::handleClick(int x, int y)
{
    if (x < MAP_WIDTH && y < MAP_HEIGHT)
        handleMapClick(x, y);
    else
        handlePanelClick(x, y);
}

void App::handleMapClick(int x, int y)
{
    const Graph& graph = sim.getGraph();

    int node = mapView.nodeAt(graph, (float)x, (float)y);
    if (node >= 0)
    {
        std::string name = prettyName(graph.node(node).name);
        if (fromBox.hasFocus())
        {
            fromBox.setText(name);
            fromBox.setFocus(false);
            toBox.setFocus(true);
        }
        else
        {
            toBox.setText(name);
        }
        return;
    }

    selectedRoad = mapView.roadAt(graph, (float)x, (float)y);
}

void App::handlePanelClick(int x, int y)
{
    if (fromBox.contains(x, y))
    {
        fromBox.setFocus(true);
        toBox.setFocus(false);
    }
    else if (toBox.contains(x, y))
    {
        toBox.setFocus(true);
        fromBox.setFocus(false);
    }
    else if (timeMinus.contains(x, y))
        sim.changeHour(-1);
    else if (timePlus.contains(x, y))
        sim.changeHour(1);
    else if (rainButton.contains(x, y))
        sim.toggleRain();
    else if (eventButton.contains(x, y))
        sim.toggleEvent();
    else if (updateButton.contains(x, y))
        sim.updateTraffic();
    else if (findButton.contains(x, y))
        sim.findRoute(fromBox.getText(), toBox.getText());
    else if (clearButton.contains(x, y))
        sim.clearRoute();
    else if (blockButton.contains(x, y))
        sim.toggleRoad(selectedRoad);
    else if (ambulanceButton.contains(x, y))
        sim.addRequest(AMBULANCE, fromBox.getText(), toBox.getText());
    else if (fireButton.contains(x, y))
        sim.addRequest(FIRE, fromBox.getText(), toBox.getText());
    else if (policeButton.contains(x, y))
        sim.addRequest(POLICE, fromBox.getText(), toBox.getText());
    else if (dispatchButton.contains(x, y))
        sim.dispatchNext();
}

void App::drawText(const std::string& str, float x, float y, unsigned int size, sf::Color color)
{
    sf::Text text(str, font, size);
    text.setFillColor(color);
    text.setPosition(x, y);
    window.draw(text);
}

void App::drawFrame()
{
    window.clear(sf::Color(40, 45, 58));

    int startNode = sim.lookupPlace(fromBox.getText());
    int endNode = sim.lookupPlace(toBox.getText());
    mapView.draw(window, sim, selectedRoad, startNode, endNode);
    drawRouteInfo();
    drawPanel();
    drawMessageBar();

    window.display();
}

void App::drawRouteInfo()
{
    if (!sim.hasRoute())
        return;

    sf::RectangleShape box(sf::Vector2f(230, 34));
    box.setPosition(16, 14);
    box.setFillColor(sf::Color(30, 90, 160));
    window.draw(box);
    drawText("Travel time: " + formatMinutes(sim.getRoute().totalTime) + " min", 28, 21, 17, sf::Color::White);
}

void App::drawPanel()
{
    drawText("EMERGENCY TRAFFIC SIMULATOR", PANEL_X, 8, 16, sf::Color(120, 190, 255));

    drawText("Time of day:", PANEL_X, 43, 15, TEXT_COLOR);
    drawText(hourText(sim.getHour()), 1071, 43, 16, sf::Color::White);
    timeMinus.draw(window, font);
    timePlus.draw(window, font);

    rainButton.setLabel(sim.isRaining() ? "Weather: Rain" : "Weather: Clear");
    rainButton.setHighlighted(sim.isRaining());
    eventButton.setLabel(sim.isEventOn() ? "Event: ON" : "Event: OFF");
    eventButton.setHighlighted(sim.isEventOn());
    rainButton.draw(window, font);
    eventButton.draw(window, font);
    updateButton.draw(window, font);

    drawText("From:", PANEL_X, 148, 15, TEXT_COLOR);
    drawText("To:", PANEL_X, 180, 15, TEXT_COLOR);
    fromBox.draw(window, font);
    toBox.draw(window, font);
    findButton.draw(window, font);
    clearButton.draw(window, font);

    if (selectedRoad >= 0)
        drawText("Selected road: " + sim.roadName(selectedRoad), PANEL_X, 244, 14, TEXT_COLOR);
    else
        drawText("Click a road on the map to select it", PANEL_X, 244, 14, MUTED_COLOR);
    blockButton.draw(window, font);

    drawText("Emergency requests (uses From / To):", PANEL_X, 298, 14, TEXT_COLOR);
    ambulanceButton.draw(window, font);
    fireButton.draw(window, font);
    policeButton.draw(window, font);
    dispatchButton.draw(window, font);

    drawQueueList();
    drawReport();
}

void App::drawQueueList()
{
    drawText("Waiting requests: " + std::to_string(sim.getQueue().size()), PANEL_X, 396, 14, sf::Color(120, 190, 255));

    EmergencyRequest request;
    for (int i = 0; i < 4 && sim.getQueue().getAt(i, request); i++)
    {
        const Graph& graph = sim.getGraph();
        std::string line = std::to_string(i + 1) + ". " + requestName(request.type) + ": " +
                           prettyName(graph.node(request.location).name) + " > " +
                           prettyName(graph.node(request.destination).name);
        drawText(line, PANEL_X, 418.0f + i * 18, 13, TEXT_COLOR);
    }
    if (sim.getQueue().size() > 4)
        drawText("+ " + std::to_string(sim.getQueue().size() - 4) + " more", PANEL_X, 490, 13, MUTED_COLOR);
}

void App::drawReport()
{
    drawText("Most congested roads", PANEL_X, 516, 14, sf::Color(120, 190, 255));

    TrafficRecord top[5];
    int n = sim.getTopRoads(5, top);
    if (n == 0)
        drawText("No data yet. Press Update Traffic.", PANEL_X, 540, 13, MUTED_COLOR);

    for (int i = 0; i < n; i++)
    {
        int level = sim.getGraph().road(top[i].roadId).level;
        sf::Color color = (level == LEVEL_JAMMED) ? sf::Color(255, 110, 110)
                        : (level == LEVEL_BUSY)   ? sf::Color(245, 210, 70)
                                                  : sf::Color(110, 220, 130);
        std::string line = std::to_string(i + 1) + ". " + sim.roadName(top[i].roadId) + "  +" +
                           formatMinutes(top[i].score / 10.0f) + " min";
        drawText(line, PANEL_X, 540.0f + i * 20, 13, color);
    }
}

void App::drawMessageBar()
{
    sf::RectangleShape bar(sf::Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT - MAP_HEIGHT));
    bar.setPosition(0, MAP_HEIGHT);
    bar.setFillColor(sf::Color(20, 23, 30));
    window.draw(bar);

    sf::Color color = sim.messageIsError() ? sf::Color(255, 120, 110) : sf::Color(190, 230, 190);
    drawText(sim.getMessage(), 12, MAP_HEIGHT + 6, 15, color);
}
