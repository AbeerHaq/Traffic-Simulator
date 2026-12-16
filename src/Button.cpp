#include "Button.h"

Button::Button(float x, float y, float width, float height, const std::string& text)
    : area(x, y, width, height), label(text), highlighted(false)
{
}

bool Button::contains(int mouseX, int mouseY) const
{
    return area.contains((float)mouseX, (float)mouseY);
}

void Button::draw(sf::RenderWindow& window, const sf::Font& font) const
{
    sf::Vector2i mouse = sf::Mouse::getPosition(window);
    bool hover = contains(mouse.x, mouse.y);

    sf::RectangleShape box(sf::Vector2f(area.width, area.height));
    box.setPosition(area.left, area.top);
    if (highlighted)
        box.setFillColor(sf::Color(40, 120, 200));
    else if (hover)
        box.setFillColor(sf::Color(85, 100, 135));
    else
        box.setFillColor(sf::Color(65, 75, 100));
    window.draw(box);

    sf::Text text(label, font, 14);
    text.setFillColor(sf::Color::White);
    sf::FloatRect bounds = text.getLocalBounds();
    text.setPosition(area.left + (area.width - bounds.width) / 2 - bounds.left,
                     area.top + (area.height - bounds.height) / 2 - bounds.top);
    window.draw(text);
}
