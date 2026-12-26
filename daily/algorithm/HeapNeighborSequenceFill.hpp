// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HeapNeighborSequenceFill.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HeapNeighborSequenceFill.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<int>> heap_neighbor_sequence_fill(const std::vector<int> &a,
                                                                   int cap) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (cap < 1) {
    throw std::invalid_argument("invalid cap");
  }
  for (int v : a) {
    if (v < 0 || v > cap) {
      throw std::invalid_argument("invalid fixed value");
    }
  }
  if (a.empty()) {
    return a;
  }
  if (cap == 1) {
    if (a.size() > 1) {
      return std::nullopt;
    }
    return std::vector<int>{1};
  }
  auto near = [](int x) { return x == 1 ? 2 : x / 2; };
  std::vector<int> out = a;
  int n = (int)a.size(), first = 0;
  while (first < n && !a[first]) {
    ++first;
  }
  if (first == n) {
    out[0] = 1;
    first = 0;
  }
  for (int i = first - 1; i >= 0; --i) {
    out[i] = near(out[i + 1]);
  }
  int prev = first;
  for (int i = first + 1; i < n; ++i) {
    if (a[i]) {
      std::vector<int> up, down;
      int x = out[prev], y = a[i];
      while (x != y) {
        if (x > y) {
          up.push_back(x);
          x /= 2;
        } else {
          down.push_back(y);
          y /= 2;
        }
      }
      up.push_back(x);
      up.insert(up.end(), down.rbegin(), down.rend());
      int dist = (int)up.size() - 1, extra = i - prev - dist;
      if (extra < 0 || extra % 2) {
        return std::nullopt;
      }
      for (int t = 1; t <= extra; ++t) {
        out[prev + t] = (t & 1) ? near(out[prev]) : out[prev];
      }
      for (int t = 1; t <= dist; ++t) {
        out[prev + extra + t] = up[t];
      }
      prev = i;
    }
  }
  for (int i = prev + 1; i < n; ++i) {
    out[i] = near(out[i - 1]);
  }
  return out;
}
} // namespace eez::daily
