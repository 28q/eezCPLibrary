// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingResidueSumSubsequence.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingResidueSumSubsequence.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ResidueSumSubsequence {
  int residue;
  std::vector<int> indices;
};
inline ResidueSumSubsequence alternating_residue_sum_subsequence(const std::vector<int> &a,
                                                                 int mod) {
  if (mod <= 0) {
    throw std::invalid_argument("positive modulus required");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.empty()) {
    return {0, {}};
  }
  auto norm = [&](int v) {
    int r = v % mod;
    return r < 0 ? r + mod : r;
  };
  std::vector<int> vals;
  for (int x : a) {
    vals.push_back(norm(x));
  }
  auto un = vals;
  std::sort(un.begin(), un.end());
  un.erase(std::unique(un.begin(), un.end()), un.end());
  int d = int(un.size());
  std::vector<std::vector<int>> dp(d, std::vector<int>(d));
  int best = 0, aa = 0, bb = 0;
  for (int r : vals) {
    int x = int(std::lower_bound(un.begin(), un.end(), r) - un.begin());
    for (int y = 0; y < d; ++y) {
      int value = dp[y][x] + 1;
      dp[x][y] = std::max(dp[x][y], value);
      if (dp[x][y] > best) {
        best = dp[x][y];
        aa = x;
        bb = y;
      }
    }
  }
  ResidueSumSubsequence res{int((std::int64_t(un[aa]) + un[bb]) % mod), {}};
  int last = -1;
  for (int i = 0; i < int(vals.size()); ++i) {
    int v = vals[i];
    if ((v == un[aa] || v == un[bb]) && (aa == bb || v != last)) {
      res.indices.push_back(i);
      last = v;
    }
  }
  return res;
}
} // namespace eez::daily
