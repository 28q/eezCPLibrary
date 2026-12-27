// https://28q.github.io/eezCPLibrary/daily/algorithm/DualScanPatternCoverage.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DualScanPatternCoverage.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct DualScanHits {
  int count;
  Bits cells;
};
inline DualScanHits dual_scan_pattern_coverage(const std::vector<std::string> &a,
                                               const std::string &word) {
  auto [h, w] = detail::shape(a);
  if (word.empty()) {
    throw std::invalid_argument("empty word");
  }
  int n = h * w;
  DualScanHits out{0, Bits(h, std::string(w, '0'))};
  if (word.size() > std::size_t(n)) {
    return out;
  }
  int m = word.size();
  std::vector<int> pi(m);
  for (int i = 1, j = 0; i < m; ++i) {
    while (j && word[i] != word[j]) {
      j = pi[j - 1];
    }
    if (word[i] == word[j]) {
      ++j;
    }
    pi[i] = j;
  }
  for (int dir = 0; dir < 2; ++dir) {
    std::vector<int> diff(n + 1);
    for (int t = 0, j = 0; t < n; ++t) {
      char ch = dir ? a[t % h][t / h] : a[t / w][t % w];
      while (j && word[j] != ch) {
        j = pi[j - 1];
      }
      if (word[j] == ch) {
        ++j;
      }
      if (j == m) {
        ++diff[t - m + 1];
        --diff[t + 1];
        j = pi[j - 1];
      }
    }
    for (int t = 0, v = 0; t < n; ++t) {
      v += diff[t];
      int r = dir ? t % h : t / w, c = dir ? t / h : t % w;
      if (!dir) {
        out.cells[r][c] = v ? '1' : '0';
      } else {
        out.cells[r][c] = (v && out.cells[r][c] == '1') ? '1' : '0';
        out.count += out.cells[r][c] == '1';
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
