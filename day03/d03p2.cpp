#include <iostream>
#include <print>
#include <vector>

namespace {

using Grid = std::vector<std::vector<bool>>;

Grid read_input() {
  Grid grid;
  std::string line{};
  while (std::getline(std::cin, line)) {
    grid.push_back(std::vector<bool>(line.size()));
    std::size_t index{};
    for (auto c : line) {
      if (c == '#') {
        grid.back()[index] = true;
      }
      ++index;
    }
  }
  return grid;
}

bool is_tree(const Grid& grid, std::size_t row_index, std::size_t col_index) {
  auto result = row_index < grid.size() && col_index < grid[row_index].size() && grid[row_index][col_index];
  return result;
}

}

// the comments indicate the positions of the corner if a square is rotated clockwise

int main() {
  auto grid = read_input();
  int total{};
  for (std::size_t row_index = 0; row_index < grid.size(); ++row_index) {
    for (std::size_t col_index = 0; col_index < grid[row_index].size(); ++col_index) {
      if (!grid[row_index][col_index]) { // top left
        continue;
      }
      for (auto other_row_index = row_index; other_row_index < grid.size(); ++other_row_index) {
        for (auto other_col_index = col_index + 1; other_col_index < grid[row_index].size(); ++other_col_index) {
          auto r_dist = other_row_index - row_index;
          auto c_dist = other_col_index - col_index;
          if (
              is_tree(grid, other_row_index, other_col_index) // top right
              && is_tree(grid, row_index+r_dist+c_dist, col_index+c_dist-r_dist) // bottom right
              && is_tree(grid, row_index+c_dist, col_index-r_dist) // bottom_left
             ) {
              ++total;
          }
        }
      }
    }
  }
  std::println("{}", total);
}
