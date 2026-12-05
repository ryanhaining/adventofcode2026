#include <iostream>
#include <print>
#include <sstream>

namespace {
std::size_t min_len(const std::string &line) {
  for (std::size_t width = 1; width < line.size(); ++width) {
    bool all_match = true;
    for (std::size_t offset = 0; offset < width; ++offset) {
      char to_match{};
      for (std::size_t pos = offset; pos < line.size(); pos += width) {
        auto current = line[pos];
        if (!to_match && current != '?') {
          to_match = current;
        }
        if (current != '?' && current != to_match) {
          all_match = false;
          break;
        }
      }
      if (!all_match) {
        break;
      }
    }
    if (all_match) {
      return width;
    }
  }
  return line.size();
}
} // namespace

int main() {
  std::ostringstream ss{};
  std::string line{};
  while (std::getline(std::cin, line)) {
    ss << line;
  }
  std::println("{}", min_len(ss.str()));
}
