#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictShelfHarvest.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictShelfHarvest.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct StrictShelfPlan {
  std::int64_t total;
  int first;
  std::vector<int> taken;
};
inline StrictShelfPlan strict_shelf_harvest(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = static_cast<int>(a.size());
  std::vector<int> st;
  std::vector<std::int64_t> d(n);
  int end = -1;
  std::int64_t best = 0;
  for (int i = 0; i < n; ++i) {
    if (a[i] < 0) {
      throw std::invalid_argument("negative shelf");
    }
    auto g = std::int64_t(a[i]) - i;
    while (!st.empty() && std::int64_t(a[st.back()]) - st.back() >= g) {
      st.pop_back();
    }
    int j = st.empty() ? -1 : st.back(), len = std::min(a[i], i - j);
    d[i] = (j >= 0 ? d[j] : 0) + std::int64_t(len) * (2LL * a[i] - len + 1) / 2;
    if (d[i] > best) {
      best = d[i];
      end = i;
    }
    st.push_back(i);
  }
  std::vector<int> out;
  std::int64_t lim = std::numeric_limits<std::int64_t>::max();
  for (int i = end; i >= 0; --i) {
    lim = std::min<std::int64_t>(a[i], lim - 1);
    if (lim <= 0) {
      break;
    }
    out.push_back(static_cast<int>(lim));
  }
  int l = end + 1 - static_cast<int>(out.size());
  std::reverse(out.begin(), out.end());
  return {best, l, out};
}
} // namespace eez::daily
