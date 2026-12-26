// https://28q.github.io/eezCPLibrary/daily/algorithm/ColoredHopscotchPaths.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColoredHopscotchPaths.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::uint32_t colored_hopscotch_paths(const Matrix &a, std::uint32_t mod) {
  auto [h, w] = detail::shape(a);
  if (!mod) {
    throw std::invalid_argument("zero modulus");
  }
  if (!h || !w) {
    return 0;
  }
  using U = std::uint32_t;
  using W = std::uint64_t;
  struct Fen {
    std::vector<U> t;
    explicit Fen(int n = 0) : t(n + 1) {}
    U sum(int i, U p) const {
      W v = 0;
      for (; i > 0; i -= i & -i) {
        v += t[i];
      }
      return v % p;
    }
    void add(int i, U v, U p) {
      for (std::size_t j = static_cast<std::size_t>(i) + 1; j < t.size(); j += j & -j) {
        t[j] = (W(t[j]) + v) % p;
      }
    }
  };
  std::map<int, std::vector<int>> cols;
  for (auto &row : a) {
    for (int c = 0; c < w; ++c) {
      cols[row[c]].push_back(c);
    }
  }
  std::map<int, Fen> trees;
  for (auto &[k, v] : cols) {
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
    trees.try_emplace(k, v.size());
  }
  Fen all(w);
  std::vector<U> row(w);
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      int k = a[r][c];
      auto &v = cols[k];
      int j = std::lower_bound(v.begin(), v.end(), c) - v.begin();
      row[c] = r == 0 && c == 0 ? 1 % mod : (W(all.sum(c, mod)) + mod - trees[k].sum(j, mod)) % mod;
    }
    for (int c = 0; c < w; ++c) {
      int k = a[r][c];
      auto &v = cols[k];
      all.add(c, row[c], mod);
      trees[k].add(std::lower_bound(v.begin(), v.end(), c) - v.begin(), row[c], mod);
    }
  }
  return row.back();
}
} // namespace eez::daily::board
