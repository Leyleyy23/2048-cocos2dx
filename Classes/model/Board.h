#pragma once
#include <vector>


struct MoveResult{
    bool moved = false; //true if at least one tile moved or merged
    
    int score = 0; //points for the move/merge 
};


class Board {
    public: 
        explicit Board(int boardSize = 4);

        int size() const; // returns the side length, e.g 4 for a 4x4 board
        int at(int row, int col)const; //returns number at specified row and col
        void set(int row, int col, int value); //sets value into specified row and col

        //moves all tiles to the left and merges them 
        MoveResult moveLeft(); 

        //moves all tiles to the right and merges them 
        MoveResult moveRight();

        //moves all tiles up and merhes them
        MoveResult moveUp();

        //moves all tiles down and merges them 
        MoveResult moveDown();

        //tells the game if any move is left, returns true if at least one move is possible
        bool canMove() const;

        //returns the biggest number on the board
        int maxTile() const;

    private:
        //reverses each row
        void mirrorRows();

        //swaps rows and columns
        void transpose();

        std::vector<std::vector<int>>cells_; 
        //tile values, row by row, 0 means cell has no tile  
        

};