#include "Board.h"
#include <stdexcept>
#include <algorithm> 
#include <utility>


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


    //retunrs the row wihtout zeroes
    std::vector<int> removeZeroes(const std::vector<int>&row)
    {
        std::vector<int> tiles;

        for(int value: row) 
        {
            if(value != 0)
            {
                tiles.push_back(value);
            }
        }

        return tiles;
    }


    struct MergeResult {
        std::vector<int> tiles;  //tiles after merging
        int score = 0; //points earned
    };


    //merges the same number neighbour tiles form left to right 
    //and calculates the points
    MergeResult mergeTiles(const std::vector<int>& tiles)
    {
        MergeResult result; 

        //position of tile to currently look at 
        std::size_t i = 0; 


        while(i < tiles.size())
        {
            bool hasNext = i +1 < tiles.size();

            if(hasNext && tiles.at(i) == tiles.at(i+1))
            {

                int doubledvalue = tiles.at(i) *2;

                //the two tiles merge if there is a neighbour and the  neighbour is the same number
                result.tiles.push_back(doubledvalue);
                result.score += doubledvalue;

                //moving i by 2 since we merged 2 tiles 
                i = i +2; 
            }
            else 
            {
                //the tile stays as is
                result.tiles.push_back(tiles.at(i));
                
                //moving i by 1 since nothing was merged
                i = i +1;
            }
            
        }
          return result;
    }


    //moves a whole row to the left (cputting everything together)
    MergeResult moveRowLeft(const std::vector<int>&row)
    {
        //1. remving the zeroes from the row
        std::vector<int> tiles = removeZeroes(row);

        //2. merging the tiles that are left and storing MergeResult
         MergeResult result = mergeTiles(tiles);

        // 3. filling result.tiles with zeroes, so original length of row 
        result.tiles.resize(row.size());

        return result;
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

MoveResult Board::moveLeft()
{

    MoveResult moveResult; 

    for(std::vector<int>& row: cells_)
    {
        MergeResult rowResult = moveRowLeft(row);

        //1. if rowResult.tiles is different form row, set moveResult.moved to true
        if(rowResult.tiles != row)
        {
            moveResult.moved = true;
        }
        
        //2. adding this rows points to moveResult.score
        moveResult.score += rowResult.score;

        //3. replacing row with rowResult.tiles 
        row = rowResult.tiles;
    
    }

    return moveResult;
}


//reverses every row into reverse order 
void Board::mirrorRows()
{
    for (std::vector<int>& row: cells_)
    {
        std::reverse(row.begin(), row.end());
    }
}


MoveResult Board::moveRight()
{
    //1. right becomes left
    mirrorRows(); 
    //2. use the existing rules                  
    MoveResult result = moveLeft(); 
    //3. mirroring again in order to get the original direction back
    mirrorRows();  
    
    return result;
}


//swaps rows and columns so first column becomes first row
void Board::transpose()
{
    for(int row = 0; row < size(); row++)
     {
        for(int col = row +1 ; col < size(); col++)
        {
            std::swap(cells_.at(row).at(col), cells_.at(col).at(row));
        }
     }
}


//move up 
MoveResult Board::moveUp()
{
    //1.transpose, so up  = left
    transpose();

    //2. move left and store result 
    MoveResult result = moveLeft();

    //3. transposing again so its up again instead of left 
    transpose();

    return result;
}


//move down
MoveResult Board::moveDown()
{
    //1.transpose, so down  = right
    transpose();

    //2. move right and store result 
    MoveResult result = moveRight();

    //3. transposing again so its down again instead of right 
    transpose();

    return result;
}


//are there any moves left?
bool Board::canMove() const
{
    for(int row = 0; row < size(); ++row)
    {
        for(int col = 0; col < size(); ++col)
        {
            //1. if cell = empty , returning true 
            if(at(row, col) == 0)
            {
                return true;
            }

            //2. if cell to right exists and has same number returning true

            if(col + 1 < size() && at(row, col) == at(row, col +1))
            {
                return true;
            }


            //3. if cell  below exists and has same number returning true
            if(row + 1  < size() && at(row, col) == at(row+ 1, col))
            {
                return true;
            }
        }
    }

    return false; 
}


//returns biggest number on board
int Board::maxTile() const
{
    int biggest= 0;

    for(int row = 0; row < size(); ++row)
    {
        for(int col = 0; col < size(); ++col)
        {

            if(at(row, col) > biggest)
            {
                biggest = at(row, col);
            }
        }
    }

    return biggest;
    
}


