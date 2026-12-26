#pragma once

// ------------ GAME CONSTANTS ------------

constexpr std::chrono::microseconds FRAME_DURATION(16667);

constexpr unsigned short SCREEN_HEIGHT = 320;
constexpr unsigned short SCREEN_WIDTH = 180;
constexpr unsigned short GROUND_Y = 288;
constexpr unsigned short GENERATOR_TIMER_DURATION = 128;
constexpr unsigned short PIPE_LIP_H = 12;
constexpr unsigned short PIPE_OFFSET = 4;

constexpr unsigned char SCREEN_RESIZE = 2;
constexpr unsigned char BIRD_W = 24;
constexpr unsigned char BIRD_H = 16;
constexpr unsigned char BIRD_START_X = 37;
constexpr unsigned char PIPE_SPEED = 1;
constexpr unsigned char PIPE_INDENT = 32;
constexpr unsigned char PIPE_W = 40;
constexpr unsigned char GAP_SIZE = 75;
constexpr unsigned char BIRD_SPEED = 1;

constexpr float FLAP_SPEED = -4;
constexpr float GRAVITY = 0.25f;


// ------------ AI CONSTANTS ------------

constexpr unsigned short POPULATION_SIZE = 100;


// ------------ PANEL CONSTANTS  ------------

constexpr unsigned short PANEL_WIDTH = 180;
constexpr float PANEL_PADDING = 10.0f;
constexpr float LIST_START_Y = 106.0f;
constexpr float LINE_HEIGHT = 16.0f;
constexpr int MAX_VISIBLE_ROWS = 10;
constexpr float GAME_WIDTH = 2.0f * SCREEN_WIDTH;
constexpr float TOTAL_WIDTH = GAME_WIDTH + PANEL_WIDTH;