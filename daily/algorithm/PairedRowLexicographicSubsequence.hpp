// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedRowLexicographicSubsequence.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PairedRowLexicographicSubsequence.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct PairedRowLexSelection {
  std::vector<int> indices, sequence;
};
inline PairedRowLexSelection paired_row_lexicographic_subsequence(const std::vector<int> &a,
                                                                  const std::vector<int> &b) {
  if (a.size() != b.size() || a.empty()) {
    throw std::invalid_argument("require two nonempty aligned rows");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size()), minimum = *std::min_element(a.begin(), a.end()), best = -1;
  for (int i = 0; i < n; ++i) {
    if (a[i] == minimum && (best < 0 || b[i] < b[best])) {
      best = i;
    }
  }
  if (b[best] <= minimum) {
    return {{best}, {a[best], b[best]}};
  }
  std::vector<int> suffix(n);
  suffix[n - 1] = a.back();
  for (int i = n - 2; i >= 0; --i) {
    suffix[i] = std::min(a[i], suffix[i + 1]);
  }
  int beta = b[std::find(a.begin(), a.end(), minimum) - a.begin()];
  std::vector<int> take, optional;
  for (int i = 0; i < n; ++i) {
    if (a[i] == suffix[i]) {
      if (a[i] < beta) {
        take.push_back(i);
      } else if (a[i] == beta) {
        optional.push_back(i);
      }
    }
  }
  auto it = std::find_if(take.begin(), take.end(), [&](int j) { return b[j] != beta; });
  if (it != take.end() && b[*it] > beta) {
    take.insert(take.end(), optional.begin(), optional.end());
  }
  std::vector<int> seq;
  for (int i : take) {
    seq.push_back(a[i]);
  }
  for (int i : take) {
    seq.push_back(b[i]);
  }
  return {std::move(take), std::move(seq)};
}
} // namespace eez::daily
