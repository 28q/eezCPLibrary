// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubleAndUnitDistance.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleAndUnitDistance.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <stdexcept>

namespace eez::daily {
inline std::int64_t double_and_unit_distance(std::int64_t x, std::int64_t y) {
  if (x < 0 || y < 0) {
    throw std::invalid_argument("negative endpoint");
  }
  using U = std::uint64_t;
  U start = x;
  std::map<U, U> memo;
  auto go = [&](auto &&self, U t) -> U {
    if (t <= start) {
      return start - t;
    }
    if (t == 1) {
      return 1;
    }
    auto pos = memo.find(t);
    if (pos != memo.end()) {
      return pos->second;
    }
    U best = t - start;
    if (t % 2 == 0) {
      best = std::min(best, 1 + self(self, t / 2));
    } else {
      best = std::min({best, 2 + self(self, t / 2), 2 + self(self, t / 2 + 1)});
    }
    memo.emplace(t, best);
    return best;
  };
  return std::int64_t(go(go, U(y)));
}
} // namespace eez::daily
