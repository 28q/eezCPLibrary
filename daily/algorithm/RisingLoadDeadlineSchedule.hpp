// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RisingLoadDeadlineSchedule.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RisingLoadDeadlineSchedule.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct RisingLoadSchedule {
  std::int64_t peak = 0;
  std::vector<int> order;
};
inline RisingLoadSchedule rising_load_deadline_schedule(const std::vector<std::pair<int, int>> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  int n = int(a.size());
  if (!n) {
    return {};
  }
  I hi = 0, lo = -1;
  for (auto [h, s] : a) {
    if (h < 0 || s < 0) {
      throw std::invalid_argument("negative load");
    }
    hi = std::max(hi, I(h) + I(n - 1) * s);
  }
  auto deadline = [&](int i, I at) {
    auto [h, s] = a[i];
    return at < h ? -1 : !s ? n - 1 : int(std::min<I>(n - 1, (at - h) / s));
  };
  auto ok = [&](I at) {
    std::vector<int> c(n);
    for (int i = 0; i < n; ++i) {
      int t = deadline(i, at);
      if (t < 0) {
        return false;
      }
      ++c[t];
    }
    int sum = 0;
    for (int t = 0; t < n; ++t) {
      sum += c[t];
      if (sum > t + 1) {
        return false;
      }
    }
    return true;
  };
  while (hi - lo > 1) {
    I m = lo + (hi - lo) / 2;
    if (ok(m)) {
      hi = m;
    } else {
      lo = m;
    }
  }
  std::vector<int> v(n);
  std::iota(v.begin(), v.end(), 0);
  std::sort(v.begin(), v.end(), [&](int i, int j) { return deadline(i, hi) < deadline(j, hi); });
  return {hi, std::move(v)};
}
} // namespace eez::daily
