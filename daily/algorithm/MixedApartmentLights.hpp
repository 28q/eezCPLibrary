// https://28q.github.io/eezCPLibrary/daily/algorithm/MixedApartmentLights.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MixedApartmentLights.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::pair<int, int> mixed_apartment_lights(const Bits &g, int k) {
  auto [h, w] = detail::bits(g);
  (void)h;
  if (k < 0 || k > w / 4) {
    throw std::invalid_argument("pair quota");
  }
  int lo = 0, hi = 0;
  for (const auto &s : g) {
    int ones = static_cast<int>(std::count(s.begin(), s.end(), '1'));
    auto take = [&](bool lit) {
      int got = 0;
      for (int j = 0; j + 1 < w && got < k;) {
        if ((s[j] == '1' && s[j + 1] == '1') == lit) {
          ++got;
          j += 2;
        } else {
          ++j;
        }
      }
      return got;
    };
    lo += ones - take(true);
    hi += ones - (k - take(false));
  }
  return {lo, hi};
}
} // namespace eez::daily::board
