#pragma once 
#include <random>
#include "Board.h"
#include <iosfwd>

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

        //writes the game as text
        void save(std::ostream& out) const;

        //reads a saved game, returns false if the text is broken
        bool load(std::istream& in);

private :
    void addRandomTile(); 

    Board board_;
    int score_ = 0;
    bool hasWon_ = false;
    std::mt19937 random_;
};