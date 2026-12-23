#include <SFML/Graphics.hpp>
#include <chrono>

#include "Headers/Constants.hpp"
#include "Headers/Pipes.hpp"

Pipes::Pipes(short x_i, unsigned short y_i) :
    direction(rand() % 2),
    x(x_i),
    y_movement_timer(PIPE_SPEED),
    y(y_i),
    pass(false)
{
    if (texture.getSize().x == 0)
    {
        texture.loadFromFile("Resources/Images/Pipes.png");
    }
}

void Pipes::draw(sf::RenderWindow& window)
{
    sprite.setTexture(texture);

    sprite.setPosition(x, static_cast<float>(y - SCREEN_HEIGHT));
    sprite.setTextureRect(sf::IntRect(40, 0, 40, SCREEN_HEIGHT));
    window.draw(sprite);

    sprite.setPosition(x, static_cast<float>(GAP_SIZE + y));
    sprite.setTextureRect(sf::IntRect(0, 0, 40, SCREEN_HEIGHT));
    window.draw(sprite);
}

void Pipes::update()
{
    x -= BIRD_SPEED;

    if (PIPE_INDENT == y)
    {
        direction = 1;
    }
    else if (y == GROUND_Y - GAP_SIZE - PIPE_INDENT)
	{
		direction = 0;
	}
}

bool Pipes::get_direction()
{
    return direction;
}

bool Pipes::is_gone()
{
    return x <= -2 * BIRD_W;
}

short Pipes::get_x()
{
    return x;
}

unsigned short Pipes::get_y()
{
    return y;
}

bool Pipes::is_passed()
{
    return pass;
}

void Pipes::set_passed(bool passed)
{
    pass = passed;
}