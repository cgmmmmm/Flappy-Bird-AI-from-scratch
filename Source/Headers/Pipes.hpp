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
    bool pass;

public:
    Pipes(short x, unsigned short y);

    void draw(sf::RenderWindow& window);
    void update();
    bool get_direction();
    bool is_gone();
    short get_x();
    unsigned short get_y();
    bool is_passed();
    void set_passed(bool passed);
};