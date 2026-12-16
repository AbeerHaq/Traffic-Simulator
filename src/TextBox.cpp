#include "TextBox.h"

TextBox::TextBox(float x, float y, float width, float height)
    : area(x, y, width, height), focused(false)
{
}

bool TextBox::contains(int mouseX, int mouseY) const
{
    return area.contains((float)mouseX, (float)mouseY);
}

void TextBox::typeCharacter(unsigned int unicode)
{
    if (!focused)
        return;

    if (unicode == 8)
    {
        if (!text.empty())
            text.erase(text.size() - 1);
    }
    else if (unicode >= 32 && unicode < 127 && text.size() < 24)
    {
        text += (char)unicode;
    }
}

void TextBox::draw(sf::RenderWindow& window, const sf::Font& font) const
{
    sf::RectangleShape box(sf::Vector2f(area.width, area.height));
    box.setPosition(area.left, area.top);
    box.setFillColor(sf::Color(25, 28, 36));
    box.setOutlineThickness(2);
    box.setOutlineColor(focused ? sf::Color(80, 170, 255) : sf::Color(90, 95, 110));
    window.draw(box);

    std::string shown = text;
    bool caretVisible = focused && ((int)(blinkClock.getElapsedTime().asMilliseconds() / 500) % 2 == 0);
    if (caretVisible)
        shown += "|";

    sf::Text label(shown, font, 15);
    label.setFillColor(sf::Color::White);
    label.setPosition(area.left + 8, area.top + 3);
    window.draw(label);
}
