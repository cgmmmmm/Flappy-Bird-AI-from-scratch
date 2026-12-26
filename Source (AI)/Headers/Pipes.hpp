#pragma once

class Pipes
{
private:
    sf::Texture texture;
    sf::Sprite sprite;

    bool direction;
    short x;
    unsigned char y_movement_timer;
    unsigned short y;

public:
    Pipes(short x, unsigned short y);

    void draw(sf::RenderWindow& window);
    void update();
    bool is_gone();
    const short get_x() const { return x; }
    const unsigned short get_y() const { return y; }
};