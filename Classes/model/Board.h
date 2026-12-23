#pragma once
#include <vector>


class Board {
    public: 
        explicit Board(int boardSize = 4);

        int size() const; // returns the side length, e.g 4 for a 4x4 board
        int at(int row, int col)const; //returns number at specified row and col
        void set(int row, int col, int value); //sets value into specified row and col


    private:
        std::vector<std::vector<int>>cells_; 
        //tile values, row by row, 0 means cell has no tile   

};