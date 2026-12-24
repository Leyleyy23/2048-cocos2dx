#pragma once

#include <string>
#include <vector>


// keeps the scores of finshed classic games in  file
class Leaderboard {
    
public:

    static void addScore(int score);
    static std::vector<int> topScores();

private:
    static std::string filePath();
};