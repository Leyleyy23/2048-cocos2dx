#include "ClassicGame.h"
#include <utility>
#include <vector>
#include <ostream>
#include <istream>

ClassicGame::ClassicGame() : random_(std::random_device{}())
{
    startNewGame();
}

const Board& ClassicGame::board() const
{
    return board_;
}

int  ClassicGame::score() const
{
    return score_;
}

bool ClassicGame::hasWon() const
{
    return hasWon_;
}

bool ClassicGame::isGameOver() const
{
    return ! board_.canMove();
}

void ClassicGame::startNewGame()
{
    board_ = Board();
    score_ = 0;
    hasWon_ = false;

    addRandomTile();
    addRandomTile();
}

void ClassicGame::addRandomTile()
{
    //row and col of each empty cell
    std::vector<std::pair<int, int>> emptyCells;


    //going through each row and cooll and if cell is empty, adding to the list
    for(int row = 0; row < board_.size(); ++row)
    {
        for(int col = 0; col < board_.size(); ++col)
        {
            if(board_.at(row, col) == 0)
            {
                //adding position to the list
                emptyCells.push_back({row, col});
            }
        }
    }


    //if theres no more space left
    if (emptyCells.empty())
    {
        return;
    }

    //picks one of the empty cells random
    std::uniform_int_distribution<int> pickCell(0, static_cast<int>(emptyCells.size()) - 1);
    std::pair<int, int> cell = emptyCells.at(pickCell(random_));


    //a number from 1 to 10: 1 gives a 4 everything else gives a 2
    std::uniform_int_distribution<int> pickValue(1, 10);
    int value = pickValue(random_) ==1 ? 4 : 2;

    board_.set(cell.first, cell.second, value);
}

bool ClassicGame::move(Direction direction)
{
    MoveResult result;

    switch(direction)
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

    //if nothing moved , no new tile
    if(!result.moved) 
    {
        return false;
    }

    score_ += result.score;

    //reaching 2048 win the game
    if (board_.maxTile() >= 2048)
    {
        hasWon_ = true;
    }


    addRandomTile();


    return true;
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
        return false; //file is empty or broken
    }
    if (size < 2 || size > 8 || score < 0)
    {
        return false; //these numbers make no sense
    }

    Board loadedBoard(size);
    for (int row = 0; row < size; ++row)
    {
        for (int col = 0; col < size; ++col)
        {
            int value = 0;
            if (!(in >> value) || value < 0)
            {
                return false; //a cell is missing or wrong
            }
            loadedBoard.set(row, col, value);
        }
    }

    //everything was fine so useing the loaded game
    board_ = loadedBoard;
    score_ = score;
    hasWon_ = won;
    return true;
}
