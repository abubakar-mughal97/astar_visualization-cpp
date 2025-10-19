#include "heuristic.hpp"
#include <cmath>

float heuristic(std::pair<int, int> p1, std::pair<int, int> p2)
{
    float x1 = p1.first;
    float y1 = p1.second;
    float x2 = p2.first;
    float y2 = p2.second;
    return std::abs(x1 - x2) + std::abs(y1 - y2);
}
