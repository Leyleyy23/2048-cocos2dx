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

    // returns true if something moved
    bool move(Direction direction);
    // takes back the last move, false if not possible
    bool undo();

    const Board& board() const;
    int score() const;

    virtual void startNewGame() = 0;
    virtual bool hasWon() const = 0;
    virtual bool isGameOver() const = 0;

protected:
    // what happens after a valid move
    virtual void onMoved() = 0;

    // stores everything undo needs
    virtual void rememberState();
    // brings it back
    virtual void restoreState();
    void clearUndo();

    Board board_;
    int score_ = 0;

private:
    Board previousBoard_;
    int previousScore_ = 0;
    bool canUndo_ = false;
};