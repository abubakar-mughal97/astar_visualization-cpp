#include "grid.hpp"
#include "heuristic.hpp"
#include <optional>
#include <queue>
#include <map>
#include <limits> // for std::numeric_limits
#include <set>

using namespace colors;

std::vector<std::vector<Spot>> make_grid(int rows, int width)
{
    std::vector<std::vector<Spot>> grid;
    int gap = width / rows;
    for (int i = 0; i < rows; i++)
    {
        grid.push_back(std::vector<Spot>());
        for (int j = 0; j < rows; j++)
        {
            Spot spot = Spot(i, j, gap, rows);
            grid[i].push_back(spot);
        }
    }
    return grid;
}

void draw_grid(sf::RenderWindow &window, int rows, int width)
{
    int gap = width / rows;
    for (int i = 0; i < rows; i++)
    {
        sf::Vertex line[] =
            {
                sf::Vertex(sf::Vector2f(0, i * gap), sf::Color::White),
                sf::Vertex(sf::Vector2f(width, i * gap), sf::Color::White)};
        window.draw(line, 2, sf::Lines);
    }
    for (int j = 0; j < rows; j++)
    {
        sf::Vertex line[] =
            {
                sf::Vertex(sf::Vector2f(j * gap, 0), sf::Color::White),
                sf::Vertex(sf::Vector2f(j * gap, width), sf::Color::White)};
        window.draw(line, 2, sf::Lines);
    }
}

void draw(sf::RenderWindow &window, std::vector<std::vector<Spot>> &grid, int rows, int width)
{
    for (auto &row : grid)
    {
        for (auto &spot : row)
        {
            spot.draw(window);
        }
    }
    draw_grid(window, rows, width);
}

std::pair<int, int> get_clicked_pos(sf::Vector2i pos, int rows, int width)
{
    int gap = width / rows;
    int y = pos.y;
    int x = pos.x;
    int row = y / gap;
    int col = x / gap;
    return {row, col};
}

void logic(sf::RenderWindow &window, int width)
{
    int ROWS = 50;
    auto grid = make_grid(ROWS, width);

    std::optional<std::pair<int, int>> start = std::nullopt;
    std::optional<std::pair<int, int>> end = std::nullopt;

    bool run = true;
    bool started = false;

    while (run)
    {
        window.clear(sf::Color::Black); // ✅ clear each frame
        draw(window, grid, ROWS, width);
        window.display(); // ✅ display each frame

        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                run = false;
                break;
            }

            // Handle mouse clicks
            if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
            {
                sf::Vector2i pos = sf::Mouse::getPosition(window);
                auto [row, col] = get_clicked_pos(pos, ROWS, width);

                // ✅ bounds check
                if (row < 0 || row >= ROWS || col < 0 || col >= ROWS)
                    continue;

                Spot &spot = grid[row][col];

                if (!start.has_value() && spot.get_pos() != end)
                {
                    start = spot.get_pos();
                    spot.make_start();
                }
                else if (!end.has_value() && spot.get_pos() != start)
                {
                    end = spot.get_pos();
                    spot.make_end();
                }
                else if (spot.get_pos() != start && spot.get_pos() != end)
                {
                    spot.make_barrier();
                }
            }
            else if (sf::Mouse::isButtonPressed(sf::Mouse::Right))
            {
                sf::Vector2i pos = sf::Mouse::getPosition(window);
                auto [row, col] = get_clicked_pos(pos, ROWS, width);
                // ✅ bounds check
                if (row < 0 || row >= ROWS || col < 0 || col >= ROWS)
                    continue;
                Spot &spot = grid[row][col];
                spot.reset();
                if (start.has_value() && spot.get_pos() == start.value())
                {
                    start = std::nullopt;
                }
                else if (end.has_value() && spot.get_pos() == end.value())
                {
                    end = std::nullopt;
                }
            }
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space && start.has_value() && end.has_value() && !started)
            {
                started = true;
                for (auto &row : grid)
                {
                    for (auto &spot : row)
                    {
                        spot.update_neighbors(grid);
                    }
                }

                // Run the A* algorithm
                auto [start_row, start_col] = start.value();
                auto [end_row, end_col] = end.value();

                Spot *start_spot = &grid[start_row][start_col];
                Spot *end_spot = &grid[end_row][end_col];

                a_star_algorithm([&]()
                                 { draw(window, grid, ROWS, width); window.display(); }, grid, start_spot, end_spot);
            }
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::C)
            {
                started = false;
                start = std::nullopt;
                end = std::nullopt;

                grid = make_grid(ROWS, width);

                window.clear(sf::Color::Black);
                draw(window, grid, ROWS, width);
                window.display();
            }
        }
    }
}

void reconstruct_path(std::map<Spot *, Spot *> &came_from, Spot *current, std::function<void()> draw)
{
    while (came_from.find(current) != came_from.end())
    {
        current = came_from[current];
        current->make_path();
        draw();
    }
}

bool a_star_algorithm(std::function<void()> draw,
                      std::vector<std::vector<Spot>> &grid,
                      Spot *start,
                      Spot *end)
{
    // Priority queue of (f_score, count, Spot*)
    using QueueItem = std::tuple<float, int, Spot *>;
    auto cmp = [](const QueueItem &a, const QueueItem &b)
    {
        return std::get<0>(a) > std::get<0>(b); // min-heap based on f_score
    };
    std::priority_queue<QueueItem, std::vector<QueueItem>, decltype(cmp)> open_set(cmp);

    std::map<Spot *, Spot *> came_from;
    std::map<Spot *, float> g_score;
    std::map<Spot *, float> f_score;

    // Initialize g_score and f_score for all spots
    for (auto &row : grid)
    {
        for (auto &spot : row)
        {
            g_score[&spot] = std::numeric_limits<float>::infinity();
            f_score[&spot] = std::numeric_limits<float>::infinity();
        }
    }

    g_score[start] = 0.0f;
    f_score[start] = heuristic(start->get_pos(), end->get_pos());

    int count = 0;
    open_set.push({f_score[start], count, start});
    std::set<Spot *> open_set_hash = {start};

    while (!open_set.empty())
    {
        // Handle SFML events (like window close)
        sf::Event event;
        // You can optionally handle quit events here if needed.

        auto current = std::get<2>(open_set.top());
        open_set.pop();
        open_set_hash.erase(current);

        if (current == end)
        {
            reconstruct_path(came_from, end, draw);
            end->make_end();
            return true;
        }

        for (auto neighbor : current->neighbors_)
        {
            float temp_g_score = g_score[current] + 1.0f; // all edges = 1

            if (temp_g_score < g_score[neighbor])
            {
                came_from[neighbor] = current;
                g_score[neighbor] = temp_g_score;
                f_score[neighbor] = temp_g_score + heuristic(neighbor->get_pos(), end->get_pos());

                if (open_set_hash.find(neighbor) == open_set_hash.end())
                {
                    count++;
                    open_set.push({f_score[neighbor], count, neighbor});
                    open_set_hash.insert(neighbor);
                    neighbor->make_open();
                }
            }
        }

        draw();

        if (current != start)
        {
            current->make_closed();
        }
    }

    return false;
}