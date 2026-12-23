#include "Board.h"
#include <stdexcept>

namespace {

    const int kMinBoardSize = 2; 

    //if boardisze is valid it returns boardSize, otherwise throws an error
    int checkedSize(int boardSize) 
    {
        if(boardSize <kMinBoardSize){
            throw std::invalid_argument("Board size has to be at least 2");
        }

        return boardSize; 
    }
} //namespace end

Board::Board(int boardSize) 
: cells_(checkedSize(boardSize), std::vector<int>(checkedSize(boardSize),0)) {}
 //creating square grid filled with 0 (no tiles)

int Board::size() const {
    return static_cast<int>(cells_.size()); //row number converted to int
}


int Board::at(int row, int col) const{
    return cells_.at(row).at(col);
    //error if row or col is outside grid
}


void Board::set(int row, int col, int value) {
    cells_.at(row).at(col)= value; //replaces old number in cell 
}

