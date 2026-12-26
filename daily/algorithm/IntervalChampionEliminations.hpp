#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalChampionEliminations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalChampionEliminations.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <set>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ChampionRound {
  int left, right, champion;
};
inline std::vector<int> interval_champion_eliminations(int n, const std::vector<ChampionRound> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (n < 0) {
    throw std::invalid_argument("negative count");
  }
  if (n > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("too many positions");
  }
  std::set<int> live;
  for (int i = 0; i < n; ++i) {
    live.emplace_hint(live.end(), i);
  }
  std::vector<int> by(n, -1);
  for (auto [l, r, c] : a) {
    if (l < 0 || r > n || l > c || c >= r || by[c] != -1) {
      throw std::invalid_argument("invalid round or eliminated champion");
    }
    for (auto it = live.lower_bound(l); it != live.end() && *it < r;) {
      if (*it == c) {
        ++it;
      } else {
        by[*it] = c;
        it = live.erase(it);
      }
    }
  }
  return by;
}
} // namespace eez::daily
