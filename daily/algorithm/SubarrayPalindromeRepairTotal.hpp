#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayPalindromeRepairTotal.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayPalindromeRepairTotal.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t subarray_palindrome_repair_total(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.size() > 3000000) {
    throw std::length_error("answer bound exceeded");
  }
  int n = static_cast<int>(a.size());
  std::map<int, std::vector<int>> pos;
  std::int64_t total = 0;
  for (int j = 0; j < n; ++j) {
    auto k = std::int64_t(std::min(j, n - j));
    total += k * (k + 1) / 2 + (j - k) * (n - j);
    pos[a[j]].push_back(j);
  }
  for (const auto &e : pos) {
    const auto &v = e.second;
    int q = static_cast<int>(v.size());
    std::vector<std::int64_t> pref(q + 1);
    for (int i = 0; i < q; ++i) {
      pref[i + 1] = pref[i] + v[i] + 1;
    }
    for (int i = 0; i < static_cast<int>(v.size()); ++i) {
      int room = n - v[i];
      while (q > 0 && v[q - 1] + 1 > room) {
        --q;
      }
      int t = std::min(i, q);
      total -= pref[t] + std::int64_t(i - t) * room;
    }
  }
  return total;
}
} // namespace eez::daily
