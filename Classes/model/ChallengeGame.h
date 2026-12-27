#pragma once
#include "Game.h"
#include "Level.h"

// challenge mode: fixed board, target tile and move limit, no random tiles
class ChallengeGame : public Game
{
public:
    explicit ChallengeGame(const Level& level);

    void startNewGame() override;
    bool hasWon() const override;
    bool isGameOver() const override;

    int movesLeft() const;
    const Level& level() const;

protected:
    void onMoved() override;
    void rememberState() override;
    void restoreState() override;

private:
    Level level_;
    int movesUsed_ = 0;
    int previousMovesUsed_ = 0;
};