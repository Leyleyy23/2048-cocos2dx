// Board.cpp
// Implementation of the 2048 board logic (see Board.h).

#include "model/Board.h"

#include <algorithm>
#include <stdexcept>

namespace game2048 {

Board::Board(int size) : size_(size) {
  if (size < 2) {
    throw std::invalid_argument("Board size must be at least 2");
  }
  cells_.assign(size_, std::vector<int>(size_, 0));
}

void Board::CheckBounds(int row, int col) const {
  if (row < 0 || row >= size_ || col < 0 || col >= size_) {
    throw std::out_of_range("Board cell out of range");
  }
}

int Board::GetTile(int row, int col) const {
  CheckBounds(row, col);
  return cells_[row][col];
}

void Board::SetTile(int row, int col, int value) {
  CheckBounds(row, col);
  cells_[row][col] = value;
}

void Board::Clear() {
  for (auto& row : cells_) {
    std::fill(row.begin(), row.end(), 0);
  }
}

int Board::SlideLine(std::vector<int>* line, int* merge_count) {
  // Step 1: collect the non-empty tiles in order ("slide together").
  std::vector<int> tiles;
  for (int value : *line) {
    if (value != 0) {
      tiles.push_back(value);
    }
  }

  // Step 2: merge equal neighbours, front to back. After a merge we skip
  // the partner tile, so every tile merges at most once per move.
  std::vector<int> result;
  int score = 0;
  for (size_t i = 0; i < tiles.size(); ++i) {
    if (i + 1 < tiles.size() && tiles[i] == tiles[i + 1]) {
      const int merged = tiles[i] * 2;
      result.push_back(merged);
      score += merged;
      if (merge_count != nullptr) {
        ++(*merge_count);
      }
      ++i;  // skip the partner tile
    } else {
      result.push_back(tiles[i]);
    }
  }

  // Step 3: fill the rest of the line with empty cells.
  result.resize(line->size(), 0);
  *line = result;
  return score;
}

std::pair<int, int> Board::CellFor(Direction direction, int line,
                                   int index) const {
  const int last = size_ - 1;
  switch (direction) {
    case Direction::kLeft:
      return {line, index};          // row `line`, read left to right
    case Direction::kRight:
      return {line, last - index};   // row `line`, read right to left
    case Direction::kUp:
      return {index, line};          // column `line`, read top to bottom
    case Direction::kDown:
      return {last - index, line};   // column `line`, read bottom to top
  }
  throw std::logic_error("Unknown direction");
}

MoveResult Board::Move(Direction direction) {
  MoveResult result;
  for (int line = 0; line < size_; ++line) {
    // Copy one row or column into a vector, ordered towards the move direction.
    std::vector<int> values(size_);
    for (int i = 0; i < size_; ++i) {
      const auto cell = CellFor(direction, line, i);
      values[i] = cells_[cell.first][cell.second];
    }

    const std::vector<int> before = values;
    result.score_gained += SlideLine(&values, &result.merge_count);

    if (values != before) {
      result.moved = true;
      // Write the changed line back into the board.
      for (int i = 0; i < size_; ++i) {
        const auto cell = CellFor(direction, line, i);
        cells_[cell.first][cell.second] = values[i];
      }
    }
  }
  return result;
}

bool Board::CanMove() const {
  for (int row = 0; row < size_; ++row) {
    for (int col = 0; col < size_; ++col) {
      const int value = cells_[row][col];
      if (value == 0) {
        return true;  // an empty cell means some tile can slide
      }
      if (col + 1 < size_ && cells_[row][col + 1] == value) {
        return true;  // horizontal merge possible
      }
      if (row + 1 < size_ && cells_[row + 1][col] == value) {
        return true;  // vertical merge possible
      }
    }
  }
  return false;
}

std::vector<std::pair<int, int>> Board::GetEmptyCells() const {
  std::vector<std::pair<int, int>> empty;
  for (int row = 0; row < size_; ++row) {
    for (int col = 0; col < size_; ++col) {
      if (cells_[row][col] == 0) {
        empty.emplace_back(row, col);
      }
    }
  }
  return empty;
}

int Board::GetMaxTile() const {
  int max_tile = 0;
  for (const auto& row : cells_) {
    max_tile = std::max(max_tile, *std::max_element(row.begin(), row.end()));
  }
  return max_tile;
}

bool Board::operator==(const Board& other) const {
  return size_ == other.size_ && cells_ == other.cells_;
}

}  // namespace game2048
