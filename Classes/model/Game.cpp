#include "Game.h"

const Board& Game::board() const { return board_; }

int Game::score() const { return score_; }

bool Game::move(Direction direction)
{
    if (isGameOver())
    {
        return false;
    }

    MoveResult result;
    Board next = board_;  // tryingh the move on a copy first

    switch (direction)
    {
        case Direction::Left:
            result = next.moveLeft();
            break;
        case Direction::Right:
            result = next.moveRight();
            break;
        case Direction::Up:
            result = next.moveUp();
            break;
        case Direction::Down:
            result = next.moveDown();
            break;
    }

    // if nothing moved the move doesnt count
    if (!result.moved)
    {
        return false;
    }

    rememberState();  // old state, before anything changes
    canUndo_ = true;

    board_ = next;
    score_ += result.score;
    onMoved();
    return true;
}

bool Game::undo()
{
    if (!canUndo_ || isGameOver())
    {
        return false;
    }
    restoreState();
    canUndo_ = false;  // only one step back
    return true;
}

void Game::rememberState()
{
    previousBoard_ = board_;
    previousScore_ = score_;
}

void Game::restoreState()
{
    board_ = previousBoard_;
    score_ = previousScore_;
}

void Game::clearUndo() { canUndo_ = false; }