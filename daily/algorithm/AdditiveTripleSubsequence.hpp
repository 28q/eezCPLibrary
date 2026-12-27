// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdditiveTripleSubsequence.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdditiveTripleSubsequence.hpp.html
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
inline std::vector<int> additive_triple_subsequence(const std::vector<int> &a) {
  using I = std::int64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  std::vector<std::map<I, std::pair<int, int>>> best(n);
  std::vector<std::vector<int>> par(n);
  for (int i = 0; i < n; ++i) {
    par[i].assign(i, -1);
  }
  int mx = 2, last = -1, before = -1;
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < i; ++j) {
      int len = 2;
      auto it = best[j].find(I(a[i]) - a[j]);
      if (it != best[j].end()) {
        len = it->second.first + 1;
        par[i][j] = it->second.second;
      }
      auto [p, fresh] = best[i].emplace(a[j], std::pair{len, j});
      if (!fresh && len > p->second.first) {
        p->second = {len, j};
      }
      if (len > mx) {
        mx = len;
        last = i;
        before = j;
      }
    }
  }
  if (last < 0) {
    return {};
  }
  std::vector<int> out{last, before};
  while (par[last][before] >= 0) {
    int p = par[last][before];
    out.push_back(p);
    last = before;
    before = p;
  }
  std::reverse(out.begin(), out.end());
  return out;
}
} // namespace eez::daily
