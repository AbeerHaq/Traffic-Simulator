#ifndef APP_H
#define APP_H

#include <SFML/Graphics.hpp>
#include <string>
#include "Simulator.h"
#include "MapView.h"
#include "Button.h"
#include "TextBox.h"

class App
{
public:
    App();
    void run();

private:
    sf::RenderWindow window;
    sf::Font font;
    bool fontLoaded;
    Simulator sim;
    MapView mapView;
    int selectedRoad;

    Button timeMinus, timePlus, rainButton, eventButton, updateButton;
    Button findButton, clearButton, blockButton;
    Button ambulanceButton, fireButton, policeButton, dispatchButton;
    TextBox fromBox, toBox;

    bool loadFont();
    void handleEvents();
    void handleClick(int x, int y);
    void handleMapClick(int x, int y);
    void handlePanelClick(int x, int y);
    void handleKey(sf::Keyboard::Key key);
    void closeApp();

    void drawFrame();
    void drawPanel();
    void drawQueueList();
    void drawReport();
    void drawMessageBar();
    void drawRouteInfo();
    void drawText(const std::string& text, float x, float y, unsigned int size, sf::Color color);
};

#endif
