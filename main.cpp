#include <SFML/Graphics.hpp>
#include <iostream>

#include "Game.h"
#include "Menu.h"

using namespace std;
using namespace sf;

enum class AppState 
{ 
    Menu, 
    Playing 
};

int main() 
{
    RenderWindow window(VideoMode(640, 480), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    Game game(window.getSize().x, window.getSize().y);

    AppState currentState = AppState::Menu;
    Clock clock; 

    while (window.isOpen()) 
    {
        Time dt = clock.restart();
        Event event;

        while (window.pollEvent(event)) 
        {
            if (event.type == Event::Closed)
                window.close();

            if (currentState == AppState::Menu) 
            {
                if (event.type == Event::KeyPressed) 
                {
                    if (event.key.code == Keyboard::Up) 
                    {
                        menu.MoveUp();
                    }
                    if (event.key.code == Keyboard::Down) 
                    {
                        menu.MoveDown();
                    }
                    if (event.key.code == Keyboard::Enter) 
                    {
                        int opcja = menu.getSelectedItem();
                        
                        if (opcja == 0) 
                        {
                            cout << "Start nowej gry..." << endl;
                            game.reset(); 
                            currentState = AppState::Playing;
                        }
                        else if (opcja == 1) 
                        {
                            cout << "Proba wczytania zapisu..." << endl;
                            if (game.loadGame()) 
                            {
                                cout << "UDALO SIE! Wznawianie gry." << endl;
                                currentState = AppState::Playing;
                            } else {
                                cout << "BLAD: Nie znaleziono pliku savegame.txt lub blad odczytu." << endl;
                            }
                        }
                        else if (opcja == 2) {
                            window.close();
                        }
                    }
                }
            }
            else if (currentState == AppState::Playing) 
            {
                if (event.type == Event::KeyPressed) 
                {
                    if (event.key.code == Keyboard::Escape) 
                    {
                        currentState = AppState::Menu;
                    }
                }
            }
        }

        if (currentState == AppState::Playing) 
        {
            game.update(dt);
            
            if (game.isGameOver()) 
            {
                currentState = AppState::Menu;
            }
        }

        window.clear(Color(20, 20, 30)); 

        if (currentState == AppState::Menu) 
        {
            menu.draw(window);
        }
        else if (currentState == AppState::Playing) 
        {
            game.render(window);
        }

        window.display();
    }

    return 0;
}