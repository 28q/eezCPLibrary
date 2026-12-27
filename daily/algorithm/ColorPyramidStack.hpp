// https://28q.github.io/eezCPLibrary/daily/algorithm/ColorPyramidStack.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColorPyramidStack.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <unordered_set>
namespace eez::daily::board {
inline std::optional<std::vector<std::string>>
color_pyramid_stack(const std::string &bottom, const std::vector<std::string> &allowed) {
  if (bottom.empty() || bottom.size() > 6) {
    throw std::invalid_argument("pyramid base");
  }
  auto ix = [](char c) {
    if (c < 'A' || c > 'F') {
      throw std::invalid_argument("pyramid color");
    }
    return c - 'A';
  };
  for (char c : bottom) {
    ix(c);
  }
  int rules[6][6]{};
  for (const auto &s : allowed) {
    if (s.size() != 3) {
      throw std::invalid_argument("pyramid tile");
    }
    rules[ix(s[0])][ix(s[1])] |= 1 << ix(s[2]);
  }
  std::unordered_set<std::string> failed;
  std::vector<std::string> result;
  auto dfs = [&](auto &&self, const std::string &cur) -> bool {
    if (failed.count(cur)) {
      return false;
    }
    if (cur.size() == 1) {
      result.push_back(cur);
      return true;
    }
    std::string row(cur.size() - 1, 'A');
    auto extend = [&](auto &&more, std::size_t i) -> bool {
      if (i == row.size()) {
        return self(self, row);
      }
      int mask = rules[ix(cur[i])][ix(cur[i + 1])];
      for (int t = 0; t < 6; ++t) {
        if (mask >> t & 1) {
          row[i] = char('A' + t);
          if (more(more, i + 1)) {
            return true;
          }
        }
      }
      return false;
    };
    if (extend(extend, 0)) {
      result.push_back(cur);
      return true;
    }
    failed.insert(cur);
    return false;
  };
  if (!dfs(dfs, bottom)) {
    return {};
  }
  std::reverse(result.begin(), result.end());
  return result;
}
} // namespace eez::daily::board
