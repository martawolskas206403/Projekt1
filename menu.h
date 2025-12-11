#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

using namespace sf;

class Menu {
private:
    int selectedItemIndex;
    Font font;
    std::vector<Text> menuItems;

public:
    Menu(float width, float height);

    void draw(RenderWindow &window);
    void MoveUp();
    void MoveDown();
    
    int getSelectedItem() {return selectedItemIndex; }
};