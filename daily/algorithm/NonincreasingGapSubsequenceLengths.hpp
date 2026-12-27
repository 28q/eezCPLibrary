// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonincreasingGapSubsequenceLengths.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NonincreasingGapSubsequenceLengths.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> nonincreasing_gap_subsequence_lengths(const std::vector<int> &a) {
  using I = std::int64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  auto v = a;
  std::sort(v.begin(), v.end());
  v.erase(std::unique(v.begin(), v.end()), v.end());
  int d = int(v.size());
  std::vector<std::vector<I>> gaps(d);
  std::vector<std::vector<int>> tree(d);
  for (int i = 0; i < d; ++i) {
    for (int x : v) {
      gaps[i].push_back(std::abs(I(x) - v[i]));
    }
    auto &p = gaps[i];
    std::sort(p.begin(), p.end());
    p.erase(std::unique(p.begin(), p.end()), p.end());
    tree[i].assign(p.size() + 1, 0);
  }
  std::vector<bool> seen(d);
  std::vector<int> answer;
  auto rank = [&](int p, I g) {
    return int(gaps[p].end() - std::lower_bound(gaps[p].begin(), gaps[p].end(), g));
  };
  for (int x : a) {
    int i = int(std::lower_bound(v.begin(), v.end(), x) - v.begin());
    std::vector<int> add(gaps[i].size() + 1);
    int best = 1;
    for (int j = 0; j < d; ++j) {
      if (seen[j]) {
        I g = std::abs(I(x) - v[j]);
        int prev = 1;
        for (int t = rank(j, g); t > 0; t -= t & -t) {
          prev = std::max(prev, tree[j][t]);
        }
        int p = rank(i, g);
        add[p] = std::max(add[p], prev + 1);
        best = std::max(best, prev + 1);
      }
    }
    for (int p = 1; p < int(add.size()); ++p) {
      if (add[p]) {
        for (int t = p; t < int(tree[i].size()); t += t & -t) {
          tree[i][t] = std::max(tree[i][t], add[p]);
        }
      }
    }
    seen[i] = true;
    answer.push_back(best);
  }
  return answer;
}
} // namespace eez::daily
