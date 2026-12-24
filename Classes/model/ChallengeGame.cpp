#include "ChallengeGame.h"

ChallengeGame::ChallengeGame(const Level& level) : level_(level)
{
    startNewGame();
}

void ChallengeGame::startNewGame()
{
    board_ = Board(static_cast<int>(level_.cells.size()));
    for (int row = 0; row < board_.size(); ++row)
    {
        for (int col = 0; col < board_.size(); ++col)
        {
            board_.set(row, col, level_.cells.at(row).at(col));
        }
    }
    score_ = 0;
    movesUsed_ = 0;
}

void ChallengeGame::onMoved()
{
    ++movesUsed_;
}

int ChallengeGame::movesLeft() const
{
    return level_.moveLimit - movesUsed_;
}

const Level& ChallengeGame::level() const
{
    return level_;
}

bool ChallengeGame::hasWon() const
{
    
    return board_.maxTile() >= level_.target;
    
}

bool ChallengeGame::isGameOver() const
{
    return hasWon() || ! board_.canMove() || movesLeft() == 0;
}