// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WidestWeakRiseWitness.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WidestWeakRiseWitness.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::pair<int, int>> widest_weak_rise_witness(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  std::vector<int> st;
  for (int i = 0; i < n; ++i) {
    if (st.empty() || a[i] < a[st.back()]) {
      st.push_back(i);
    }
  }
  std::optional<std::pair<int, int>> out;
  for (int j = n - 1; j >= 0; --j) {
    while (!st.empty() && a[st.back()] <= a[j]) {
      int i = st.back();
      st.pop_back();
      if (i < j && (!out || j - i > out->second - out->first)) {
        out = std::pair{i, j};
      }
    }
  }
  return out;
}
} // namespace eez::daily
