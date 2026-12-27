// https://28q.github.io/eezCPLibrary/daily/algorithm/OneClickMineLayout.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneClickMineLayout.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<Bits> one_click_mine_layout(int h, int w, int mines) {
  if (h < 1 || w < 1 || std::int64_t(h) * w > 10000000 || mines < 0 || mines >= h * w) {
    throw std::invalid_argument("mine dimensions");
  }
  bool flip = h > w;
  int H = std::min(h, w), W = std::max(h, w), k = H * W - mines;
  Bits out(h, std::string(w, '*'));
  auto put = [&](int r, int c) { out[flip ? c : r][flip ? r : c] = '.'; };
  if (k == 1) {
    put(0, 0);
  } else if (H == 1) {
    for (int c = 0; c < k; ++c) {
      put(0, c);
    }
  } else {
    bool ok = false;
    for (int a = 2; a <= W && !ok; ++a) {
      int rest = k - 2 * a;
      if (rest < 0) {
        break;
      }
      int rows = (rest + a - 1) / a;
      if (rows > H - 2 || 2 * rows > rest) {
        continue;
      }
      ok = true;
      for (int c = 0; c < a; ++c) {
        put(0, c);
        put(1, c);
      }
      for (int r = 0; r < rows; ++r) {
        int length = std::min(a, rest - 2 * (rows - r - 1));
        rest -= length;
        for (int c = 0; c < length; ++c) {
          put(2 + r, c);
        }
      }
    }
    if (!ok) {
      return {};
    }
  }
  out[0][0] = 'c';
  return out;
}
} // namespace eez::daily::board
