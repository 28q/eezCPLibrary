// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MarkedTripleMexDistribution.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MarkedTripleMexDistribution.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {
struct MarkedTripleMex {
  std::array<std::int64_t, 4> by_mex{};
  std::int64_t weighted = 0;
};
inline MarkedTripleMex marked_triple_mex_distribution(const std::vector<int> &a,
                                                      std::string_view labels) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.size() != labels.size()) {
    throw std::invalid_argument("different lengths");
  }
  using I = std::int64_t;
  std::array<I, 3> left{}, right{};
  for (std::size_t i = 0; i < a.size(); ++i) {
    if (a[i] < 0 || a[i] > 2 || std::string_view("MEX").find(labels[i]) == std::string_view::npos) {
      throw std::invalid_argument("invalid tag or value");
    }
    if (labels[i] == 'X') {
      ++right[a[i]];
    }
  }
  MarkedTripleMex out;
  constexpr I limit = std::numeric_limits<I>::max();
  for (std::size_t i = 0; i < a.size(); ++i) {
    int v = a[i];
    if (labels[i] == 'M') {
      ++left[v];
    } else if (labels[i] == 'X') {
      --right[v];
    } else {
      for (int l = 0; l < 3; ++l) {
        for (int r = 0; r < 3; ++r) {
          int m = 0;
          while (m == l || m == r || m == v) {
            ++m;
          }
          I cnt = left[l] * right[r];
          if (out.by_mex[m] > limit - cnt || (m && cnt > (limit - out.weighted) / m)) {
            throw std::overflow_error("triple count");
          }
          out.by_mex[m] += cnt;
          out.weighted += m * cnt;
        }
      }
    }
  }
  return out;
}
} // namespace eez::daily
