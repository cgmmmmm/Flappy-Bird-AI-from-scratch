#include <SFML/Graphics.hpp>
#include <array>
#include <chrono>
#include <random>
#include <vector>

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

    sf::Texture bird_texture;
    bird_texture.loadFromFile("Resources/Images/Bird72x16.png");
    
    PipesManager pipes_manager;
    
    std::vector<Bird> birds;
    birds.reserve(POPULATION_SIZE);
    for (size_t i=0; i<POPULATION_SIZE; ++i)
    {
        birds.emplace_back(bird_texture);
    }

    previous_time = std::chrono::steady_clock::now();

    unsigned int generation = 0;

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
                }
            }

            bool all_dead = true;
            for (size_t i=0; i<POPULATION_SIZE; ++i)
            {
                birds[i].update(pipes_manager.get_pipes());
                if (!birds[i].get_dead())
                {
                    all_dead = false;
                }
            }

            if (!all_dead)
            {
                pipes_manager.update(random_engine);
            }
            else
            {
                std::sort(birds.begin(), birds.end(), [](const Bird& a, const Bird& b)
                {
                    return a.get_fitness() > b.get_fitness();
                });
                std::vector<Bird> top_5_birds(birds.begin(), birds.begin() + std::min<size_t>(5, birds.size()));

                for (size_t i=5; i<birds.size(); ++i)
                {
                    birds[i].crossover(random_engine, top_5_birds);
                    birds[i].mutate(random_engine, 0.15, 0.25); // chance and strength are hyper-parameters, i dont rlly know the "best" value for them, so mess around and find out
                }

                for (Bird& bird : birds)
                {
                    bird.reset();
                }

                pipes_manager.reset();

                generation++;
            }
        }
        
        window.clear();

        window.draw(background_sprite);
        
        pipes_manager.draw(window);

        for (size_t i=0; i<POPULATION_SIZE; ++i)
        {
            birds[i].draw(window);
        }

        window.draw(ground_sprite);

        window.display();
    }

    return 0;
}