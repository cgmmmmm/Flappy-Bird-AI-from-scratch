#include <SFML/Graphics.hpp>
#include <cmath>
#include <chrono>
#include <vector>
#include <random>
#include <array>
#include <algorithm>

#include "Headers/Constants.hpp"
#include "Headers/Pipes.hpp"
#include "Headers/Bird.hpp"

// constructor for gen 0
Bird::Bird(const sf::Texture& shared_texture)
{
    sprite.setTexture(shared_texture);
    
    a.resize(topology.size());
    for (size_t i=0; i<topology.size(); ++i)
    {
        a[i].resize(topology[i], 0.0);
    }

    w.push_back(std::vector<double>());
    b.push_back(std::vector<double>());

    std::random_device rd;
    std::mt19937 gen(rd());

    for (size_t l=0; l<topology.size()-1; ++l)
    {
        int in_deg = topology[l];
        int out_deg = topology[l+1];

        double std_dev = std::sqrt(2.0 / in_deg);
        std::normal_distribution<double> dist(0.0, std_dev);

        std::vector<double> weights_l(in_deg * out_deg);
        for (double& weight : weights_l)
        {
            weight = dist(gen);
        }
        w.push_back(std::move(weights_l));

        b.emplace_back(out_deg, 0.0);
    }

    reset();
}

// constructor for gen > 0
Bird::Bird(const sf::Texture& shared_texture,
           std::vector<std::vector<double>> weights,
           std::vector<std::vector<double>> biases) 
        : Bird(shared_texture)
{
    w = std::move(weights);
    b = std::move(biases);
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
        sprite.setColor(sf::Color(255, 255, 255, 0));
    } 
    else if (0 >= vertical_y) 
    {
        sprite.setColor(sf::Color(255, 255, 255, 255));
        frame = 0;
    }

    sprite.setPosition(x, round(y));
	sprite.setTextureRect(sf::IntRect(BIRD_W * frame, 0, BIRD_W, BIRD_H));

	window.draw(sprite);
}

void Bird::reset()
{
	dead = 0;

	vertical_y = 0;
	y = 0.5f * (GROUND_Y - BIRD_H);

	x = BIRD_START_X;

	score = 0;

    t = 0.0;
    t_c = 0.0;
}

void Bird::update(std::vector<Pipes>& pipes)
{
    if (dead)
    {
        vertical_y = 0;
        return;
    }
    
    t += std::chrono::duration<double, std::micro>(FRAME_DURATION).count();

    vertical_y += GRAVITY;

    const Pipes* next_pipe = nullptr;
    for (const Pipes& pipe : pipes) {
        if (pipe.get_x() + PIPE_W >= x) {
            next_pipe = &pipe;
            break;
        }
    }

    double norm_dy = 0.0;
    double norm_vy = std::clamp(vertical_y / 12.0f, -1.0f, 1.0f);
    double norm_dx = 1.0;
    if (next_pipe != nullptr)
    {
        float gap_center_y = next_pipe->get_y() + (GAP_SIZE / 2.0f);
        float bird_center_y = y + (BIRD_H / 2.0f);
        
        norm_dy = (gap_center_y - bird_center_y) / static_cast<double>(SCREEN_HEIGHT);
        
        float dist_x = next_pipe->get_x() - (x + BIRD_W);
        norm_dx = std::clamp(dist_x / static_cast<double>(SCREEN_WIDTH), 0.0, 1.0);
    }
    else
    {
        norm_dy = ((GROUND_Y / 2.0f) - (y + BIRD_H / 2.0f)) / static_cast<double>(SCREEN_HEIGHT);
        norm_dx = 1.0;
    }

    bool flap = forward_pass({norm_dy, norm_vy, norm_dx})[0] >= 0.5;

    if (dead == 0 && y >= 0 && vertical_y >= 0 && flap)
    {
        vertical_y = FLAP_SPEED;
    }

    y += vertical_y;

    if (y + BIRD_H / 2 < SCREEN_HEIGHT / 20) 
    {
        t_c += std::chrono::duration<double, std::micro>(FRAME_DURATION).count();
    }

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

        if (pipe.get_x() + PIPE_W < x && pipe.get_x() + PIPE_W + BIRD_SPEED >= x)
        {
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

std::vector<double> Bird::forward_pass(const std::vector<double>& x)
{
    a[0] = x;

    for (size_t l=1; l<topology.size(); ++l)
    {
        int in_deg = topology[l-1];
        int out_deg = topology[l];

        for (int i=0; i<out_deg; ++i)
        {
            double z = b[l][i];
            for (int j=0; j<in_deg; ++j)
            {
                z += a[l-1][j] * w[l][i * in_deg + j];
            }

            if (l < topology.size()-1)
            {
                a[l][i] = std::fmax(0.0, z);
            }
            else
            {
                a[l][i] = z;
            }
        }
    }

    auto& out = a.back();
    double max_z_2 = std::fmax(out[0], out[1]);
    double e0 = std::exp(out[0] - max_z_2);
    double e1 = std::exp(out[1] - max_z_2);
    double denom = e0 + e1;

    out[0] = e0 / denom;
    out[1] = e1 / denom;

    return out;
}

double Bird::get_fitness() const
{
    return 5 * score + (t - t_c - t_c) / 1e6;
}

void Bird::crossover(std::mt19937_64& random_engine, std::vector<Bird>& top_5_birds)
{
    std::uniform_int_distribution<size_t> dist(0, top_5_birds.size()-1);

    for (size_t l=1; l<topology.size(); ++l)
    {
        size_t in_deg = topology[l - 1];
        size_t out_deg = topology[l];

        for (size_t i=0; i<out_deg; ++i)
        {
            const Bird& parent = top_5_birds[dist(random_engine)];
            b[l][i] = parent.get_b()[l][i];

            for (size_t j=0; j<in_deg; ++j)
            {
                size_t idx = i * in_deg + j;
                w[l][idx] = parent.get_w()[l][idx];
            }
        }
    }
}

void Bird::mutate(std::mt19937_64& random_engine, double chance, double strength)
{
    std::uniform_real_distribution<double> prob(0.0, 1.0);
    std::normal_distribution<double> gauss(0.0, strength);

    for (size_t l=1; l<w.size(); ++l)
    {
        for (double& weight : w[l])
        {
            if (prob(random_engine) < chance)
            {
                weight += gauss(random_engine);
            }
        }
        for (double& bias : b[l])
        {
            if (prob(random_engine) < chance)
            {
                bias += gauss(random_engine);
            }
        }
    }
}