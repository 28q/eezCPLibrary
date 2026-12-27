#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedDoublingExponents.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDoublingExponents.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct OrderedDoublingPlan {
  std::int64_t operations = 0;
  std::vector<std::int64_t> exponent;
};
inline OrderedDoublingPlan ordered_doubling_exponents(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  OrderedDoublingPlan out;
  std::int64_t e = 0;
  for (int i = 0; i < (int)a.size(); ++i) {
    if (a[i] <= 0) {
      throw std::invalid_argument("nonpositive entry");
    }
    if (i) {
      std::uint64_t u = a[i - 1], v = a[i];
      int d = static_cast<int>(std::bit_width(u)) - static_cast<int>(std::bit_width(v));
      if (d >= 0 ? ((v << d) < u) : (v < (u << (-d)))) {
        ++d;
      }
      e = std::max<std::int64_t>(0, e + d);
    }
    if (e > std::numeric_limits<std::int64_t>::max() - out.operations) {
      throw std::overflow_error("doubling count");
    }
    out.operations += e;
    out.exponent.push_back(e);
  }
  return out;
}
} // namespace eez::daily
