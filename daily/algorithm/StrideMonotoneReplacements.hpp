#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrideMonotoneReplacements.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StrideMonotoneReplacements.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct StrideRepair {
  int changed;
  std::vector<int> values;
};
inline StrideRepair stride_monotone_replacements(const std::vector<int> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k <= 0) {
    throw std::invalid_argument("nonpositive stride");
  }
  int n = (int)a.size();
  auto result = a;
  int kept = 0;
  for (int s = 0; s < std::min(k, n); ++s) {
    std::vector<int> ix, tops, ends, prev;
    int len = (n - 1 - s) / k + 1;
    for (int j = 0; j < len; ++j) {
      int i = s + j * k;
      ix.push_back(i);
      int p = (int)(std::upper_bound(tops.begin(), tops.end(), a[i]) - tops.begin());
      prev.push_back(p ? ends[p - 1] : -1);
      if (p == (int)tops.size()) {
        tops.push_back(a[i]);
        ends.push_back(j);
      } else {
        tops[p] = a[i];
        ends[p] = j;
      }
    }
    std::vector<int> keep;
    for (int j = ends.back(); j >= 0; j = prev[j]) {
      keep.push_back(j);
    }
    std::reverse(keep.begin(), keep.end());
    kept += (int)keep.size();
    int t = 0;
    for (int j = 0; j < len; ++j) {
      while (t + 1 < (int)keep.size() && keep[t + 1] <= j) {
        ++t;
      }
      result[ix[j]] = a[ix[keep[t]]];
    }
  }
  return {n - kept, result};
}
} // namespace eez::daily
