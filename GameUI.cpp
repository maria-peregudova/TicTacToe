#include "GameUI.hpp"
#include <iostream>
#include <cmath>

using namespace std;

GameUI::GameUI(float winSize):
  game(nullptr), state(UIState::START_SCREEN),
  windowSize(winSize), gameOver(false),
  inputN(3), inputK(3){
    
    if(!font.loadFromFile("arial.ttf")){
        cout << "ERROR: Couldn't find the font file arial.ttf. Please insure it is placed in the same folder as the rest of the game files!\n";
    }
    setupButtons();
}

GameUI::~GameUI(){
  if(game){
    delete game;
  }
}

void GameUI::setupButtons(){

    btnNMinus.setSize(sf::Vector2f(40, 40)); btnNMinus.setPosition(350, 215);
    btnNPlus.setSize(sf::Vector2f(40, 40));  btnNPlus.setPosition(470, 215);
    
    btnKMinus.setSize(sf::Vector2f(40, 40)); btnKMinus.setPosition(350, 315);
    btnKPlus.setSize(sf::Vector2f(40, 40));  btnKPlus.setPosition(470, 315);

    btnStart.setSize(sf::Vector2f(200, 60));   btnStart.setPosition(200, 450);
    btnNewGame.setSize(sf::Vector2f(220, 60)); btnNewGame.setPosition(190, 350);
}

bool GameUI::isMouseOver(const sf::RectangleShape& button, sf::RenderWindow& window){
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);

    return button.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
}

void GameUI::drawThickLine(sf::RenderWindow& window, sf::Vector2f p1, sf::Vector2f p2, float thickness, sf::Color color){
    sf::Vector2f dir = p2 - p1;
    float length = sqrt(dir.x * dir.x + dir.y * dir.y);
    sf::RectangleShape line(sf::Vector2f(length, thickness));
    
    line.setOrigin(0, thickness / 2.0f);
    line.setPosition(p1);
    line.setRotation(atan2(dir.y, dir.x) * 180.0f / 3.14159265f);
    line.setFillColor(color);

    window.draw(line);
}

void GameUI::updateHoverEffects(sf::RenderWindow& window){
    sf::Color defaultBtn(52, 152, 219);
    sf::Color hoverBtn(41, 128, 185);
    sf::Color startBtn(46, 204, 113);
    sf::Color startHoverBtn(39, 174, 96);

    btnNMinus.setFillColor(isMouseOver(btnNMinus, window) ? hoverBtn : defaultBtn);
    btnNPlus.setFillColor(isMouseOver(btnNPlus, window) ? hoverBtn : defaultBtn);

    btnKMinus.setFillColor(isMouseOver(btnKMinus, window) ? hoverBtn : defaultBtn);
    btnKPlus.setFillColor(isMouseOver(btnKPlus, window) ? hoverBtn : defaultBtn);
    
    btnStart.setFillColor(isMouseOver(btnStart, window) ? startHoverBtn : startBtn);
    btnNewGame.setFillColor(isMouseOver(btnNewGame, window) ? hoverBtn : defaultBtn);
}

void GameUI::handleMouseClick(int x, int y){
    if(state == UIState::START_SCREEN){
        if(btnNMinus.getGlobalBounds().contains(x, y) && (inputN > 3)){
            inputN--;
            if(inputK > inputN){
	        inputK = inputN;
	    }
        }
        if(btnNPlus.getGlobalBounds().contains(x, y) && (inputN < 15)){
	    inputN++;
	}
        
        if(btnKMinus.getGlobalBounds().contains(x, y) && (inputK > 3)){
	    inputK--;
	}
        if(btnKPlus.getGlobalBounds().contains(x, y) && (inputK < inputN)){
	    inputK++;
	}
        if(btnStart.getGlobalBounds().contains(x, y)){
	    if(game){
	        delete game;
	    }
            game = new TicTacToe(inputN, inputK);
            cellSize = windowSize / inputN;
            gameOver = false;
            state = UIState::PLAYING;
        }
    } 
    else if(state == UIState::PLAYING && !gameOver){
        int c = x / cellSize;
        int r = y / cellSize;

        if((r >= 0) && (r < game->getSize()) && (c >= 0) && (c < game->getSize()) && (game->getCell(r, c) == EMPTY)){
            game->makeMove(r, c, HUMAN);
            
            if(game->checkWin(HUMAN)){
                endMessage = "YOU ARE A WINNER!";
                state = UIState::END_SCREEN;
                gameOver = true;
                return;
            }
            if(game->isBoardFull()){
                endMessage = "A DRAW!";
                state = UIState::END_SCREEN;
                gameOver = true;
                return;
            }

            game->findBestMove();

            if(game->checkWin(AI)){
                endMessage = "                   YOU LOST!\nWOULD YOU LIKE TO TRY AGAIN?";
                state = UIState::END_SCREEN;
                gameOver = true;
            }
            if(game->isBoardFull() && !gameOver){
                endMessage = "A DRAW!";
                state = UIState::END_SCREEN;
                gameOver = true;
            }
        }
    } 
    else if(state == UIState::END_SCREEN){
        if(btnNewGame.getGlobalBounds().contains(x, y)){
            state = UIState::START_SCREEN;
        }
    }
}

