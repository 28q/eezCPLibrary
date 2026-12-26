// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LexMaximumMexCut.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LexMaximumMexCut.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct LexMexCut {
  std::vector<int> values, ends;
};
inline LexMexCut lex_maximum_mex_cut(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = (int)a.size(), mex = 0;
  std::vector<int> suffix(n), seen(n + 1, -1);
  for (int i = n - 1; i >= 0; --i) {
    if (a[i] >= 0 && a[i] < n) {
      seen[a[i]] = n;
    }
    while (seen[mex] == n) {
      ++mex;
    }
    suffix[i] = mex;
  }
  std::fill(seen.begin(), seen.end(), -1);
  LexMexCut out;
  for (int l = 0; l < n;) {
    int target = suffix[l], r = l, missing = target;
    do {
      int v = a[r++];
      if (v >= 0 && v < target && seen[v] != l) {
        seen[v] = l;
        --missing;
      }
    } while (missing);
    out.values.push_back(target);
    out.ends.push_back(r);
    l = r;
  }
  return out;
}
} // namespace eez::daily
