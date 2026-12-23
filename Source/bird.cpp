#include <SFML/Graphics.hpp>
#include <cmath>
#include <chrono>

#include "Headers/Constants.hpp"
#include "Headers/Pipes.hpp"
#include "Headers/Bird.hpp"

Bird::Bird()
{
    texture.loadFromFile("Resources/Images/Bird72x16.png");
    sprite.setTexture(texture);
    
    reset();
}

void Bird::draw(sf::RenderWindow& window)
{
    /**
     * Frame 0: Flapping
     * Frame 1: Falling
     * Frame 2: Dead
     */
    int frame = 1;

    if (dead) 
    {
        frame = 2;
    } 
    else if (0 >= vertical_y) 
    {
        frame = 0;
    }

    sprite.setPosition(x, round(y));
	sprite.setTexture(texture);
	sprite.setTextureRect(sf::IntRect(BIRD_W * frame, 0, BIRD_W, BIRD_H));

	window.draw(sprite);
}

bool Bird::get_dead()
{
	return dead;
}

void Bird::reset()
{
	dead = 0;

	vertical_y = 0;
	y = 0.5f * (GROUND_Y - BIRD_H);

	x = BIRD_START_X;

	score = 0;
}

void Bird::update(std::vector<Pipes>& pipes)
{
    if (dead)
    {
        vertical_y = 0;
        return;
    }

    vertical_y += GRAVITY;

    if (dead == 0 && y >= 0 && vertical_y >= 0 && sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
    {
        vertical_y = FLAP_SPEED;
    }

    y += vertical_y;

    for (Pipes& pipe : pipes)
    {
        if (x < pipe.get_x() + PIPE_W && x + BIRD_W > pipe.get_x()) 
        {
            if ((y < pipe.get_y() && y + BIRD_H > pipe.get_y() - PIPE_LIP_H) || 
                (y + BIRD_H > GAP_SIZE + pipe.get_y() && y < GAP_SIZE + pipe.get_y() + PIPE_LIP_H)) 
            {
                dead = 1;
                vertical_y = 0;
                return;
            }
        }

        if (x < pipe.get_x() + PIPE_W - PIPE_OFFSET && x + BIRD_W > pipe.get_x() + PIPE_OFFSET) 
        {
            if (y < pipe.get_y() - PIPE_LIP_H || y + BIRD_H > GAP_SIZE + pipe.get_y() + PIPE_LIP_H) 
            {
                dead = 1;
                vertical_y = 0;
                return;
            }
        }

        if (!pipe.is_passed() && x > pipe.get_x() + 2 * BIRD_W)
        {
            pipe.set_passed(true);
            score++;
        }
    }

    if (y >= GROUND_Y - BIRD_H)
    {
        dead = 1;
        vertical_y = 0;
        y = GROUND_Y - BIRD_H;
    }
}