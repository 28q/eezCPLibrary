// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdditiveReservationPricing.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdditiveReservationPricing.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class AdditiveReservationPricing {
  using I = std::int64_t;
  struct Line {
    I slope, intercept, start;
    int cutoff;
  };
  std::vector<Line> hull;
  std::vector<int> values;
  static I first_better(const Line &p, const Line &q) {
    I num = p.intercept - q.intercept, den = q.slope - p.slope;
    I f = num / den;
    if (num % den < 0) {
      --f;
    }
    return f + 1;
  }

public:
  struct Offer {
    I revenue, price;
    int buyers;
  };
  explicit AdditiveReservationPricing(std::vector<int> motivation) : values(std::move(motivation)) {
    if (values.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("too many buyers");
    }
    std::sort(values.rbegin(), values.rend());
    if (!values.empty() && values.back() < 0) {
      throw std::invalid_argument("negative motivation");
    }
    for (int i = 0; i < int(values.size());) {
      int j = i + 1;
      while (j < int(values.size()) && values[j] == values[i]) {
        ++j;
      }
      Line q{j, I(j) * values[i], std::numeric_limits<I>::min(), values[i]};
      while (!hull.empty()) {
        q.start = first_better(hull.back(), q);
        if (q.start > hull.back().start) {
          break;
        }
        hull.pop_back();
      }
      if (hull.empty()) {
        q.start = std::numeric_limits<I>::min();
      }
      hull.push_back(q);
      i = j;
    }
  }
  Offer offer(int item) const {
    if (item < 0) {
      throw std::invalid_argument("negative item value");
    }
    if (hull.empty()) {
      return {0, 0, 0};
    }
    auto it = std::upper_bound(hull.begin(), hull.end(), I(item),
                               [](I x, const Line &q) { return x < q.start; });
    --it;
    return {it->slope * item + it->intercept, I(it->cutoff) + item, int(it->slope)};
  }
};
} // namespace eez::daily
