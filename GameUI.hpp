#ifndef GAMEUI_HPP
#define GAMEUI_HPP

#include <SFML/Graphics.hpp>
#include "TicTacToe.hpp"
#include <string>

enum class UIState{
  START_SCREEN,
  PLAYING,
  END_SCREEN
};

class GameUI{
private:
    TicTacToe* game;
    UIState state;
    float windowSize;
    float cellSize;
    bool gameOver;
    std::string endMessage;

    int inputN;
    int inputK;

    sf::Font font;

    sf::RectangleShape btnStart;
    sf::RectangleShape btnNewGame;
    sf::RectangleShape btnNMinus, btnNPlus;
    sf::RectangleShape btnKMinus, btnKPlus;

    void render(sf::RenderWindow& window);
    void handleMouseClick(int x, int y);
    void updateHoverEffects(sf::RenderWindow& window);
    
    bool isMouseOver(const sf::RectangleShape& button, sf::RenderWindow& window);
    void drawThickLine(sf::RenderWindow& window, sf::Vector2f p1, sf::Vector2f p2, float thickness, sf::Color color);
    void setupButtons();

public:
    GameUI(float winSize = 600.0f);
    ~GameUI();
    void run();
};

#endif
