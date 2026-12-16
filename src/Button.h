#ifndef BUTTON_H
#define BUTTON_H

#include <SFML/Graphics.hpp>
#include <string>

class Button
{
public:
    Button(float x, float y, float width, float height, const std::string& label);

    void setLabel(const std::string& newLabel) { label = newLabel; }
    void setHighlighted(bool value) { highlighted = value; }
    bool contains(int mouseX, int mouseY) const;
    void draw(sf::RenderWindow& window, const sf::Font& font) const;

private:
    sf::FloatRect area;
    std::string label;
    bool highlighted;
};

#endif
