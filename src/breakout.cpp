#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <time.h>
#include <stdlib.h>

int main()
{
    srand ( time(NULL) ); // initializing random

    const unsigned int width = 800;
    const unsigned int height = 600;
    const int posOrNeg[2] = {1,-1};
    bool gameOver = false;

    // definitions for the paddle
    sf::RectangleShape paddle({115, 25});
    paddle.setPosition({static_cast<float>(width)/2-50, static_cast<float>(height)-125});

    // definitions for the ball
    sf::RectangleShape ball({8,8});
    ball.setPosition({static_cast<float>(width)/2-4, static_cast<float>(height)/2-4});
    int rChoiceX = posOrNeg[rand() % 2];
    int rChoiceY = posOrNeg[rand() % 2];
    const float ballSpeed = 5;
    float ball_dx = ballSpeed * rChoiceX;
    float ball_dy = ballSpeed * rChoiceY;

    // definitions for the window
    auto window = sf::RenderWindow(sf::VideoMode({width, height}), "Breakout"); // window data
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }


        window.clear();
        if (!gameOver) {

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
                paddle.move({-6, 0});
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
                paddle.move({6, 0});
            }

            if (ball.getPosition().x <= 0 || ball.getPosition().x >= static_cast<float>(width)){
                ball_dx *= -1;
            } else if (ball.getPosition().y <= 0) {
                ball_dy *= -1;
            } else if (ball.getPosition().y >= static_cast<float>(height)) {
                gameOver = true;
            } else if (ball.getGlobalBounds().findIntersection(paddle.getGlobalBounds())) {
                ball_dy *= -1;
            }

            ball.move({ball_dx,ball_dy});
            window.draw(paddle);
            window.draw(ball);
        }

        window.display();
    }
}
