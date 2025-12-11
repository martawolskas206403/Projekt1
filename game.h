#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <sstream>

#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include "Bonus.h"
#include "GameState.h"

using namespace std;
using namespace sf;

class Game {
private:
    Paletka m_paletka;
    Pilka m_pilka;
    vector<Stone> m_bloki;
    vector<Bonus> m_bonusy;

    float m_width;
    float m_height;
    bool m_gameOver;

    GameState m_savedState; 

    Font m_font;
    Text m_scoreText;
    int m_score;

    void initLevel(); 
    void spawnBonus(float x, float y);

public:
    Game(float width, float height); 

    void reset();
    void update(Time dt);
    void render(RenderTarget& target);
    bool loadGame(); 
    bool isGameOver() const {return m_gameOver; }
};