#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LengthMultipleRangeAlignment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LengthMultipleRangeAlignment.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct LengthMultipleStep {
  int left, right;
  std::vector<std::int64_t> delta;
};
inline std::vector<LengthMultipleStep> length_multiple_range_alignment(const std::vector<int> &a,
                                                                       const std::vector<int> &b) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.size() != b.size()) {
    throw std::invalid_argument("unequal lengths");
  }
  using L = std::int64_t;
  int n = (int)a.size();
  std::vector<L> diff(n);
  for (int i = 0; i < n; ++i) {
    diff[i] = L(a[i]) - b[i];
  }
  std::vector<LengthMultipleStep> out;
  auto fix = [&](int l, std::vector<L> d) {
    if (std::any_of(d.begin(), d.end(), [](L x) { return x != 0; })) {
      for (int j = 0; j < (int)d.size(); ++j) {
        diff[l + j] += d[j];
      }
      out.push_back({l, l + (int)d.size(), std::move(d)});
    }
  };
  if (!n) {
    return out;
  }
  if (n > 1) {
    std::vector<L> d(n - 1);
    for (int i = 0; i < n - 1; ++i) {
      d[i] = (diff[i] % n) * (n - 1);
    }
    fix(0, std::move(d));
  }
  fix(n - 1, {-diff[n - 1]});
  std::vector<L> d(n);
  for (int i = 0; i < n; ++i) {
    d[i] = -diff[i];
  }
  fix(0, std::move(d));
  return out;
}
} // namespace eez::daily
