#include <SFML/Graphics.hpp>
#include <time.h>
#include <stdlib.h>
#include <iostream>

int main()
{
    srand ( time(NULL) ); // initialize random

    unsigned int width = 800;
    unsigned int height = 600;
    bool gameOver = false;
    int pointsPlayer = 0;
    int pointsAi = 0;
    bool moveAi = true;

    float paddleSpeed = 5;
    float paddleAiSpeed = 4;


    // definitions for the lines
    sf::Vector2f lineSize = {static_cast<float>(width), 1};
    sf::RectangleShape lineTop(lineSize);
    sf::RectangleShape lineBottom(lineSize);
    lineBottom.setPosition({0, static_cast<float>(height-1)});

    // paddle definitions
    const sf::Vector2f paddleSizes = {25, 75};
    sf::RectangleShape paddlePlayer(paddleSizes);
    sf::RectangleShape paddleAi(paddleSizes);
    paddlePlayer.setPosition({50,static_cast<float>(height)/2-75/2});
    paddleAi.setPosition({static_cast<float>(width)-50-25,static_cast<float>(height)/2-75/2});

    // ball definitions
    const sf::Vector2f ballSize = {8,8};
    sf::RectangleShape ball(ballSize);
    ball.setPosition({(static_cast<float>(width)-ballSize.x)/2, (static_cast<float>(height)-ballSize.y)/2});
    const int posOrNeg[2] = {1,-1};
    int randChoiceX = posOrNeg[rand() % 2];
    int randChoiceY = posOrNeg[rand() % 2];
    const float ballSpeed = 4;
    float ball_dx = ballSpeed * randChoiceX;
    float ball_dy = ballSpeed * randChoiceY;

    // button for new game definitions
    sf::RectangleShape newGameButton({100,100});
    newGameButton.setPosition({static_cast<float>(width)/2-50, static_cast<float>(height)/2 + 50});
    const auto newGameButtonBounds = newGameButton.getGlobalBounds();

    // text at the game over screen definitions
    sf::Font font("assets/JetBrainsMono-Regular.ttf");
    sf::Text gameOverText(font);
    gameOverText.setCharacterSize(30);
    gameOverText.setPosition({static_cast<float>(width)/2-100, static_cast<float>(height)/2-50});

    // window definitions
    auto window = sf::RenderWindow(sf::VideoMode({width, height}), "Pong");
    window.setFramerateLimit(60);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            } else if (gameOver) {
                if (const auto* mouseButtonReleased = event->getIf<sf::Event::MouseButtonReleased>()) {
                if (mouseButtonReleased->button == sf::Mouse::Button::Left) {
                    auto mouse_pos = sf::Mouse::getPosition(window); // mouse position relative to the window
                    auto translated_pos = window.mapPixelToCoords(mouse_pos); // mouse position translated into world coordinates

                    if (newGameButtonBounds.contains(translated_pos)) {
                        pointsAi = 0;
                        pointsPlayer = 0;

                        int randChoiceX = posOrNeg[rand() % 2];
                        int randChoiceY = posOrNeg[rand() % 2];

                        ball.setPosition({(static_cast<float>(width)-ballSize.x)/2, (static_cast<float>(height)-ballSize.y)/2});

                        paddlePlayer.setPosition({50,static_cast<float>(height)/2-75/2});
                        paddleAi.setPosition({static_cast<float>(width)-50-25,static_cast<float>(height)/2-75/2});

                        gameOver = false;
                        }
                    }
                }
            }
        }

        window.clear();

        if (!gameOver) {

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
                if (paddlePlayer.getPosition().y>=1){
                    paddlePlayer.move({0, paddleSpeed * -1});
                };
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
                if (paddlePlayer.getPosition().y<=static_cast<float>(height)-76){
                    paddlePlayer.move({0, paddleSpeed});
                }
            }

            if (ball.getPosition().y <= 0 || ball.getPosition().y >=static_cast<float>(height)) { // collision check with the borders
                pointsAi++; ball_dy *= -1;
            } else if (paddlePlayer.getGlobalBounds().findIntersection(ball.getGlobalBounds())) {
                // collision check with the player paddle
                pointsPlayer++; ball_dx *= -1; moveAi = true;
            } else if (paddleAi.getGlobalBounds().findIntersection(ball.getGlobalBounds())) {
                // collision check with the ai paddle
                pointsAi++; ball_dx *= -1; moveAi = false;
            } else if (ball.getPosition().x <= 0) {
                // collision check with the left side
                gameOverText.setString("You lost");
                gameOver = true;
            } else if (ball.getPosition().x >= static_cast<float>(width)) {
                // collision check with the right side
                gameOverText.setString("You won!");
                gameOver = true;
            };

            // code for the ai racket
            if (moveAi) {
                if (ball.getPosition().y > paddleAi.getPosition().y+37 ) {
                    if (paddleAi.getPosition().y<=static_cast<float>(height)-76){
                        paddleAi.move({0, paddleAiSpeed});
                    }
                } else if (ball.getPosition().y < paddleAi.getPosition().y+37) {
                    if (paddleAi.getPosition().y>=1){
                        paddleAi.move({0, paddleAiSpeed * -1});
                    }
                }
            };

            ball.move({ball_dx,ball_dy});

            window.clear();

            window.draw(lineTop);
            window.draw(lineBottom);

            window.draw(paddlePlayer);
            window.draw(paddleAi);



            window.draw(ball);
        } else {
            window.draw(newGameButton);
            window.draw(gameOverText);
        };
        window.display();
    };
};
