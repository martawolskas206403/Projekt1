#include "Game.h"
#include <sstream>
#include <iostream>

Game::Game(float width, float height)
    : m_width(width), m_height(height),
      m_paletka(width / 2.f, height - 40.f, 100.f, 20.f, 8.f),
      m_pilka(width / 2.f, height - 60.f, 3.f, -3.5f, 9.f), 
      m_gameOver(false),
      m_score(0)
{
    // Ścieżka do czcionki - upewnij się, że plik istnieje lub ścieżka systemowa jest poprawna
    if (!m_font.loadFromFile("C:/Windows/Fonts/arial.ttf")) 
    {
        if (!m_font.loadFromFile("arial.ttf")) 
        {
             std::cerr << "BLAD CZCIONKI" << std::endl;
        }
    }

    m_scoreText.setFont(m_font);
    m_scoreText.setCharacterSize(24);
    m_scoreText.setFillColor(Color(199, 21, 133)); // Ciemny róż
    m_scoreText.setPosition(10.f, 10.f);
    m_scoreText.setString("Punkty: 0");

    initLevel();
}

void Game::initLevel() {
    m_bloki.clear();
    m_bonusy.clear(); 

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 6;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float PRZERWA = 4.f;
    const float OFFSET_Y = 60.f;
    const float ROZMIAR_BLOKU_X = (m_width - (ILOSC_KOLUMN - 1) * PRZERWA) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; ++y) {
        for (int x = 0; x < ILOSC_KOLUMN; ++x) {
            float posX = x * (ROZMIAR_BLOKU_X + PRZERWA);
            float posY = OFFSET_Y + y * (ROZMIAR_BLOKU_Y + PRZERWA);
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            m_bloki.emplace_back(Vector2f(posX, posY), Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L );
            
        }
    }
}

void Game::spawnBonus(float x, float y) 
{
    if (rand() % 3 == 0) 
    { 
        BonusType type = (rand() % 10 < 7) ? BonusType::GOOD : BonusType::BAD;
        m_bonusy.emplace_back(x, y, type);
    }
}

void Game::reset() 
{
    m_gameOver = false;
    m_score = 0;
    m_scoreText.setString("Punkty: 0");
    m_paletka.setPosition(m_width / 2.f, m_height - 40.f);
    m_pilka.setPosition(m_width / 2.f, m_height - 60.f);
    m_pilka.setVelocity(3.f, -3.5f);
    initLevel(); 
}

void Game::update(Time dt) 
{
    if (m_gameOver) return;

    if (Keyboard::isKeyPressed(Keyboard::F5)) 
    {
        m_savedState.capture(m_paletka, m_pilka, m_bloki, m_score);
        
        if (m_savedState.saveToFile("savegame.txt")) cout << "Zapisano!" << endl;
    }

    if (Keyboard::isKeyPressed(Keyboard::A) || Keyboard::isKeyPressed(Keyboard::Left)) 
    {
        m_paletka.moveLeft();
    }
    if (Keyboard::isKeyPressed(Keyboard::D) || Keyboard::isKeyPressed(Keyboard::Right)) 
    {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(m_width);

    m_pilka.move();
    m_pilka.collideWalls(m_width, m_height);
    m_pilka.collidePaddle(m_paletka);

    for (size_t i = 0; i < m_bonusy.size(); ) 
    {
        m_bonusy[i].update(); 
        if (m_bonusy[i].checkCollision(m_paletka.getShape().getGlobalBounds())) 
        {
            m_score += m_bonusy[i].getPoints(); 
            if (m_score < 0) m_score = 0;
            m_bonusy.erase(m_bonusy.begin() + i); 
        }
        else if (m_bonusy[i].isOutOfBounds(m_height)) {
            m_bonusy.erase(m_bonusy.begin() + i);
        }
        else {
            ++i;
        }
    }

    for (int i = static_cast<int>(m_bloki.size()) - 1; i >= 0; --i) 
    {
        Stone &s = m_bloki[i];
        if (s.isDestroyed()) continue;

        FloatRect ballBounds = m_pilka.getShape().getGlobalBounds();
        FloatRect blockBounds = s.getGlobalBounds();

        if (ballBounds.intersects(blockBounds)) 
        {
            m_pilka.bounceY(); 
            s.trafienie();
            m_score += 10; 

            if (s.isDestroyed()) 
            {
                spawnBonus(s.getPosition().x, s.getPosition().y);
                m_bloki.erase(m_bloki.begin() + i);
                m_score += 50; 
            }
        }
    }

    std::stringstream ss;
    ss << "Points: " << m_score;
    m_scoreText.setString(ss.str());

    if (m_pilka.getY() - m_pilka.getRadius() > m_height) 
    {
        cout << "GAME OVER!" << endl;
        m_gameOver = true;
    }
}

void Game::render(RenderTarget& target) 
{
    target.clear(Color(255, 228, 225)); 

    m_paletka.draw(target);
    m_pilka.draw(target);

    for (const auto &blok : m_bloki) {
        blok.draw(target);
    }

    for (auto &bonus : m_bonusy) {
        bonus.draw(target);
    }

    target.draw(m_scoreText);
}

//obsługa wczytywania punktów
bool Game::loadGame() 
{
    if (m_savedState.loadFromFile("savegame.txt")) {
        m_savedState.apply(m_paletka, m_pilka, m_bloki);
        
        m_score = m_savedState.getScore();
        
        std::stringstream ss;
        ss << "Points: " << m_score;
        m_scoreText.setString(ss.str());

        m_gameOver = false;
        return true;
    }
    return false;
}