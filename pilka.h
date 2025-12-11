#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>
#include <iostream>
#include "Paletka.h"

using namespace std;
using namespace sf;

class Pilka 
{
private:
    float x, y;
    float vx, vy;
    float radius;
    CircleShape shape;

public:
    Pilka(float startX, float startY, float startVx, float startVy, float r)
        : x(startX), y(startY), vx(startVx), vy(startVy), radius(r)
    {
        shape.setRadius(radius);
        shape.setOrigin(radius, radius); 
        shape.setPosition(x, y);

        shape.setFillColor(Color(75, 0, 130));
        shape.setOutlineThickness(1.f);
        shape.setOutlineColor(Color::White);
    }

    void move() 
    {
        x += vx;
        y += vy;
        shape.setPosition(x, y);
    }

    void bounceX() { vx = -vx; }
    void bounceY() { vy = -vy; }

    void collideWalls(float width, float height) 
    {
        if (x - radius <= 0.f) 
        {
            x = radius;
            bounceX();
            shape.setPosition(x, y);
        }
        if (x + radius >= width) 
        {
            x = width - radius;
            bounceX();
            shape.setPosition(x, y);
        }
        if (y - radius <= 0.f) 
        {
            y = radius;
            bounceY();
            shape.setPosition(x, y);
        }
    }

    bool collidePaddle(const Paletka& p) 
    {
        float palX = p.getX();
        float palY = p.getY();
        float palW = p.getSzerokosc();
        float palH = p.getWysokosc();
        float palLeft = palX - palW / 2.f;
        float palRight = palX + palW / 2.f;
        float palTop = palY - palH / 2.f;

        bool horizontallyAbove = (x >= palLeft) && (x <= palRight);
        bool touchingTop = (y + radius) >= palTop;
        bool cameFromAbove = (y - radius) < palTop;

        if (horizontallyAbove && touchingTop && cameFromAbove && vy > 0.f) 
        {
            vy = -abs(vy);
            y = palTop - radius;
            shape.setPosition(x, y);
            return true;
        }
        return false;
    }

    void draw(RenderTarget& target) 
    {
        target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }

    void setPosition(float nx, float ny) 
    {
        x = nx;
        y = ny;
        shape.setPosition(x, y);
    }
    void reflect(const Vector2f& normal) 
    {
        float dot = vx * normal.x + vy * normal.y;
        vx = vx - 2.f * dot * normal.x;
        vy = vy - 2.f * dot * normal.y;
    }
    void setVelocity(float nvx, float nvy) 
    {
        vx = nvx;
        vy = nvy;
    }
    const CircleShape& getShape() const {return shape; }
};