void GameUI::render(sf::RenderWindow& window){
    if(state== UIState::START_SCREEN){
        window.clear(sf::Color(44, 62, 80));

        sf::Text title("KOLKO I KRZYZYK / TIC-TAC-TOE", font, 32);
        title.setStyle(sf::Text::Bold);
        title.setPosition(windowSize / 2.0f - title.getGlobalBounds().width / 2.0f, 60);
        window.draw(title);

        sf::Text txtN("Board size (N):", font, 22);
        txtN.setPosition(50, 220);
        window.draw(txtN);

        window.draw(btnNMinus);
        window.draw(btnNPlus);

        sf::Text valN(to_string(inputN), font, 22);
        valN.setPosition(415, 220);
        window.draw(valN);

        sf::Text signM1("-", font, 24); signM1.setPosition(363, 218); window.draw(signM1);
        sf::Text signP1("+", font, 24); signP1.setPosition(481, 218); window.draw(signP1);

        sf::Text txtK("To win (K):", font, 22);
        txtK.setPosition(50, 320);
        window.draw(txtK);

        window.draw(btnKMinus);
        window.draw(btnKPlus);

        sf::Text valK(to_string(inputK), font, 22);
        valK.setPosition(415, 320);
        window.draw(valK);

        sf::Text signM2("-", font, 24); signM2.setPosition(363, 318); window.draw(signM2);
        sf::Text signP2("+", font, 24); signP2.setPosition(481, 318); window.draw(signP2);

        window.draw(btnStart);
        sf::Text txtStart("START", font, 26);
        txtStart.setStyle(sf::Text::Bold);
        txtStart.setPosition(btnStart.getPosition().x + btnStart.getSize().x/2.0f - txtStart.getGlobalBounds().width/2.0f, btnStart.getPosition().y + 12);
        window.draw(txtStart);
    } 
    else if((state == UIState::PLAYING )|| ( state == UIState::END_SCREEN)){
        window.clear(sf::Color(236, 240, 241));
        int size = game->getSize();

        for(int i = 1; i< size; i++){
            sf::RectangleShape lineH(sf::Vector2f(windowSize, 6.0f));
            lineH.setPosition(0, i * cellSize - 3.0f);
            lineH.setFillColor(sf::Color(149, 165, 166));
            window.draw(lineH);

            sf::RectangleShape lineV(sf::Vector2f(6.0f, windowSize));
            lineV.setPosition(i * cellSize - 3.0f, 0);
            lineV.setFillColor(sf::Color(149, 165, 166));
            window.draw(lineV);
        }

        float padding = cellSize * 0.18f;
        for(int i = 0; i < size; i++){
            for(int j = 0; j < size; j++){
                char cell = game->getCell(i, j);
                if(cell==HUMAN){
                    drawThickLine(window, sf::Vector2f(j * cellSize + padding, i * cellSize + padding), 
                                  sf::Vector2f((j + 1) * cellSize - padding, (i + 1) * cellSize - padding), 6.0f, sf::Color(41, 128, 185));
                    drawThickLine(window, sf::Vector2f((j + 1) * cellSize - padding, i * cellSize + padding), 
                                  sf::Vector2f(j * cellSize + padding, (i + 1) * cellSize - padding), 6.0f, sf::Color(41, 128, 185));
                } 
                else if(cell == AI){
                    float radius = (cellSize / 2.0f) - padding;
                    sf::CircleShape circle(radius);

		    circle.setPosition(j * cellSize + padding, i * cellSize + padding);
                    circle.setFillColor(sf::Color::Transparent);
                    circle.setOutlineColor(sf::Color(192, 57, 43));
                    circle.setOutlineThickness(6.0f);
                    window.draw(circle);
                }
            }
        }

        if(state == UIState::END_SCREEN){
            sf::RectangleShape overlay(sf::Vector2f(windowSize, windowSize));
            overlay.setFillColor(sf::Color(44, 62, 80, 220));
            window.draw(overlay);

            sf::Text msg(endMessage, font, 30);
            msg.setStyle(sf::Text::Bold);
            msg.setPosition(windowSize / 2.0f - msg.getGlobalBounds().width / 2.0f, 220);
            window.draw(msg);

            window.draw(btnNewGame);
            sf::Text txtNew("NEW GAME", font, 24);
            txtNew.setStyle(sf::Text::Bold);
            txtNew.setPosition(btnNewGame.getPosition().x + btnNewGame.getSize().x/2.0f - txtNew.getGlobalBounds().width/2.0f, btnNewGame.getPosition().y + 14);
            window.draw(txtNew);
        }
    }
    window.display();
}

void GameUI::run(){
    sf::RenderWindow window(sf::VideoMode(windowSize, windowSize), "TicTacToe", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(30);

    while(window.isOpen()){
        sf::Event event;
        while(window.pollEvent(event)){
            if(event.type == sf::Event::Closed){
                window.close();
            }

            if( (event.type == sf::Event::MouseButtonPressed) && (event.mouseButton.button== sf::Mouse::Left)){
                handleMouseClick(event.mouseButton.x, event.mouseButton.y);
            }
        }
        updateHoverEffects(window);
        render(window);
    }
}
