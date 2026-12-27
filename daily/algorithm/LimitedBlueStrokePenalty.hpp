#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedBlueStrokePenalty.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedBlueStrokePenalty.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct BlueStrokePlan {
  int penalty;
  std::vector<std::pair<int, int>> strokes;
};
inline BlueStrokePlan limited_blue_stroke_penalty(const std::vector<int> &a,
                                                  const std::vector<int> &penalty, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.size() != penalty.size() || k < 0) {
    throw std::invalid_argument("invalid costs or stroke count");
  }
  int high = 0;
  for (int i = 0; i < (int)a.size(); ++i) {
    if ((a[i] != 0 && a[i] != 1) || penalty[i] < 0) {
      throw std::invalid_argument("invalid color or penalty");
    }
    high = std::max(high, penalty[i]);
  }
  auto scan = [&](int t, std::vector<std::pair<int, int>> *out) {
    int count = 0, l = -1, r = -1;
    for (int i = 0; i <= (int)a.size(); ++i) {
      if (i == (int)a.size() || (!a[i] && penalty[i] > t)) {
        if (l >= 0) {
          ++count;
          if (out) {
            out->emplace_back(l, r + 1);
          }
          l = -1;
        }
      } else if (a[i] && penalty[i] > t) {
        if (l < 0) {
          l = i;
        }
        r = i;
      }
    }
    return count;
  };
  int low = 0;
  while (low < high) {
    int mid = low + (high - low) / 2;
    if (scan(mid, nullptr) <= k) {
      high = mid;
    } else {
      low = mid + 1;
    }
  }
  BlueStrokePlan z{low, {}};
  scan(low, &z.strokes);
  return z;
}
} // namespace eez::daily
