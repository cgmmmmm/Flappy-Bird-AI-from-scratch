#include <SFML/Graphics.hpp>
#include <array>
#include <chrono>
#include <random>
#include <vector>
#include <sstream>
#include <string>
#include <iomanip>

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

    sf::RenderWindow window(sf::VideoMode(static_cast<unsigned int>(SCREEN_RESIZE * TOTAL_WIDTH), SCREEN_RESIZE * SCREEN_HEIGHT), "Flappy Bird - AI", sf::Style::Close);
    window.setView(sf::View(sf::FloatRect(0, 0, TOTAL_WIDTH, SCREEN_HEIGHT)));
    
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

    const float text_scale = 1.0f / static_cast<float>(SCREEN_RESIZE);
    
    sf::RectangleShape side_panel(sf::Vector2f(PANEL_WIDTH, SCREEN_HEIGHT));
    side_panel.setPosition(GAME_WIDTH, 0.0f);
    side_panel.setFillColor(sf::Color::Black);

    sf::RectangleShape divider(sf::Vector2f(PANEL_WIDTH - 2.0f * PANEL_PADDING, 1.0f));
    divider.setPosition(GAME_WIDTH + PANEL_PADDING, 80.0f);
    divider.setFillColor(sf::Color::White);

    sf::RectangleShape bottom_divider(sf::Vector2f(PANEL_WIDTH - 2.0f * PANEL_PADDING, 1.0f));
    bottom_divider.setPosition(GAME_WIDTH + PANEL_PADDING, 286.0f);
    bottom_divider.setFillColor(sf::Color::White);

    sf::Text gen_text;
    gen_text.setFont(font);
    gen_text.setCharacterSize(32);
    gen_text.setScale(text_scale, text_scale);
    gen_text.setFillColor(sf::Color::White);
    gen_text.setPosition(GAME_WIDTH + PANEL_PADDING, 10.0f);

    sf::Text speed_text;
    speed_text.setFont(font);
    speed_text.setCharacterSize(32);
    speed_text.setScale(text_scale, text_scale);
    speed_text.setFillColor(sf::Color::White);

    sf::Text high_score_text;
    high_score_text.setFont(font);
    high_score_text.setCharacterSize(32);
    high_score_text.setScale(text_scale, text_scale);
    high_score_text.setFillColor(sf::Color::White);
    high_score_text.setPosition(GAME_WIDTH + PANEL_PADDING, 32.0f);

    sf::Text alive_text;
    alive_text.setFont(font);
    alive_text.setCharacterSize(32);
    alive_text.setScale(text_scale, text_scale);
    alive_text.setFillColor(sf::Color::White);
    alive_text.setPosition(GAME_WIDTH + PANEL_PADDING, 54.0f);

    sf::Text history_header;
    history_header.setFont(font);
    history_header.setCharacterSize(24);
    history_header.setScale(text_scale, text_scale);
    history_header.setFillColor(sf::Color::White);
    history_header.setString("Generation Scores");
    history_header.setPosition(GAME_WIDTH + PANEL_PADDING, 86.0f);

    sf::Text history_text;
    history_text.setFont(font);
    history_text.setCharacterSize(24);
    history_text.setScale(text_scale, text_scale);
    history_text.setFillColor(sf::Color::White);

    sf::Text sim_time_text;
    sim_time_text.setFont(font);
    sim_time_text.setCharacterSize(32);
    sim_time_text.setScale(text_scale, text_scale);
    sim_time_text.setFillColor(sf::Color::White);
    sim_time_text.setPosition(GAME_WIDTH + PANEL_PADDING, 294.0f);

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
    unsigned long long highest_score = 0;
    std::vector<unsigned long long> generation_scores = {0};
    int scroll_offset = 0;
    size_t alive_count = POPULATION_SIZE;
    std::chrono::microseconds sim_time(0);

    constexpr std::array<int, 6> SPEED_MULTIPLIERS = {1, 2, 3, 5, 10, 50};
    size_t speed_index = 0;

    while (window.isOpen())
    {       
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
                    if (event.key.code == sf::Keyboard::Up && speed_index + 1 < SPEED_MULTIPLIERS.size())
                    {
                        speed_index++;
                    }
                    else if (event.key.code == sf::Keyboard::Down && speed_index > 0)
                    {
                        speed_index--;
                    }
                    break;
                }
                case sf::Event::MouseWheelScrolled:
                {
                    if (event.mouseWheelScroll.delta < 0)
                    {
                        scroll_offset++;
                    }
                    else if (event.mouseWheelScroll.delta > 0)
                    {
                        scroll_offset--;
                    }
                    int max_scroll = std::max(0, static_cast<int>(generation_scores.size()) - MAX_VISIBLE_ROWS);
                    scroll_offset = std::clamp(scroll_offset, 0, max_scroll);
                    break;
                }
            }
        }

        std::chrono::microseconds delta_time = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - previous_time);
        lag += delta_time;
        previous_time += delta_time;

        if (lag > FRAME_DURATION * 4)
        {
            lag = FRAME_DURATION * 4;
        }

        while (FRAME_DURATION <= lag)
        {
            lag -= FRAME_DURATION;

            const int steps = SPEED_MULTIPLIERS[speed_index];
            for (int step = 0; step < steps; ++step)
            {
                sim_time += FRAME_DURATION;

                bool all_dead = true;
                alive_count = 0;
                unsigned long long current_gen_score = 0;
                for (size_t i = 0; i < POPULATION_SIZE; ++i)
                {
                    birds[i].update(pipes_manager.get_pipes());
                    if (birds[i].get_score() > current_gen_score)
                    {
                        current_gen_score = birds[i].get_score();
                    }
                    if (!birds[i].get_dead())
                    {
                        all_dead = false;
                        alive_count++;
                    }
                }

                generation_scores[generation] = current_gen_score;
                if (current_gen_score > highest_score)
                {
                    highest_score = current_gen_score;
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

                    for (size_t i = 5; i < birds.size(); ++i)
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
                    generation_scores.push_back(0);
                    alive_count = POPULATION_SIZE;
                }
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

        window.draw(side_panel);
        window.draw(divider);
        window.draw(bottom_divider);

        gen_text.setString("Generation: " + std::to_string(generation));
        high_score_text.setString("High Score: " + std::to_string(highest_score));
        alive_text.setString("Alive: " + std::to_string(alive_count) + " / " + std::to_string(POPULATION_SIZE));
        window.draw(gen_text);
        window.draw(high_score_text);
        window.draw(alive_text);
        window.draw(history_header);

        speed_text.setString(std::to_string(SPEED_MULTIPLIERS[speed_index]) + "x");
        speed_text.setPosition(TOTAL_WIDTH - PANEL_PADDING - speed_text.getGlobalBounds().width, 10.0f);
        window.draw(speed_text);

        int max_scroll = std::max(0, static_cast<int>(generation_scores.size()) - MAX_VISIBLE_ROWS);
        scroll_offset = std::clamp(scroll_offset, 0, max_scroll);

        int start_gen = static_cast<int>(generation_scores.size()) - 1 - scroll_offset;
        for (int row = 0; row < MAX_VISIBLE_ROWS && start_gen - row >= 0; ++row)
        {
            int g = start_gen - row;
            history_text.setString("Gen " + std::to_string(g) + ": " + std::to_string(generation_scores[g]));
            history_text.setPosition(GAME_WIDTH + PANEL_PADDING, LIST_START_Y + row * LINE_HEIGHT);
            window.draw(history_text);
        }

        double sim_seconds = std::chrono::duration<double>(sim_time).count();
        std::ostringstream time_stream;
        time_stream << "Sim Time: " << std::fixed << std::setprecision(1) << sim_seconds << "s";
        sim_time_text.setString(time_stream.str());
        window.draw(sim_time_text);

        window.display();
    }

    return 0;
}