// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleToggleComponentProfile.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleToggleComponentProfile.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
#include "../graph/BlockCutForest.hpp"
namespace eez::daily::board {
inline std::pair<int, Matrix> single_toggle_component_profile(const Bits &a) {
  auto [h, w] = detail::bits(a);
  int n = h * w;
  std::vector<int> id(n, -1), comp(n, -1);
  std::vector<std::pair<int, int>> edges;
  int K = 0;
  for (int i = 0; i < n; ++i) {
    if (a[i / w][i % w] == '1') {
      id[i] = K++;
      if (i >= w && id[i - w] >= 0) {
        edges.emplace_back(id[i], id[i - w]);
      }
      if (i % w && id[i - 1] >= 0) {
        edges.emplace_back(id[i], id[i - 1]);
      }
    }
  }
  eez::daily::BlockCutForest cut(K, edges);
  int base = cut.components();
  for (int i = 0; i < n; ++i) {
    if (id[i] >= 0 && comp[i] < 0) {
      comp[i] = i;
      std::vector<int> q{i};
      for (std::size_t j = 0; j < q.size(); ++j) {
        for (int k = 0; k < 4; ++k) {
          int r = q[j] / w + detail::dr[k], c = q[j] % w + detail::dc[k];
          if (r >= 0 && r < h && c >= 0 && c < w && id[r * w + c] >= 0 && comp[r * w + c] < 0) {
            comp[r * w + c] = i;
            q.push_back(r * w + c);
          }
        }
      }
    }
  }
  Matrix out(h, std::vector<std::int32_t>(w));
  for (int i = 0; i < n; ++i) {
    if (id[i] >= 0) {
      out[i / w][i % w] = cut.components_without(id[i]);
    } else {
      std::array<int, 4> ids{};
      int d = 0;
      for (int k = 0; k < 4; ++k) {
        int r = i / w + detail::dr[k], c = i % w + detail::dc[k];
        if (r >= 0 && r < h && c >= 0 && c < w && comp[r * w + c] >= 0 &&
            std::find(ids.begin(), ids.begin() + d, comp[r * w + c]) == ids.begin() + d) {
          ids[d++] = comp[r * w + c];
        }
      }
      out[i / w][i % w] = base + 1 - d;
    }
  }
  return {base, std::move(out)};
}
} // namespace eez::daily::board
