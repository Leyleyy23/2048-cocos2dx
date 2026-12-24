#pragma once
#include "Board.h"

enum class Direction
{
    Left,
    Right,
    Up,
    Down
};

// everything that classic and challenge mode have in common
class Game
{
public:
    virtual ~Game() = default;

    bool move(Direction direction);
    const Board& board() const;

    int score() const;

    virtual void startNewGame() = 0;
    virtual bool hasWon() const = 0;
    virtual bool isGameOver() const = 0;

protected:
    // what happens after a valid move
    virtual void onMoved() = 0;

    Board board_;

    int score_ = 0;
};