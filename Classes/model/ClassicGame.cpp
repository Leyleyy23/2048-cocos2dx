#include "ClassicGame.h"

#include <istream>
#include <ostream>
#include <utility>
#include <vector>

ClassicGame::ClassicGame() : random_(std::random_device{}()) { startNewGame(); }

bool ClassicGame::hasWon() const { return hasWon_; }

bool ClassicGame::isGameOver() const { return !board_.canMove(); }

void ClassicGame::startNewGame()
{
    board_ = Board();
    score_ = 0;
    hasWon_ = false;

    addRandomTile();
    addRandomTile();
    clearUndo();
}

void ClassicGame::onMoved()
{
    // reaching 2048 wins the game
    if (board_.maxTile() >= 2048)
    {
        hasWon_ = true;
    }
    addRandomTile();
}

void ClassicGame::rememberState()
{
    Game::rememberState();  // board and score
    previousHasWon_ = hasWon_;
    previousRandom_ = random_;  // so the same move gives the same new tile
}

void ClassicGame::restoreState()
{
    Game::restoreState();
    hasWon_ = previousHasWon_;
    random_ = previousRandom_;
}

void ClassicGame::addRandomTile()
{
    // row and col of each empty cell
    std::vector<std::pair<int, int>> emptyCells;

    for (int row = 0; row < board_.size(); ++row)
    {
        for (int col = 0; col < board_.size(); ++col)
        {
            if (board_.at(row, col) == 0)
            {
                emptyCells.push_back({row, col});
            }
        }
    }

    // no space left
    if (emptyCells.empty())
    {
        return;
    }

    // picks one of the empty cells at random
    std::uniform_int_distribution<int> pickCell(0, static_cast<int>(emptyCells.size()) - 1);
    std::pair<int, int> cell = emptyCells.at(pickCell(random_));

    // a number from 1 to 10: 1 gives a 4, everything else gives a 2
    std::uniform_int_distribution<int> pickValue(1, 10);
    int value = pickValue(random_) == 1 ? 4 : 2;

    board_.set(cell.first, cell.second, value);
}

void ClassicGame::save(std::ostream& out) const
{
    out << board_.size() << " " << score_ << " " << hasWon_ << "\n";

    for (int row = 0; row < board_.size(); ++row)
    {
        for (int col = 0; col < board_.size(); ++col)
        {
            out << board_.at(row, col) << " ";
        }
        out << "\n";
    }
}

bool ClassicGame::load(std::istream& in)
{
    int size = 0;
    int score = 0;
    bool won = false;

    if (!(in >> size >> score >> won))
    {
        return false;  // file is empty or broken
    }
    if (size < 2 || size > 8 || score < 0)
    {
        return false;  // these numbers make no sense
    }

    Board loadedBoard(size);
    for (int row = 0; row < size; ++row)
    {
        for (int col = 0; col < size; ++col)
        {
            int value = 0;
            if (!(in >> value) || value < 0)
            {
                return false;  // a cell is missing or wrong
            }
            loadedBoard.set(row, col, value);
        }
    }

    // everything was fine, so use the loaded game
    board_ = loadedBoard;
    score_ = score;
    hasWon_ = won;
    clearUndo();
    return true;
}