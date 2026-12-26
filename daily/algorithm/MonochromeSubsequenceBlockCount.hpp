#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeSubsequenceBlockCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeSubsequenceBlockCount.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct MonochromeBlocksCount {
  int length, ways;
};
inline MonochromeBlocksCount monochrome_subsequence_blocks(const std::vector<int> &a, int k,
                                                           int mod) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k <= 0 || mod <= 0) {
    throw std::invalid_argument("nonpositive block length or modulus");
  }
  using S = MonochromeBlocksCount;
  S done{0, 1 % mod};
  if (k > (int)a.size()) {
    return done;
  }
  if (k == 1) {
    return {(int)a.size(), 1 % mod};
  }
  std::map<int, std::vector<S>> part;
  auto put = [&](S &x, S y) {
    if (y.length < 0) {
      return;
    }
    if (y.length > x.length) {
      x = y;
    } else if (y.length == x.length) {
      x.ways = (int)((std::int64_t(x.ways) + y.ways) % mod);
    }
  };
  for (int c : a) {
    auto &tab = part[c];
    S start = done;
    int old = (int)tab.size();
    if (old == k - 1) {
      auto closed = tab.back();
      if (closed.length >= 0) {
        ++closed.length;
        put(done, closed);
      }
    } else {
      tab.push_back({-1, 0});
    }
    for (int j = (int)tab.size() - 1; j >= 1; --j) {
      auto prev = tab[j - 1];
      if (prev.length >= 0) {
        ++prev.length;
        put(tab[j], prev);
      }
    }
    ++start.length;
    put(tab[0], start);
  }
  return done;
}
} // namespace eez::daily
