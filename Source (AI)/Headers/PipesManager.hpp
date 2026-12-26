#pragma once

class PipesManager
{
private:
    unsigned short generator_timer;
    std::uniform_int_distribution<unsigned short> y_distribution;
    
    std::vector<Pipes> pipes;

public:
    PipesManager();

    void draw(sf::RenderWindow& window);
	void reset();
	void update(std::mt19937_64& random_engine);

	std::vector<Pipes>& get_pipes();
};