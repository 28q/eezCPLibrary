// https://28q.github.io/eezCPLibrary/daily/algorithm/DiceSilhouettePips.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiceSilhouettePips.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct DiceSilhouette {
  int cells = 0, pips = 0;
};
inline std::vector<DiceSilhouette> dice_silhouette_pips(const Bits &a) {
  auto [h, w] = detail::shape(a);
  std::vector<int> id(h * w, -1);
  for (auto &r : a) {
    for (char x : r) {
      if (x != '.' && x != '*' && x != 'X') {
        throw std::invalid_argument("image");
      }
    }
  }
  std::vector<DiceSilhouette> out;
  for (int round = 0; round < 2; ++round) {
    std::vector<bool> seen(h * w);
    auto eligible = [&](int p) { return round ? a[p / w][p % w] == 'X' : a[p / w][p % w] != '.'; };
    for (int s = 0; s < h * w; ++s) {
      if (!seen[s] && eligible(s)) {
        int k;
        if (round) {
          k = id[s];
          ++out[k].pips;
        } else {
          k = out.size();
          out.emplace_back();
        }
        std::vector<int> q{s};
        seen[s] = true;
        for (std::size_t i = 0; i < q.size(); ++i) {
          int p = q[i];
          if (!round) {
            ++out[k].cells;
            id[p] = k;
          }
          for (int d = 0; d < 4; ++d) {
            int r = p / w + detail::dr[d], c = p % w + detail::dc[d];
            if (r >= 0 && r < h && c >= 0 && c < w && !seen[r * w + c] && eligible(r * w + c)) {
              seen[r * w + c] = true;
              q.push_back(r * w + c);
            }
          }
        }
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
