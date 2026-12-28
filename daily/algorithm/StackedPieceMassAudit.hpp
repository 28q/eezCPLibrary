// https://28q.github.io/eezCPLibrary/daily/algorithm/StackedPieceMassAudit.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StackedPieceMassAudit.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct StackedMassItem {
  int parent = -2, lo = 0, hi = 0;
  std::int64_t mass = 0, twice_moment = 0;
  bool stable = false;
};
struct StackedMassReport {
  bool stable;
  std::vector<StackedMassItem> pieces;
};
inline StackedMassReport stacked_piece_mass_audit(const Bits &b) {
  auto [h, w] = detail::shape(b);
  std::vector<int> id(h * w, -1);
  StackedMassReport z{true, {}};
  for (int p = 0; p < h * w; ++p) {
    if (id[p] < 0 && b[p / w][p % w] != '.') {
      int k = z.pieces.size();
      auto &t = z.pieces.emplace_back();
      t.lo = w;
      std::vector<int> q{p};
      id[p] = k;
      for (std::size_t j = 0; j < q.size(); ++j) {
        int r = q[j] / w, c = q[j] % w;
        ++t.mass;
        t.twice_moment += 2LL * c + 1;
        for (int d = 0; d < 4; ++d) {
          int u = r + detail::dr[d], v = c + detail::dc[d];
          if (u >= 0 && u < h && v >= 0 && v < w && id[u * w + v] < 0 && b[u][v] == b[r][c]) {
            id[u * w + v] = k;
            q.push_back(u * w + v);
          }
        }
      }
    }
  }
  for (int p = 0; p < h * w; ++p) {
    int k = id[p];
    if (k < 0) {
      continue;
    }
    int par = p / w + 1 == h ? -1 : id[p + w];
    if (par == k || (p / w + 1 < h && par < 0)) {
      continue;
    }
    auto &t = z.pieces[k];
    if (t.parent != -2 && t.parent != par) {
      throw std::invalid_argument("multiple supports");
    }
    t.parent = par;
    t.lo = std::min(t.lo, p % w);
    t.hi = std::max(t.hi, p % w + 1);
  }
  std::vector<int> degree(z.pieces.size()), q;
  int roots = 0;
  for (auto &t : z.pieces) {
    if (t.parent == -2) {
      throw std::invalid_argument("floating");
    }
    if (t.parent < 0) {
      ++roots;
    } else {
      ++degree[t.parent];
    }
  }
  if (!degree.empty() && roots != 1) {
    throw std::invalid_argument("support tree");
  }
  for (int i = 0; i < int(degree.size()); ++i) {
    if (!degree[i]) {
      q.push_back(i);
    }
  }
  for (std::size_t i = 0; i < q.size(); ++i) {
    auto &t = z.pieces[q[i]];
    t.stable = 2LL * t.lo * t.mass < t.twice_moment && t.twice_moment < 2LL * t.hi * t.mass;
    z.stable &= t.stable;
    if (t.parent >= 0) {
      auto &v = z.pieces[t.parent];
      v.mass += t.mass;
      v.twice_moment += t.twice_moment;
      if (!--degree[t.parent]) {
        q.push_back(t.parent);
      }
    }
  }
  if (q.size() != degree.size()) {
    throw std::invalid_argument("cycle");
  }
  return z;
}
} // namespace eez::daily::board
