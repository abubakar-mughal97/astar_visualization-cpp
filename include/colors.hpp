#pragma once
#include <tuple>

namespace colors
{
    const std::tuple<int, int, int> red(255, 0, 0); // square is already looked at
    const std::tuple<int, int, int> green(0, 255, 0);
    const std::tuple<int, int, int> blue(0, 0, 255);
    const std::tuple<int, int, int> yellow(255, 255, 0);
    const std::tuple<int, int, int> white(255, 255, 255); // square is not yet looked at
    const std::tuple<int, int, int> black(0, 0, 0);       // square is barrier
    const std::tuple<int, int, int> purple(128, 0, 128);  // path
    const std::tuple<int, int, int> orange(255, 165, 0);  // start node
    const std::tuple<int, int, int> grey(128, 128, 128);
    const std::tuple<int, int, int> turquoise(64, 224, 208); // end node

}