// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiveCardTripleHarvest.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FiveCardTripleHarvest.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {
inline int five_card_triple_harvest(const std::vector<int> &cards) {
  if (cards.size() < 3 || cards.size() % 3) {
    throw std::invalid_argument("positive multiple of 3 cards required");
  }
  if (cards.size() > 60000) {
    throw std::length_error("too many cards");
  }
  auto labels = cards;
  std::sort(labels.begin(), labels.end());
  labels.erase(std::unique(labels.begin(), labels.end()), labels.end());
  int d = int(labels.size());
  if (d > 3000) {
    throw std::length_error("too many labels for pair table");
  }
  std::vector<int> a;
  for (int v : cards) {
    a.push_back(int(std::lower_bound(labels.begin(), labels.end(), v) - labels.begin()));
  }
  constexpr int bad = -1000000000;
  std::vector<std::vector<int>> dp(d, std::vector<int>(d, bad));
  std::vector<int> row(d, bad);
  int offset = 0, global = 0;
  auto put = [&](int x, int y, int value) {
    dp[x][y] = dp[y][x] = std::max(dp[x][y], value);
    row[x] = std::max(row[x], value);
    row[y] = std::max(row[y], value);
    global = std::max(global, value);
  };
  put(a[0], a[1], 0);
  for (int j = 2; j + 3 <= int(a.size()) - 1; j += 3) {
    std::array<int, 3> t{a[j], a[j + 1], a[j + 2]};
    int extra = (t[0] == t[1] && t[1] == t[2]);
    std::vector<std::tuple<int, int, int>> moves;
    for (int p = 0; p < 3; ++p) {
      int b = t[(p + 1) % 3], c = t[(p + 2) % 3];
      moves.emplace_back(b, c, std::max(global, dp[t[p]][t[p]] + 1) - extra);
      for (int x = 0; x < d; ++x) {
        moves.emplace_back(x, t[p], std::max(row[x], b == c ? dp[x][b] + 1 : bad) - extra);
      }
    }
    offset += extra;
    for (auto [x, y, v] : moves) {
      put(x, y, v);
    }
  }
  int w = a.back();
  return offset + std::max(global, dp[w][w] + 1);
}
} // namespace eez::daily
