#pragma once 
#include <random>
#include "Game.h"
#include <iosfwd>

//classic mode: random new tiles goal is 2048
class ClassicGame : public Game 
{
public:
    ClassicGame();

    void startNewGame() override;
    
    bool hasWon() const override;
    bool isGameOver() const override;

     //writes the game as text
    void save(std::ostream& out) const;
   
    //returns false if the text is broken
    bool load(std::istream& in);

protected:

    void onMoved() override;

private:

//puts a 2 or 4 into a random empty cell
    void addRandomTile();

    bool hasWon_ = false;
    std::mt19937 random_;
};