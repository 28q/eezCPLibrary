#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeafMaximumMergeProduct.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LeafMaximumMergeProduct.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t leaf_maximum_merge_product(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  for (int x : a) {
    if (x <= 0) {
      throw std::invalid_argument("positive leaf values required");
    }
  }
  std::vector<std::int64_t> st{std::numeric_limits<std::int64_t>::max()};
  std::int64_t sum = 0;
  auto pay = [&](std::int64_t value) {
    if (value > std::numeric_limits<std::int64_t>::max() - sum) {
      throw std::overflow_error("minimum cost too large");
    }
    sum += value;
  };
  for (int x : a) {
    while (st.back() <= x) {
      auto v = st.back();
      st.pop_back();
      pay(v * std::min<std::int64_t>(st.back(), x));
    }
    st.push_back(x);
  }
  while (st.size() > 2) {
    auto v = st.back();
    st.pop_back();
    pay(v * st.back());
  }
  return sum;
}
} // namespace eez::daily
