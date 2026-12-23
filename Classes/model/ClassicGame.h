#pragma once 
#include <random>
#include "Board.h"

enum class Direction{Left, Right, Up, Down};

//classic game: board plus total score
class ClassicGame{
    public: 
        ClassicGame();


        //empty board , score is 0, random tiles 
        void startNewGame();
        //retirns true if something moved 
        bool move(Direction direction);

        //board for reading only
        const Board& board() const;
        int score()const;
        
        //true when 2048 is reached
        bool hasWon() const;
        
        //true if no more moves possible 
        bool isGameOver() const;

private :
    void addRandomTile(); 

    Board board_;
    int score_ = 0;
    bool hasWon_ = false;
    std::mt19937 random_;
};