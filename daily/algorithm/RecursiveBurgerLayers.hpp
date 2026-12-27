// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecursiveBurgerLayers.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RecursiveBurgerLayers.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class RecursiveBurgerLayers {
  using I = std::int64_t;
  std::vector<I> h, p;

public:
  explicit RecursiveBurgerLayers(int level) {
    if (level < 0 || level > 61) {
      throw std::invalid_argument("invalid level");
    }
    h = {1};
    p = {1};
    for (int i = 1; i <= level; ++i) {
      h.push_back(2 * h.back() + 3);
      p.push_back(2 * p.back() + 1);
    }
  }
  I prefix(I x) const {
    if (x < 0 || x > h.back()) {
      throw std::out_of_range("layer prefix");
    }
    I ans = 0;
    for (int i = int(h.size()) - 1; i > 0; --i) {
      if (!x) {
        break;
      }
      if (x >= h[i]) {
        return ans + p[i];
      }
      --x;
      if (x <= h[i - 1]) {
        continue;
      }
      ans += p[i - 1] + 1;
      x -= h[i - 1] + 1;
    }
    return ans + (x > 0);
  }
  I select(I k) const {
    if (k < 1 || k > p.back()) {
      throw std::out_of_range("patty rank");
    }
    I off = 0;
    for (int i = int(p.size()) - 1; i > 0; --i) {
      ++off;
      if (k <= p[i - 1]) {
        continue;
      }
      off += h[i - 1];
      if (k == p[i - 1] + 1) {
        return off;
      }
      ++off;
      k -= p[i - 1] + 1;
    }
    return off;
  }
};
} // namespace eez::daily
