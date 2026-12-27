#include "ChallengeGame.h"

ChallengeGame::ChallengeGame(const Level& level) : level_(level) { startNewGame(); }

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
    clearUndo();
}

void ChallengeGame::onMoved() { ++movesUsed_; }

void ChallengeGame::rememberState()
{
    Game::rememberState();  // board and score
    previousMovesUsed_ = movesUsed_;
}

void ChallengeGame::restoreState()
{
    Game::restoreState();
    movesUsed_ = previousMovesUsed_;
}

int ChallengeGame::movesLeft() const { return level_.moveLimit - movesUsed_; }

const Level& ChallengeGame::level() const { return level_; }

bool ChallengeGame::hasWon() const { return board_.maxTile() >= level_.target; }

bool ChallengeGame::isGameOver() const
{
    return hasWon() || !board_.canMove() || movesLeft() == 0;
}