// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SumLayeredTripleRank.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SumLayeredTripleRank.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>

namespace eez::daily {
class SumLayeredTripleRank {
  using I = std::int64_t;
  int a, b, c;
  static I choose(I n, int d) {
    if (n < d) {
      return 0;
    }
    if (d == 2) {
      return n * (n - 1) / 2;
    }
    I i = n, j = n - 1, k = n - 2;
    if (i % 2 == 0) {
      i /= 2;
    } else {
      j /= 2;
    }
    if (i % 3 == 0) {
      i /= 3;
    } else if (j % 3 == 0) {
      j /= 3;
    } else {
      k /= 3;
    }
    return i * j * k;
  }
  I count(int s, int aa, bool cumulative) const {
    auto f = [&](int sub) { return choose(s - sub - (cumulative ? 0 : 1), cumulative ? 3 : 2); };
    auto g = [&](int sub) { return (f(sub) - f(sub + aa)) - (f(sub + b) - f(sub + b + aa)); };
    return g(0) - g(c);
  }

public:
  SumLayeredTripleRank(int x, int y, int z) : a(x), b(y), c(z) {
    if (std::min({x, y, z}) < 1 || std::max({x, y, z}) > 1000000) {
      throw std::invalid_argument("caps outside range");
    }
  }
  std::array<int, 3> unrank(I k) const {
    if (k < 1 || k > I(a) * b * c) {
      throw std::out_of_range("triple rank");
    }
    int l = 3, r = a + b + c;
    while (l < r) {
      int mid = l + (r - l) / 2;
      if (count(mid, a, true) >= k) {
        r = mid;
      } else {
        l = mid + 1;
      }
    }
    int s = l;
    k -= count(s - 1, a, true);
    l = 1;
    r = a;
    while (l < r) {
      int mid = l + (r - l) / 2;
      if (count(s, mid, false) >= k) {
        r = mid;
      } else {
        l = mid + 1;
      }
    }
    int x = l;
    k -= count(s, x - 1, false);
    int y = std::max(1, s - x - c) + int(k - 1);
    return {x, y, s - x - y};
  }
  I rank(const std::array<int, 3> &v) const {
    auto [x, y, z] = v;
    if (x < 1 || y < 1 || z < 1 || x > a || y > b || z > c) {
      throw std::out_of_range("triple outside caps");
    }
    int s = x + y + z;
    return count(s - 1, a, true) + count(s, x - 1, false) + y - std::max(1, s - x - c) + 1;
  }
};
} // namespace eez::daily
