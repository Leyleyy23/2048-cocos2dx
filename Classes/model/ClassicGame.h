#pragma once
#include <iosfwd>
#include <random>

#include "Game.h"

// classic mode: random new tiles, the goal is 2048
class ClassicGame : public Game
{
public:
    ClassicGame();

    void startNewGame() override;
    bool hasWon() const override;
    bool isGameOver() const override;

    void save(std::ostream& out) const;  // writes the game as text
    bool load(std::istream& in);         // returns false if the text is broken

protected:
    void onMoved() override;
    void rememberState() override;
    void restoreState() override;

private:
    void addRandomTile();  // puts a 2 or 4 into a random empty cell

    bool hasWon_ = false;
    std::mt19937 random_;  // creates the random numbers

    bool previousHasWon_ = false;
    std::mt19937 previousRandom_;
};