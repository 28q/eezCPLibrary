// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactPatchClassGrid.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactPatchClassGrid.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::pair<int, Matrix> exact_patch_class_grid(const Bits &a, int ph, int pw) {
  auto [h, w] = detail::shape(a);
  if (ph < 1 || pw < 1) {
    throw std::invalid_argument("window");
  }
  if (ph > h || pw > w) {
    return {0, {}};
  }
  Matrix id(h, std::vector<std::int32_t>(w));
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      id[r][c] = static_cast<unsigned char>(a[r][c]);
    }
  }
  auto combine = [&](bool vertical, int gap) {
    int H = id.size() - (vertical ? gap : 0), W = id[0].size() - (vertical ? 0 : gap);
    Matrix next(H, std::vector<std::int32_t>(W));
    std::map<std::pair<int, int>, int> classes;
    for (int r = 0; r < H; ++r) {
      for (int c = 0; c < W; ++c) {
        auto p = std::pair{id[r][c], id[r + (vertical ? gap : 0)][c + (vertical ? 0 : gap)]};
        auto [it, ins] = classes.try_emplace(p, static_cast<int>(classes.size()));
        (void)ins;
        next[r][c] = it->second;
      }
    }
    id.swap(next);
  };
  for (bool vertical : {false, true}) {
    int size = vertical ? ph : pw, step = 1;
    while (step <= size / 2) {
      combine(vertical, step);
      step *= 2;
    }
    if (step < size) {
      combine(vertical, size - step);
    }
  }
  std::map<int, int> final;
  for (auto &row : id) {
    for (auto &i : row) {
      auto [it, ok] = final.try_emplace(i, static_cast<int>(final.size()));
      (void)ok;
      i = it->second;
    }
  }
  return {int(final.size()), std::move(id)};
}
} // namespace eez::daily::board
