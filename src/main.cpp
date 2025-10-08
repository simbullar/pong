#include <SFML/Graphics.hpp>
#include <iostream>

unsigned int width = 800;
unsigned int height = 600;

int main()
{
    // definitions for text
    sf::Font font("assets/JetBrainsMono-Regular.ttf");
    sf::Text text(font);
    text.setString("Choose what you want to play!");
    text.setCharacterSize(40);
    text.setPosition({75, 175});

    // definitions for buttons
    sf::Vector2f buttonPongPosition({static_cast<float>(width)/2-50-200, 300});
    sf::Vector2f buttonBreakoutPosition({static_cast<float>(width)/2+50, 300});
    sf::Vector2f buttonsSize({200, 50});
    sf::RectangleShape buttonPong(buttonsSize);
    sf::RectangleShape buttonBreakout(buttonsSize);
    buttonPong.setPosition(buttonPongPosition);
    buttonBreakout.setPosition(buttonBreakoutPosition);
    auto buttonPongBounds = buttonPong.getGlobalBounds();
    auto buttonBreakoutBounds = buttonBreakout.getGlobalBounds();

    auto window = sf::RenderWindow(sf::VideoMode({width, height}), "Ping Pong!"); // window data
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()){
            if (event->is<sf::Event::Closed>()){window.close();}  // just the default close when event::closed
                else if (const auto* mouseButtonReleased = event->getIf<sf::Event::MouseButtonReleased>())
                    if (mouseButtonReleased->button == sf::Mouse::Button::Left) { // listener for button clicks
                        auto mouse_pos = sf::Mouse::getPosition(window); // mouse position relative to the window
                        auto translated_pos = window.mapPixelToCoords(mouse_pos); // mouse position translated into world coordinates

                        // checking if either button bounds clicked
                        if (buttonPongBounds.contains(translated_pos)) {

                            std::cout << "pong" << std::endl;
                        } else if (buttonBreakoutBounds.contains(translated_pos)) {

                            std::cout << "breakout" << std::endl;
                    }
                }
        }

        window.clear();

        window.draw(text);
        window.draw(buttonPong);
        window.draw(buttonBreakout);

        window.display();
    }
}
