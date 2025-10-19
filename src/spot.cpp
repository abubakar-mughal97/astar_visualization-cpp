#include "spot.hpp"
#include <iostream>
#include "colors.hpp"
using namespace colors;

Spot::Spot(int row, int col, int width, int total_rows) : row_(row),
                                                          col_(col),
                                                          width_(width),
                                                          total_rows_(total_rows)
{
    x_ = col * width;
    y_ = row * width;
    color_ = white;
    neighbors_ = {};
}

std::pair<int, int> Spot::get_pos() const
{
    return {row_, col_};
}

auto Spot::is_closed() const
{
    return color_ == red;
}

auto Spot::is_open() const
{
    return color_ == green;
}
auto Spot::is_barrier() const
{
    return color_ == black;
}
auto Spot::is_start() const
{
    return color_ == orange;
}
auto Spot::is_end() const
{
    return color_ == purple;
}
void Spot::reset()
{
    color_ = white;
}
void Spot::make_start()
{
    color_ = orange;
}
void Spot::make_closed()
{
    color_ = red;
}
void Spot::make_open()
{
    color_ = green;
}
void Spot::make_barrier()
{
    color_ = black;
}
void Spot::make_end()
{
    color_ = turquoise;
}
void Spot::make_path()
{
    color_ = purple;
}

void Spot::draw(sf::RenderWindow &window)
{
    // Convert tuple color to sf::Color
    auto [r, g, b] = color_;

    sf::RectangleShape rect(sf::Vector2f(width_, width_));
    rect.setPosition(x_, y_);
    rect.setFillColor(sf::Color(r, g, b));

    window.draw(rect);
}

void Spot::update_neighbors(std::vector<std::vector<Spot>> &grid)
{
    neighbors_.clear();
    if (row_ < total_rows_ - 1 && !grid[row_ + 1][col_].is_barrier())
    {
        neighbors_.push_back(&grid[row_ + 1][col_]); // Down
    }
    if (row_ > 0 && !grid[row_ - 1][col_].is_barrier())
    {
        neighbors_.push_back(&grid[row_ - 1][col_]); // Up
    }
    if (col_ < total_rows_ - 1 && !grid[row_][col_ + 1].is_barrier())
    {
        neighbors_.push_back(&grid[row_][col_ + 1]); // Right
    }
    if (col_ > 0 && !grid[row_][col_ - 1].is_barrier())
    {
        neighbors_.push_back(&grid[row_][col_ - 1]); // Left
    }
}
