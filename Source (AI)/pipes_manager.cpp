#include <SFML/Graphics.hpp>
#include <chrono>
#include <random>

#include "Headers/Constants.hpp"
#include "Headers/Pipes.hpp"
#include "Headers/PipesManager.hpp"

PipesManager::PipesManager() :
    y_distribution(PIPE_INDENT, GROUND_Y - GAP_SIZE - PIPE_INDENT),
    generator_timer(GENERATOR_TIMER_DURATION)
{

}

void PipesManager::draw(sf::RenderWindow& window)
{
    for (Pipes& pipe : pipes)
	{
		pipe.draw(window);
	}
}

void PipesManager::reset()
{
    generator_timer = GENERATOR_TIMER_DURATION;

    pipes.clear();
}

void PipesManager::update(std::mt19937_64& random_engine)
{
    if (!generator_timer)
    {
        generator_timer = GENERATOR_TIMER_DURATION;

        pipes.push_back(Pipes(2 * SCREEN_WIDTH, y_distribution(random_engine)));
    }

    generator_timer--;

    for (Pipes& pipe : pipes)
    {
        pipe.update();
    }

    for (std::vector<Pipes>::iterator it = pipes.begin(); it != pipes.end(); ++it)
    {
        if (it->is_gone())
        {
            pipes.erase(it);
            break;
        }
    }
}

std::vector<Pipes>& PipesManager::get_pipes()
{
    return pipes;
}