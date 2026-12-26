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

    std::vector<int> topology = {3, 4, 2};
    std::vector<std::vector<double>> a;
    std::vector<std::vector<double>> w;
    std::vector<std::vector<double>> b;
    double t;
    double t_c;

public:
    explicit Bird(const sf::Texture& texture);
    Bird(const sf::Texture& shared_texture,
         std::vector<std::vector<double>> weights,
         std::vector<std::vector<double>> biases);

    void draw(sf::RenderWindow& window);
    bool get_dead() const { return dead; }
    void reset();
    void update(std::vector<Pipes>& pipes);
    unsigned long long get_score() const { return score; }

    std::vector<double> forward_pass(const std::vector<double>& x); // remember: x is normalized input
    double get_fitness() const;
    const std::vector<std::vector<double>>& get_w() const { return w; }
    const std::vector<std::vector<double>>& get_b() const { return b; }
    void crossover(std::mt19937_64& random_engine, std::vector<Bird>& top_5_birds);
    void mutate(std::mt19937_64& random_engine, double chance, double strength);
};