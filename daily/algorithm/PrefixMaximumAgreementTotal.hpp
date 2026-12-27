#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixMaximumAgreementTotal.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixMaximumAgreementTotal.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct PrefixMaximumAgreement {
  std::int64_t total = 0;
  std::vector<std::int64_t> contribution;
};
inline PrefixMaximumAgreement prefix_maximum_agreement_total(const std::vector<int> &a,
                                                             const std::vector<int> &b) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.size() != b.size()) {
    throw std::invalid_argument("length mismatch");
  }
  const int n = static_cast<int>(a.size());
  std::vector<int> st;
  PrefixMaximumAgreement result;
  for (int i = 0; i < n; ++i) {
    int starts = i + 1;
    if (a[i] != b[i]) {
      int target = std::max(a[i], b[i]);
      auto it = std::partition_point(st.begin(), st.end(), [&](int j) { return a[j] >= target; });
      starts = it == st.begin() ? 0 : *(it - 1) + 1;
    }
    auto c = static_cast<std::int64_t>(starts) * (n - i);
    if (c > std::numeric_limits<std::int64_t>::max() - result.total) {
      throw std::overflow_error("agreement total");
    }
    result.total += c;
    result.contribution.push_back(c);
    while (!st.empty() && a[st.back()] <= a[i]) {
      st.pop_back();
    }
    st.push_back(i);
  }
  return result;
}
} // namespace eez::daily
