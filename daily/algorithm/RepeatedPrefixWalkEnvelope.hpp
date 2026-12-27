// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedPrefixWalkEnvelope.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedPrefixWalkEnvelope.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct RepeatedPrefixWalkEnvelope {
  std::int64_t low, high, final;
};
inline RepeatedPrefixWalkEnvelope repeated_prefix_walk_envelope(const std::vector<int> &a) {
  using I = std::int64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("walk too long");
  }
  auto add = [](I a, I b) {
    if ((b > 0 && a > std::numeric_limits<I>::max() - b) ||
        (b < 0 && a < std::numeric_limits<I>::min() - b)) {
      throw std::overflow_error("coordinate overflow");
    }
    return a + b;
  };
  I sum = 0, mn = 0, mx = 0;
  RepeatedPrefixWalkEnvelope q{0, 0, 0};
  for (int v : a) {
    sum += v;
    mn = std::min(mn, sum);
    mx = std::max(mx, sum);
    q.low = std::min(q.low, add(q.final, mn));
    q.high = std::max(q.high, add(q.final, mx));
    q.final = add(q.final, sum);
  }
  return q;
}
} // namespace eez::daily
