#include "Menu.h"
#include <iostream>

Menu::Menu(float width, float height) 
{
    if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) 
    {
        if (!font.loadFromFile("arial.ttf")) 
        {
            exit(1);
        }
    }

    std::string opcje[] = { "NOWA GRA", "WCZYTAJ GRE", "WYJSCIE" };
    int iloscOpcji = 3; 

    for (int i = 0; i < iloscOpcji; i++) {
        Text text;
        text.setFont(font);
        text.setString(opcje[i]);
        text.setCharacterSize(35); 
        text.setFillColor(Color(255, 192, 203));
        text.setOutlineColor(Color::Magenta);
        text.setOutlineThickness(1);

        FloatRect textRect = text.getLocalBounds();
        text.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
        text.setPosition(Vector2f(width / 2.f, height / (iloscOpcji + 1.f) * (i + 1)));

        menuItems.push_back(text);
    }

    selectedItemIndex = 0;
    if (!menuItems.empty()) 
    {
        menuItems[0].setFillColor(Color(255, 20, 147)); 
    }
}

void Menu::draw(RenderWindow &window) 
{
    for (const auto &item : menuItems) 
    {
        window.draw(item);
    }
}

void Menu::MoveUp() {
    if (selectedItemIndex - 1 >= 0) 
    {
        menuItems[selectedItemIndex].setFillColor(Color(255, 192, 203)); 
        selectedItemIndex--;
        menuItems[selectedItemIndex].setFillColor(Color(255, 20, 147));
    }
}

void Menu::MoveDown() {
    if (selectedItemIndex + 1 < static_cast<int>(menuItems.size())) 
    {
        menuItems[selectedItemIndex].setFillColor(Color(255, 192, 203));
        selectedItemIndex++;
        menuItems[selectedItemIndex].setFillColor(Color(255, 20, 147));
    }
}