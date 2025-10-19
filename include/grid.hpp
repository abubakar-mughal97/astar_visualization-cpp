#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "colors.hpp"
#include "spot.hpp"
#include <functional> // for std::function
#include <map>

std::vector<std::vector<Spot>> make_grid(int rows, int width);

void draw_grid(sf::RenderWindow &window, int rows, int width);

void draw(sf::RenderWindow &window, std::vector<std::vector<Spot>> &grid, int rows, int width);

std::pair<int, int> get_clicked_pos(sf::Vector2i pos, int rows, int width);

void logic(sf::RenderWindow &window, int width);

void reconstruct_path(std::map<Spot *, Spot *> &came_from, Spot *current, std::function<void()> draw);

bool a_star_algorithm(std::function<void()> draw,
               std::vector<std::vector<Spot>> &grid,
               Spot *start,
               Spot *end);