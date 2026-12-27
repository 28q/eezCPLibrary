// https://28q.github.io/eezCPLibrary/daily/algorithm/DirectionalMarketLocation.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DirectionalMarketLocation.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct MarketVoter {
  int x, y;
  char direction;
};
struct MarketLocation {
  int x, y, votes;
};
inline MarketLocation directional_market_location(int q, const std::vector<MarketVoter> &a) {
  if (q < 0 || a.size() > static_cast<unsigned>(INT32_MAX)) {
    throw std::invalid_argument("market size");
  }
  using I = std::int64_t;
  std::array<std::map<I, int>, 2> events;
  for (auto &m : events) {
    m[0] = 0;
  }
  for (auto p : a) {
    if (p.x < 0 || p.y < 0 || p.x > q || p.y > q) {
      throw std::invalid_argument("coordinate");
    }
    int axis = (p.direction == 'N' || p.direction == 'S');
    if (!axis && p.direction != 'E' && p.direction != 'W') {
      throw std::invalid_argument("direction");
    }
    I pos = axis ? p.y : p.x, lo = 0, hi = q;
    if (p.direction == 'N' || p.direction == 'E') {
      lo = pos + 1;
    } else {
      hi = pos - 1;
    }
    if (lo <= hi) {
      ++events[axis][lo];
      --events[axis][hi + 1];
    }
  }
  int where[2] = {}, votes = 0;
  for (int d = 0; d < 2; ++d) {
    int cur = 0, best = -1;
    for (auto [x, v] : events[d]) {
      if (x > q) {
        break;
      }
      cur += v;
      if (cur > best) {
        where[d] = int(x);
        best = cur;
      }
    }
    votes += best;
  }
  return {where[0], where[1], votes};
}
} // namespace eez::daily::board
