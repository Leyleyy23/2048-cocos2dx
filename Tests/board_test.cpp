//This file was written with the assitance of Claude Opus 5.6, checked manually for correctness 

#include "../Classes/model/Board.h"

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

int failures = 0;

// Prints PASSED or FAILED, so we don't repeat the if/else in every test.
void check(bool condition, const std::string& name) {
    if (condition) {
        std::cout << "PASSED: " << name << "\n";
    } else {
        std::cout << "FAILED: " << name << "\n";
        ++failures;
    }
}

void testNewBoard() {
    Board board;
    check(board.size() == 4, "default board has size 4");

    bool allZero = true;
    for (int row = 0; row < board.size(); ++row) {
        for (int col = 0; col < board.size(); ++col) {
            if (board.at(row, col) != 0) {
                allZero = false;
            }
        }
    }
    check(allZero, "new board is empty");
}

void testSetAndRead() {
    Board board;
    board.set(0, 1, 2);
    check(board.at(0, 1) == 2, "a number that was set can be read back");
    check(board.at(1, 0) == 0, "other cells stay empty");
}

void testInvalidSize() {
    for (int badSize : {-3, 0, 1}) {
        bool thrown = false;
        try {
            Board board(badSize);
        } catch (const std::invalid_argument&) {
            thrown = true;
        }
        check(thrown, "size " + std::to_string(badSize) + " throws invalid_argument");
    }

    Board smallest(2);
    check(smallest.size() == 2, "size 2 is allowed");
}


// Puts one row on the top of a new board, moves left and compares everything.
void checkMoveLeft(const std::vector<int>& before, const std::vector<int>& after,
                   int expectedScore, bool expectedMoved, const std::string& name) {
    const int size = static_cast<int>(before.size());
    Board board(size);
    for (int col = 0; col < size; ++col) {
        board.set(0, col, before.at(col));
    }

    MoveResult result = board.moveLeft();

    bool sameTiles = true;
    for (int col = 0; col < size; ++col) {
        if (board.at(0, col) != after.at(col)) {
            sameTiles = false;
        }
    }
    check(sameTiles, name + ": tiles");
    check(result.score == expectedScore, name + ": score");
    check(result.moved == expectedMoved, name + ": moved");
}

void testMoveLeftOneRow() {
    checkMoveLeft({2, 0, 0, 2}, {4, 0, 0, 0}, 4, true, "merge across a gap");
    checkMoveLeft({2, 2, 2, 0}, {4, 2, 0, 0}, 4, true, "three equal tiles");
    checkMoveLeft({2, 2, 2, 2}, {4, 4, 0, 0}, 8, true, "two merges in one row");
    checkMoveLeft({4, 4, 8, 0}, {8, 8, 0, 0}, 8, true, "new tile does not merge again");
    checkMoveLeft({0, 0, 0, 2}, {2, 0, 0, 0}, 0, true, "slide without merge");
    checkMoveLeft({2, 4, 2, 4}, {2, 4, 2, 4}, 0, false, "full row, nothing to do");
    checkMoveLeft({2, 4, 0, 0}, {2, 4, 0, 0}, 0, false, "already on the left");
    checkMoveLeft({0, 0, 0, 0}, {0, 0, 0, 0}, 0, false, "empty row");
    checkMoveLeft({2, 2, 0, 4, 4}, {4, 8, 0, 0, 0}, 12, true, "5x5 board");
}

// Several rows at once: the points add up, and one moving row is enough.
void testMoveLeftWholeBoard() {
    Board board;
    board.set(0, 0, 2);
    board.set(0, 1, 2);
    board.set(1, 3, 8);
    board.set(2, 1, 16);
    board.set(2, 2, 16);
    board.set(3, 0, 4);

    MoveResult result = board.moveLeft();

    check(board.at(0, 0) == 4 && board.at(0, 1) == 0, "whole board: row 0 merged");
    check(board.at(1, 0) == 8 && board.at(1, 3) == 0, "whole board: row 1 slid");
    check(board.at(2, 0) == 32 && board.at(2, 1) == 0 && board.at(2, 2) == 0,
          "whole board: row 2 merged");
    check(board.at(3, 0) == 4, "whole board: row 3 unchanged");
    check(result.score == 36, "whole board: score is 4 + 32");
    check(result.moved, "whole board: moved");
}

int main() {
    testNewBoard();
    testSetAndRead();
    testInvalidSize();
    testMoveLeftOneRow();
    testMoveLeftWholeBoard();

    std::cout << failures << " test(s) failed\n";
    return failures == 0 ? 0 : 1;
}