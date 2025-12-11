#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

enum class BonusType {
    GOOD, //czerwone dodaje punkty
    BAD   //czarne odejmuje punkty
};

class Bonus {
private:
    ConvexShape shape;
    float speed;
    bool active;
    int points; 
    BonusType type;

public:
    Bonus(float x, float y, BonusType t) : speed(2.5f), active(true), type(t) {
        if (type == BonusType::GOOD) {
            points = 50;
            shape.setFillColor(Color::Red);
        } else {
            points = -50; 
            shape.setFillColor(Color::Black);
        }

        //kształt krysztalkow
        shape.setPointCount(4);
        shape.setPoint(0, Vector2f(15.f, 0.f)); 
        shape.setPoint(1, Vector2f(30.f, 15.f)); 
        shape.setPoint(2, Vector2f(15.f, 35.f));  
        shape.setPoint(3, Vector2f(0.f, 15.f));   
        
        shape.setPosition(x, y);
    }

    void update() {
        shape.move(0, speed);
    }

    void draw(RenderTarget& target) {
        target.draw(shape);
    }

    bool checkCollision(const FloatRect& paddleBounds) {
        if (shape.getGlobalBounds().intersects(paddleBounds)) {
            active = false;
            return true;
        }
        return false;
    }

    bool isOutOfBounds(float height) {
        if (shape.getPosition().y > height) {
            active = false;
            return true;
        }
        return false;
    }

    bool isActive() const { return active; }
    int getPoints() const { return points; }
};