#include "../Classes/model/Board.h"

#include <iostream>
#include <stdexcept>
#include <string>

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

int main() {
    testNewBoard();
    testSetAndRead();
    testInvalidSize();

    std::cout << failures << " test(s) failed\n";
    return failures == 0 ? 0 : 1;
}