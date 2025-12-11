#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

class Paletka 
{
private:
    float x, y;
    float szerokosc, wysokosc;
    float predkosc;
    RectangleShape shape;

public:
    Paletka(float startX, float startY, float szer, float wys, float pred)
        : x(startX), y(startY), szerokosc(szer), wysokosc(wys), predkosc(pred)
    {
        shape.setSize({szerokosc, wysokosc});
        shape.setOrigin(szerokosc / 2.f, wysokosc / 2.f);
        shape.setPosition(x, y);

        shape.setFillColor(Color(75, 0, 130));
        shape.setOutlineColor(Color::White);
        shape.setOutlineThickness(2.f);
    }

    void moveLeft() {
        x -= predkosc;
        shape.setPosition(x, y);
    }

    void moveRight() {
        x += predkosc;
        shape.setPosition(x, y);
    }
    
    void setPosition(float newX, float newY) {
        x = newX;
        y = newY;
        shape.setPosition(x, y);
    }

    void clampToBounds(float width) {
        float half = szerokosc / 2.f;
        if (x - half < 0.f) {
            x = half;
            shape.setPosition(x, y);
        }
        if (x + half > width) {
            x = width - half;
            shape.setPosition(x, y);
        }
    }

    void draw(RenderTarget& target) {
        target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }
    const RectangleShape& getShape() const { return shape; }
};