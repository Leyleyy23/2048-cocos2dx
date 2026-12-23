// Board.h
// Pure game logic of the 2048 board: no Cocos2d-x dependency, so it can be
// unit-tested on its own and reused by every game mode (classic, challenge).

#ifndef MODEL_BOARD_H_
#define MODEL_BOARD_H_

#include <utility>
#include <vector>

namespace game2048 {

// The four directions the player can move the tiles in.
enum class Direction { kUp, kDown, kLeft, kRight };

// What happened during one move. Returned by Board::Move().
struct MoveResult {
  bool moved = false;    // true if at least one tile changed position or merged
  int score_gained = 0;  // sum of all tiles created by merges in this move
  int merge_count = 0;   // number of merges in this move
};

// A square grid of tiles. A value of 0 means "empty cell".
class Board {
 public:
  explicit Board(int size = 4);

  int size() const { return size_; }
  int GetTile(int row, int col) const;
  void SetTile(int row, int col, int value);

  // Slides and merges all tiles in the given direction.
  // Each tile takes part in at most one merge per move.
  // If nothing changes, the board stays the same and result.moved is false.
  MoveResult Move(Direction direction);

  // True if at least one move in any direction would change the board.
  bool CanMove() const;

  // All empty cells as (row, col) pairs, in row-major order.
  std::vector<std::pair<int, int>> GetEmptyCells() const;

  // Largest tile value on the board (0 if the board is empty).
  int GetMaxTile() const;

  // Removes all tiles.
  void Clear();

  // Two boards are equal if they have the same size and the same tiles.
  bool operator==(const Board& other) const;
  bool operator!=(const Board& other) const { return !(*this == other); }

  // Slides and merges one line towards index 0, e.g. {2, 2, 2, 2} -> {4, 4, 0, 0}.
  // Returns the score gained. Public and static so it can be tested directly.
  static int SlideLine(std::vector<int>* line, int* merge_count);

 private:
  // Maps position `index` (0 = the edge the tiles move towards) in line
  // `line` to a board cell, depending on the direction.
  std::pair<int, int> CellFor(Direction direction, int line, int index) const;

  void CheckBounds(int row, int col) const;

  int size_;
  std::vector<std::vector<int>> cells_;
};

}  // namespace game2048

#endif  // MODEL_BOARD_H_
