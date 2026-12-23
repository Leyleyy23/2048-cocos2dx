// board_test.cpp
// Unit tests for the 2048 board logic. Self-contained (no test framework
// needed): build the `board_tests` target and run ./bin/board_tests.

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "model/Board.h"

using game2048::Board;
using game2048::Direction;
using game2048::MoveResult;

namespace {

int g_failures = 0;
int g_checks = 0;

void Check(bool condition, const std::string& message) {
  ++g_checks;
  if (!condition) {
    ++g_failures;
    std::cout << "  FAILED: " << message << "\n";
  }
}

// Builds a board from rows, e.g. {{2, 2, 0, 0}, {0, 0, 0, 0}, ...}.
Board MakeBoard(const std::vector<std::vector<int>>& rows) {
  Board board(static_cast<int>(rows.size()));
  for (size_t r = 0; r < rows.size(); ++r) {
    for (size_t c = 0; c < rows[r].size(); ++c) {
      board.SetTile(static_cast<int>(r), static_cast<int>(c), rows[r][c]);
    }
  }
  return board;
}

std::vector<int> Slide(std::vector<int> line, int* score) {
  int merges = 0;
  *score = Board::SlideLine(&line, &merges);
  return line;
}

void TestSlideLine() {
  std::cout << "SlideLine\n";
  int score = 0;

  // Example from the assignment: [2,2,2,2] -> [4,4,0,0], +8 points.
  Check(Slide({2, 2, 2, 2}, &score) == std::vector<int>({4, 4, 0, 0}),
        "[2,2,2,2] -> [4,4,0,0]");
  Check(score == 8, "[2,2,2,2] gives 8 points");

  // A newly merged tile must not merge again in the same move.
  Check(Slide({2, 2, 4, 0}, &score) == std::vector<int>({4, 4, 0, 0}),
        "[2,2,4,0] -> [4,4,0,0] (no double merge)");
  Check(score == 4, "[2,2,4,0] gives 4 points");

  Check(Slide({4, 4, 8, 8}, &score) == std::vector<int>({8, 16, 0, 0}),
        "[4,4,8,8] -> [8,16,0,0]");
  Check(score == 24, "[4,4,8,8] gives 24 points");

  // Tiles slide together across gaps before merging.
  Check(Slide({2, 0, 0, 2}, &score) == std::vector<int>({4, 0, 0, 0}),
        "[2,0,0,2] -> [4,0,0,0]");
  Check(Slide({0, 0, 0, 2}, &score) == std::vector<int>({2, 0, 0, 0}),
        "[0,0,0,2] -> [2,0,0,0]");
  Check(score == 0, "sliding without merge gives 0 points");

  // Three equal tiles: the two at the front merge.
  Check(Slide({2, 2, 2, 0}, &score) == std::vector<int>({4, 2, 0, 0}),
        "[2,2,2,0] -> [4,2,0,0]");

  Check(Slide({2, 4, 2, 4}, &score) == std::vector<int>({2, 4, 2, 4}),
        "[2,4,2,4] stays the same");
  Check(Slide({0, 0, 0, 0}, &score) == std::vector<int>({0, 0, 0, 0}),
        "empty line stays empty");
}

void TestMoveDirections() {
  std::cout << "Move in all four directions\n";
  const Board start = MakeBoard({{2, 0, 0, 2},
                                 {0, 4, 0, 4},
                                 {0, 0, 0, 0},
                                 {8, 0, 8, 0}});

  Board left = start;
  MoveResult r = left.Move(Direction::kLeft);
  Check(left == MakeBoard({{4, 0, 0, 0},
                           {8, 0, 0, 0},
                           {0, 0, 0, 0},
                           {16, 0, 0, 0}}),
        "move left");
  Check(r.moved && r.score_gained == 28 && r.merge_count == 3,
        "move left: moved, 28 points, 3 merges");

  Board right = start;
  right.Move(Direction::kRight);
  Check(right == MakeBoard({{0, 0, 0, 4},
                            {0, 0, 0, 8},
                            {0, 0, 0, 0},
                            {0, 0, 0, 16}}),
        "move right");

  Board up = start;
  r = up.Move(Direction::kUp);
  Check(up == MakeBoard({{2, 4, 8, 2},
                         {8, 0, 0, 4},
                         {0, 0, 0, 0},
                         {0, 0, 0, 0}}),
        "move up");
  Check(r.score_gained == 0, "move up: no merges, 0 points");

  Board down = start;
  down.Move(Direction::kDown);
  Check(down == MakeBoard({{0, 0, 0, 0},
                           {0, 0, 0, 0},
                           {2, 0, 0, 2},
                           {8, 4, 8, 4}}),
        "move down");
}

void TestNoChange() {
  std::cout << "Move without change\n";
  Board board = MakeBoard({{2, 4, 0, 0},
                           {8, 0, 0, 0},
                           {0, 0, 0, 0},
                           {0, 0, 0, 0}});
  const Board before = board;
  const MoveResult r = board.Move(Direction::kLeft);
  Check(!r.moved, "nothing moved -> moved == false");
  Check(r.score_gained == 0, "nothing moved -> 0 points");
  Check(board == before, "nothing moved -> board unchanged");
}

void TestCanMove() {
  std::cout << "CanMove (game over detection)\n";
  Check(MakeBoard({{2, 4, 2, 4},
                   {4, 2, 4, 2},
                   {2, 4, 2, 4},
                   {4, 2, 4, 2}}).CanMove() == false,
        "full board without equal neighbours -> game over");
  Check(MakeBoard({{2, 4, 2, 4},
                   {4, 2, 4, 2},
                   {2, 4, 2, 4},
                   {4, 2, 4, 4}}).CanMove() == true,
        "full board with a horizontal pair -> can move");
  Check(MakeBoard({{2, 4, 2, 4},
                   {4, 2, 4, 2},
                   {2, 4, 2, 2},
                   {4, 2, 4, 2}}).CanMove() == true,
        "full board with a vertical pair -> can move");
  Check(MakeBoard({{2, 4, 2, 4},
                   {4, 2, 4, 2},
                   {2, 4, 0, 4},
                   {4, 2, 4, 2}}).CanMove() == true,
        "board with an empty cell -> can move");
}

void TestHelpers() {
  std::cout << "Helpers and edge cases\n";
  Board board(4);
  Check(board.GetEmptyCells().size() == 16, "new board has 16 empty cells");
  Check(board.GetMaxTile() == 0, "new board has max tile 0");
  board.SetTile(1, 2, 2048);
  Check(board.GetMaxTile() == 2048, "max tile after SetTile");
  Check(board.GetEmptyCells().size() == 15, "15 empty cells after SetTile");
  board.Clear();
  Check(board.GetEmptyCells().size() == 16, "Clear() empties the board");

  bool thrown = false;
  try {
    board.GetTile(4, 0);
  } catch (const std::out_of_range&) {
    thrown = true;
  }
  Check(thrown, "GetTile out of range throws std::out_of_range");

  thrown = false;
  try {
    Board too_small(1);
  } catch (const std::invalid_argument&) {
    thrown = true;
  }
  Check(thrown, "board size 1 throws std::invalid_argument");

  Board big(6);
  big.SetTile(0, 5, 2);
  big.SetTile(0, 0, 2);
  const MoveResult r = big.Move(Direction::kLeft);
  Check(big.GetTile(0, 0) == 4 && r.score_gained == 4, "6x6 board works");
}

}  // namespace

int main() {
  TestSlideLine();
  TestMoveDirections();
  TestNoChange();
  TestCanMove();
  TestHelpers();

  std::cout << "\n" << (g_checks - g_failures) << "/" << g_checks
            << " checks passed\n";
  return g_failures == 0 ? 0 : 1;
}
