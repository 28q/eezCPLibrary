// https://28q.github.io/eezCPLibrary/daily/algorithm/DihedralStarClusters.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DihedralStarClusters.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline Matrix dihedral_star_clusters(const Bits &a) {
  auto [h, w] = detail::bits(a);
  int n = h * w, next = 0;
  std::map<std::vector<std::pair<int, int>>, int> ids;
  Matrix out(h, std::vector<std::int32_t>(w));
  for (int s = 0; s < n; ++s) {
    if (a[s / w][s % w] == '0' || out[s / w][s % w]) {
      continue;
    }
    std::vector<int> cells{s};
    out[s / w][s % w] = -1;
    for (std::size_t j = 0; j < cells.size(); ++j) {
      int p = cells[j];
      for (int y = -1; y <= 1; ++y) {
        for (int x = -1; x <= 1; ++x) {
          int r = p / w + y, c = p % w + x;
          if (r >= 0 && r < h && c >= 0 && c < w && a[r][c] == '1' && !out[r][c]) {
            out[r][c] = -1;
            cells.push_back(r * w + c);
          }
        }
      }
    }
    std::vector<std::pair<int, int>> key;
    for (int op = 0; op < 8; ++op) {
      std::vector<std::pair<int, int>> v;
      int loR = std::numeric_limits<int>::max(), loC = loR;
      for (int p : cells) {
        int r = p / w, c = p % w;
        if (op & 1) {
          std::swap(r, c);
        }
        if (op & 2) {
          r = -r;
        }
        if (op & 4) {
          c = -c;
        }
        loR = std::min(loR, r);
        loC = std::min(loC, c);
        v.emplace_back(r, c);
      }
      for (auto &[r, c] : v) {
        r -= loR;
        c -= loC;
      }
      std::sort(v.begin(), v.end());
      if (key.empty() || v < key) {
        key = std::move(v);
      }
    }
    auto [it, inserted] = ids.try_emplace(std::move(key), next + 1);
    if (inserted) {
      ++next;
    }
    for (int p : cells) {
      out[p / w][p % w] = it->second;
    }
  }
  return out;
}
} // namespace eez::daily::board
