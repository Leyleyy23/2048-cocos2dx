// This file was written with the assistance of Claude Opus 5.6, checked manually for correctness

#include <iostream>
#include <string>

#include "../Classes/model/ChallengeGame.h"

int failures = 0;

void check(bool condition, const std::string& name)
{
    std::cout << (condition ? "PASSED: " : "FAILED: ") << name << "\n";
    if (!condition)
    {
        ++failures;
    }
}

int main()
{
    // Level 1: left, left, left, up
    ChallengeGame first(builtInLevels().at(0));
    first.move(Direction::Left);
    first.move(Direction::Left);
    first.move(Direction::Left);
    check(!first.move(Direction::Left), "a move that changes nothing is rejected");
    check(first.movesLeft() == 2, "a rejected move is not counted");
    first.move(Direction::Up);
    check(first.hasWon() && first.isGameOver(), "level 1 can be won");

    // Level 2: up, up, up, left, left
    ChallengeGame second(builtInLevels().at(1));
    second.move(Direction::Up);
    second.move(Direction::Up);
    second.move(Direction::Up);
    second.move(Direction::Left);
    second.move(Direction::Left);
    check(second.hasWon(), "level 2 can be won");

    // Wasting moves: the limit ends the game
    ChallengeGame lost(builtInLevels().at(0));
    lost.move(Direction::Left);
    lost.move(Direction::Left);
    lost.move(Direction::Left);
    lost.move(Direction::Right);
    lost.move(Direction::Left);
    check(lost.isGameOver() && !lost.hasWon(), "no moves left means lost");
    check(!lost.move(Direction::Up), "no move is possible after the end");

    lost.startNewGame();
    check(lost.movesLeft() == 5 && lost.board().at(0, 3) == 8, "restart resets the level");

    std::cout << failures << " test(s) failed\n";
    return failures == 0 ? 0 : 1;
}