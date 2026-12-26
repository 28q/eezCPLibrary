#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonSumCoarsening.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CommonSumCoarsening.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CommonSumBlocks {
  std::vector<int> ends_a, ends_b;
  std::vector<std::int64_t> values;
};
inline std::optional<CommonSumBlocks> common_sum_coarsening(const std::vector<int> &a,
                                                            const std::vector<int> &b) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (b.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using L = std::int64_t;
  auto pref = [](const std::vector<int> &v) {
    std::vector<L> s(v.size() + 1);
    for (int i = 0; i < (int)v.size(); ++i) {
      if (v[i] < 0) {
        throw std::invalid_argument("negative item");
      }
      s[i + 1] = s[i] + v[i];
    }
    return s;
  };
  auto x = pref(a), y = pref(b);
  if (a.empty() != b.empty() || x.back() != y.back()) {
    return std::nullopt;
  }
  CommonSumBlocks z;
  L prev = 0;
  int i = 1, j = 1;
  while (i < (int)a.size() && j < (int)b.size()) {
    if (x[i] < y[j]) {
      ++i;
    } else if (x[i] > y[j]) {
      ++j;
    } else {
      z.values.push_back(x[i] - prev);
      prev = x[i];
      z.ends_a.push_back(i++);
      z.ends_b.push_back(j++);
    }
  }
  if (!a.empty()) {
    z.values.push_back(x.back() - prev);
    z.ends_a.push_back((int)a.size());
    z.ends_b.push_back((int)b.size());
  }
  return z;
}
} // namespace eez::daily
