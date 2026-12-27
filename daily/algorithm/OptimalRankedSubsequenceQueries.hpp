#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptimalRankedSubsequenceQueries.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OptimalRankedSubsequenceQueries.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::pair<int, int>>
optimal_ranked_subsequence_queries(const std::vector<int> &a,
                                   const std::vector<std::pair<int, int>> &qs) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (qs.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many queries");
  }
  int n = (int)a.size();
  std::vector<int> ix(n);
  std::iota(ix.begin(), ix.end(), 0);
  std::sort(ix.begin(), ix.end(), [&](int i, int j) { return a[i] != a[j] ? a[i] > a[j] : i < j; });
  std::vector<std::tuple<int, int, int>> queries;
  for (int i = 0; i < (int)qs.size(); ++i) {
    auto [k, p] = qs[i];
    if (k < 1 || k > n || p < 0 || p >= k) {
      throw std::invalid_argument("invalid rank query");
    }
    queries.emplace_back(k, p, i);
  }
  std::sort(queries.begin(), queries.end());
  std::vector<int> fen(n + 1);
  std::vector<std::pair<int, int>> out(qs.size());
  int have = 0, step = 1;
  while (step <= n / 2) {
    step *= 2;
  }
  for (auto [k, rank, id] : queries) {
    while (have < k) {
      int pos = ix[have++];
      for (int i = pos + 1; i <= n; i += i & -i) {
        ++fen[i];
      }
    }
    int point = 0;
    for (int d = step; d; d /= 2) {
      if (point + d <= n && fen[point + d] <= rank) {
        rank -= fen[point + d];
        point += d;
      }
    }
    out[id] = {point, a[point]};
  }
  return out;
}
} // namespace eez::daily
