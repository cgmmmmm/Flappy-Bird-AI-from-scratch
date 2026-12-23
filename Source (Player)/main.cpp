#include <SFML/Graphics.hpp>
#include <array>
#include <chrono>
#include <random>

#include "Headers/Constants.hpp"
#include "Headers/Pipes.hpp"
#include "Headers/Bird.hpp"
#include "Headers/PipesManager.hpp"

int main()
{

    std::chrono::microseconds lag(0);
	std::chrono::steady_clock::time_point previous_time;

    std::mt19937_64 random_engine(std::chrono::system_clock::now().time_since_epoch().count());

    sf::Event event; 

    sf::RenderWindow window(sf::VideoMode(2 * SCREEN_RESIZE * SCREEN_WIDTH, SCREEN_RESIZE * SCREEN_HEIGHT), "Flappy Bird", sf::Style::Close);
    window.setView(sf::View(sf::FloatRect(0, 0, 2 * SCREEN_WIDTH, SCREEN_HEIGHT)));
    
    sf::Image sheet_image;
    sheet_image.loadFromFile("Resources/Images/Bird72x16.png");
    sf::Image icon_image;
    icon_image.create(BIRD_W, BIRD_H);
    icon_image.copy(sheet_image, 0, 0, sf::IntRect(BIRD_W * 2, 0, BIRD_W, BIRD_H));

    window.setIcon(BIRD_W, BIRD_H, icon_image.getPixelsPtr());

    sf::Sprite background_sprite;
	sf::Texture background_texture;
	background_texture.loadFromFile("Resources/Images/Background.png");
    background_sprite.setTexture(background_texture);

    sf::Sprite ground_sprite;
    sf::Texture ground_texture;
    ground_texture.loadFromFile("Resources/Images/Ground.png");
    ground_sprite.setPosition(0, GROUND_Y);
    ground_sprite.setTexture(ground_texture);

    sf::Font font;
    font.loadFromFile("C:/Windows/Fonts/impact.ttf");
    sf::Text score_text;
    score_text.setFont(font);
    score_text.setCharacterSize(20);
    score_text.setFillColor(sf::Color::White);
    score_text.setOutlineColor(sf::Color::Black);
    score_text.setOutlineThickness(1.5f);

    PipesManager pipes_manager;
    Bird bird;

    previous_time = std::chrono::steady_clock::now();

    while (window.isOpen())
    {
        std::chrono::microseconds delta_time = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - previous_time);
        lag += delta_time;
        previous_time += delta_time;

        while (FRAME_DURATION <= lag)
		{
			lag -= FRAME_DURATION;
        
            while (window.pollEvent(event))
            {
                switch (event.type)
                {
                    case sf::Event::Closed:
                    {
                        window.close();
                        break;
                    }
                    case sf::Event::KeyPressed:
                    {
                        if (event.key.code == sf::Keyboard::R && bird.get_dead())
                        {
                            bird.reset();
                            pipes_manager.reset();
                        }
                        break;
                    }
                }
            }

            bird.update(pipes_manager.get_pipes());
            
            if (!bird.get_dead())
            {
                pipes_manager.update(random_engine);
            }
        }
        
        window.clear();

        window.draw(background_sprite);
        
        pipes_manager.draw(window);

        bird.draw(window);

        window.draw(ground_sprite);
        
        score_text.setString(std::to_string(bird.get_score()));
        sf::FloatRect score_bounds = score_text.getLocalBounds();
        score_text.setOrigin(score_bounds.left + score_bounds.width / 2.0f, score_bounds.top);
        score_text.setPosition(SCREEN_WIDTH, 20.0f);
        window.draw(score_text);

        window.display();
    }

    return 0;
}