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

}

int main() {
  auto grid = read_input();
  int total{};
  for (std::size_t row_index = 0; row_index < grid.size(); ++row_index) {
    for (std::size_t col_index = 0; col_index < grid[row_index].size(); ++col_index) {
      if (!grid[row_index][col_index]) {
        continue;
      }
      for (auto other_col_index = col_index + 1; other_col_index < grid[row_index].size(); ++other_col_index) {
        if (grid[row_index][other_col_index]) {
          auto dist = other_col_index - col_index;
          if (row_index + dist < grid.size() && grid[row_index + dist][col_index] && grid[row_index + dist][other_col_index]) {
            ++total;
          }
        }
      }
    }
  }
  std::println("{}", total);
}
