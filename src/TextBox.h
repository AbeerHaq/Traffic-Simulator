#ifndef TEXTBOX_H
#define TEXTBOX_H

#include <SFML/Graphics.hpp>
#include <string>

class TextBox
{
public:
    TextBox(float x, float y, float width, float height);

    void setText(const std::string& newText) { text = newText; }
    const std::string& getText() const { return text; }
    void setFocus(bool value) { focused = value; }
    bool hasFocus() const { return focused; }
    bool contains(int mouseX, int mouseY) const;
    void typeCharacter(unsigned int unicode);
    void draw(sf::RenderWindow& window, const sf::Font& font) const;

private:
    sf::FloatRect area;
    std::string text;
    bool focused;
    sf::Clock blinkClock;
};

#endif
