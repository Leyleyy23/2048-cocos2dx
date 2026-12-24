#include "Leaderboard.h"
#include <algorithm>
#include <fstream>
#include <functional>
#include "cocos2d.h"

namespace 
{
    //only the best 10 are kept
    const std::size_t kMaxScores = 10; 
}


std::string Leaderboard::filePath()
{
    return cocos2d::FileUtils::getInstance() ->getWritablePath() + "leaderboard.txt";
}

std::vector<int> Leaderboard::topScores()
{
    std::vector<int> scores;
    std::ifstream file(filePath());

    int score = 0;
    
    while (file >> score) //until no more numbers
    {
        scores.push_back(score);
    }
    return scores;
}

void Leaderboard::addScore(int score)
{
    std::vector<int> scores = topScores();
    scores.push_back(score);

    //biggest first
    std::sort(scores.begin(), scores.end(), std::greater<int>()); 

    if (scores.size() > kMaxScores)
    {
        //drops the lowest one
        scores.resize(kMaxScores);
    }

    std::ofstream file(filePath());

    for (int value : scores)
    {
        file << value << "\n";
    }

    
}