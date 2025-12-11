#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <fstream>
#include <iostream>
#include <string>

#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

using namespace sf;
using namespace std;

struct BlockData {
    float x, y;
    int hp;
};

class GameState {
private:
    Vector2f paddlePosition;
    Vector2f ballPosition;
    Vector2f ballVelocity;
    int savedScore;
    vector<BlockData> blocks;

public:
    GameState() : savedScore(0) {}

    void capture(const Paletka& paddle, const Pilka& ball, const vector<Stone>& stones, int score) {
        paddlePosition = Vector2f(paddle.getX(), paddle.getY());
        ballPosition = Vector2f(ball.getX(), ball.getY());
        ballVelocity = Vector2f(ball.getVx(), ball.getVy());
        savedScore = score;

        blocks.clear();
        for (const auto& s : stones) {
            if (!s.isDestroyed()) {
                BlockData data;
                data.x = s.getPosition().x;
                data.y = s.getPosition().y;
                data.hp = s.getHP();
                blocks.push_back(data);
            }
        }
    }

    //zapis do pliku
    bool saveToFile(const string& filename) 
    {
        ofstream file(filename); 
        if (!file.is_open()) return false;

        file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
        file << "BALL " << ballPosition.x << " " << ballPosition.y << " " << ballVelocity.x << " " << ballVelocity.y << "\n";

        file << "SCORE " << savedScore << "\n"; 

        file << "BLOCKS " << blocks.size() << "\n";
        for (const auto& block : blocks) {
            file << block.x << " " << block.y << " " << block.hp << "\n";
        }

        file.close();
        return true;
    }

    //odczyt z pliku
    bool loadFromFile(const string& filename) 
    {
        ifstream file(filename);
        if (!file.is_open()) return false;

        string label;

        if (!(file >> label >> paddlePosition.x >> paddlePosition.y)) return false;

        if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y)) return false;

        if (!(file >> label >> savedScore)) return false;

        int blocksCount;
        if (!(file >> label >> blocksCount)) return false;
        
        blocks.clear(); 
        for (int i = 0; i < blocksCount; ++i) 
        {
            float x, y;
            int hp;
            file >> x >> y >> hp;
            blocks.push_back({x, y, hp});
        }

        file.close();
        return true;
    }

    void apply(Paletka& p, Pilka& b, vector<Stone>& stones) 
    {
        p.setPosition(paddlePosition.x, paddlePosition.y);
        
        b.setPosition(ballPosition.x, ballPosition.y);
        b.setVelocity(ballVelocity.x, ballVelocity.y);

        stones.clear();
        
        const float SCREEN_WIDTH = 640.f;
        const int ILOSC_KOLUMN = 6;
        const float PRZERWA = 4.f;
        const float ROZMIAR_BLOKU_X = (SCREEN_WIDTH - (ILOSC_KOLUMN - 1) * PRZERWA) / ILOSC_KOLUMN;
        const float ROZMIAR_BLOKU_Y = 25.f;
        Vector2f size(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y);

        for (const auto& data : blocks) 
        {
            stones.emplace_back(Vector2f(data.x, data.y), size, data.hp);
        }
    }

    int getScore() const {
        return savedScore;
    }
};