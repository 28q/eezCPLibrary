#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentSumPalindromeMerges.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentSumPalindromeMerges.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct PalindromeSumPlan {
  int merges;
  std::vector<int> ends;
};
inline PalindromeSumPlan adjacent_sum_palindrome_merges(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  for (int x : a) {
    if (x <= 0) {
      throw std::invalid_argument("positive values required");
    }
  }
  int n = static_cast<int>(a.size()), i = 0, j = n;
  std::vector<int> head, tail;
  while (i < j) {
    if (i + 1 == j) {
      head.push_back(j);
      break;
    }
    int l = i + 1, r = j - 1;
    std::int64_t left = a[i], right = a[j - 1];
    while (l < r && left != right) {
      if (left < right) {
        left += a[l++];
      } else {
        right += a[--r];
      }
    }
    if (left != right) {
      head.push_back(j);
      break;
    }
    head.push_back(l);
    tail.push_back(j);
    i = l;
    j = r;
  }
  head.insert(head.end(), tail.rbegin(), tail.rend());
  return {n - static_cast<int>(head.size()), head};
}
} // namespace eez::daily
