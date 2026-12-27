// https://28q.github.io/eezCPLibrary/daily/algorithm/RoundedDiskRasterGap.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundedDiskRasterGap.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t rounded_disk_raster_gap(int R) {
  if (R < 0 || R > 100000) {
    throw std::invalid_argument("radius");
  }
  using I = std::int64_t;
  I bound = I(R) * R + R, correct = 0;
  int y = R;
  for (int x = 0; x <= R; ++x) {
    while (I(x) * x + I(y) * y > bound) {
      --y;
    }
    correct += (x ? 2 : 1) * (2LL * y + 1);
  }
  I wrong = 1;
  int k = 0;
  for (int r = 1; r <= R; ++r) {
    auto four = [&](int x) { return 4 * (I(r) * r - I(x) * x); };
    while (k + 1 <= r && four(k + 1) > (2LL * k + 1) * (2LL * k + 1)) {
      ++k;
    }
    bool diagonal = k > 0 && four(k) < (2LL * k + 1) * (2LL * k + 1);
    wrong += 4 + 8LL * k - (diagonal ? 4 : 0);
  }
  return correct - wrong;
}
} // namespace eez::daily::board
