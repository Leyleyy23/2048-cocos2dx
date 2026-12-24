#include "Game.h"

const Board& Game::board() const
{
    return board_;
}

int Game::score() const
{
    return score_;
}

bool Game::move(Direction direction)
{
    if (isGameOver())
    {
        return false;
    }

    MoveResult result;

    switch (direction)
    {
        case Direction::Left:
            result = board_.moveLeft();
            break;
        case Direction::Right:
            result = board_.moveRight();
            break;
        case Direction::Up:
            result = board_.moveUp();
            break;
        case Direction::Down:
            result = board_.moveDown();
            break;
    }

    //if nothing moved move does not count
    if (!result.moved)
    {
        return false;
    }

    score_ += result.score;

    onMoved();
    
    return true;
}