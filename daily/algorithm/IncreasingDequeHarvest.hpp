#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingDequeHarvest.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingDequeHarvest.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace eez::daily {
inline std::string increasing_deque_harvest(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int l = 0, r = (int)a.size() - 1;
  std::int64_t prev = std::numeric_limits<std::int64_t>::min();
  std::string answer;
  while (l <= r) {
    bool L = a[l] > prev, R = a[r] > prev;
    if (!L && !R) {
      break;
    }
    if (L && R && a[l] == a[r]) {
      int x = l + 1, y = r - 1;
      while (x <= r && a[x] > a[x - 1]) {
        ++x;
      }
      while (y >= l && a[y] > a[y + 1]) {
        --y;
      }
      if (x - l >= r - y) {
        answer.append(x - l, 'L');
      } else {
        answer.append(r - y, 'R');
      }
      break;
    }
    if (L && (!R || a[l] < a[r])) {
      prev = a[l++];
      answer += 'L';
    } else {
      prev = a[r--];
      answer += 'R';
    }
  }
  return answer;
}
} // namespace eez::daily
