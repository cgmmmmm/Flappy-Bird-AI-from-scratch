#pragma once

class Bird
{
private:
    sf::Texture texture;
    sf::Sprite sprite;

    bool dead;
    float vertical_y;
    float y;
    short x;
    unsigned long long score;

public:
    Bird();

    void draw(sf::RenderWindow& window);
    bool get_dead();
    void reset();
    void update(std::vector<Pipes>& pipes);
    unsigned long long get_score() const { return score; }
};