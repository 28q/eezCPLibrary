// https://28q.github.io/eezCPLibrary/daily/algorithm/HexDiameterSubsetCount.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HexDiameterSubsetCount.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <set>
#include <numeric>
namespace eez::daily::board {
inline std::uint32_t hex_diameter_subset_count(const std::vector<std::pair<int, int>> &a,
                                               std::int64_t d, std::uint32_t mod) {
  using I = std::int64_t;
  using U = std::uint64_t;
  if (d < 0 || !mod) {
    throw std::invalid_argument("diameter or modulus");
  }
  if (a.size() > 2000) {
    throw std::length_error("point count");
  }
  int n = a.size();
  if (std::set<std::pair<int, int>>(a.begin(), a.end()).size() != a.size()) {
    throw std::invalid_argument("duplicate point");
  }
  std::vector<int> ord(n);
  std::iota(ord.begin(), ord.end(), 0);
  auto z = [&](int i) { return I(a[i].first) - a[i].second; };
  std::sort(ord.begin(), ord.end(),
            [&](int i, int j) { return std::pair{z(i), i} < std::pair{z(j), j}; });
  std::vector<std::uint32_t> pw(n + 1);
  pw[0] = 1 % mod;
  for (int i = 0; i < n; ++i) {
    pw[i + 1] = 2ULL * pw[i] % mod;
  }
  U ans = 0;
  std::vector<int> q;
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      q.clear();
      int pi = -1, pj = -1;
      for (int k : ord) {
        I x = I(a[k].first) - a[i].first, y = I(a[k].second) - a[j].second;
        if (x < 0 || x > d || y < 0 || y > d || (!x && k < i) || (!y && k < j)) {
          continue;
        }
        if (k == i) {
          pi = q.size();
        }
        if (k == j) {
          pj = q.size();
        }
        q.push_back(k);
      }
      if (pi < 0 || pj < 0) {
        continue;
      }
      int right = 0;
      for (int l = 0; l <= std::min(pi, pj); ++l) {
        while (right < int(q.size()) && z(q[right]) - z(q[l]) <= d) {
          ++right;
        }
        if (right <= std::max(pi, pj)) {
          continue;
        }
        int must = 1 + (i != j) + (q[l] != i && q[l] != j);
        ans = (ans + pw[right - l - must]) % mod;
      }
    }
  }
  return ans;
}
} // namespace eez::daily::board
