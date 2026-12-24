#pragma once
#include <string>
#include <vector>

// one challenge: a fixed board, a target and a move limit
struct Level
{
    std::string name;
    std::vector<std::vector<int>> cells;
    int target;
    int moveLimit;
};

// clang-format off
//the built-in challenges
inline std::vector<Level> builtInLevels()
{
    return 
    {
        {"Level 1", {{ 2, 2, 4, 8},
                     { 0, 0, 0, 0},
                     { 0, 0, 0, 0},
                     {16, 0, 0, 0}}, 32, 5},

        {"Level 2", {{16, 0, 0, 8},
                     { 8, 0, 0, 4},
                     { 4, 0, 0, 2},
                     { 4, 16, 0, 2}}, 64, 6}
    };
}
// clang-format on