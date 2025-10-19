#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <tuple>
#include "colors.hpp"

const int WIDTH = 800;

class Spot
{
public:
    Spot(int row, int col, int width, int total_rows);

    // int get_pos() const;
    std::pair<int, int> get_pos() const;
    auto is_closed() const;
    auto is_open() const;
    auto is_barrier() const;
    auto is_start() const;
    auto is_end() const;
    void reset();
    void make_start();
    void make_closed();
    void make_open();
    void make_barrier();
    void make_end();
    void make_path();

    void draw(sf::RenderWindow &window); // Placeholder for drawing method
    void update_neighbors(std::vector<std::vector<Spot>> &grid);

    std::vector<Spot *> neighbors_;

private:
    int row_;
    int col_;
    int x_;
    int y_;
    int width_;
    int total_rows_;
    std::tuple<int, int, int> color_;
};