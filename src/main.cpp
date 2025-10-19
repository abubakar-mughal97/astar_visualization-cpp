#include <SFML/Graphics.hpp>
#include "grid.hpp"

int main()
{
    sf::RenderWindow window(sf::VideoMode(WIDTH, WIDTH), "A* Pathfinding");
    logic(window, WIDTH);
    return 0;
}
