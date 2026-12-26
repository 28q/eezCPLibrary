#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineDeliveryPriceUpdates.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LineDeliveryPriceUpdates.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class LineDeliveryPriceUpdates {
  using E = std::pair<std::int64_t, int>;
  using B = std::array<E, 2>;
  static constexpr E inf() {
    return {std::numeric_limits<std::int64_t>::max(), std::numeric_limits<int>::max()};
  }
  int n_;
  std::size_t cap_ = 1;
  std::vector<B> t_;
  void pull(std::size_t p) {
    for (int s = 0; s < 2; ++s) {
      t_[p][s] = std::min(t_[2 * p][s], t_[2 * p + 1][s]);
    }
  }
  E query(std::size_t l, std::size_t r, int side) const {
    E v = inf();
    for (l += cap_, r += cap_; l < r; l /= 2, r /= 2) {
      if (l & 1) {
        v = std::min(v, t_[l++][side]);
      }
      if (r & 1) {
        v = std::min(v, t_[--r][side]);
      }
    }
    return v;
  }
  void check(int i) const {
    if (i < 0 || i >= n_) {
      throw std::out_of_range("unknown location");
    }
  }

public:
  explicit LineDeliveryPriceUpdates(const std::vector<int> &a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    n_ = static_cast<int>(a.size());
    while (cap_ < a.size()) {
      cap_ *= 2;
    }
    t_.assign(2 * cap_, B{inf(), inf()});
    for (int i = 0; i < n_; ++i) {
      t_[cap_ + i] = B{E{std::int64_t(a[i]) - i, i}, E{std::int64_t(a[i]) + i, i}};
    }
    for (std::size_t p = cap_; p-- > 1;) {
      pull(p);
    }
  }
  void set(int i, int price) {
    check(i);
    std::size_t p = cap_ + i;
    t_[p] = B{E{std::int64_t(price) - i, i}, E{std::int64_t(price) + i, i}};
    while (p > 1) {
      p /= 2;
      pull(p);
    }
  }
  E cheapest(int j) const {
    check(j);
    auto l = query(0, j + 1, 0), r = query(j, n_, 1);
    l.first += j;
    r.first -= j;
    return std::min(l, r);
  }
};
} // namespace eez::daily
