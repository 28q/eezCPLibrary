// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayResidueEndingSums.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayResidueEndingSums.hpp.html
#pragma once
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::int64_t> subarray_residue_ending_sums(const std::vector<int> &a, int mod) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (mod <= 0) {
    throw std::invalid_argument("nonpositive modulus");
  }
  using I = std::int64_t;
  int n = int(a.size());
  std::vector<int> p(n + 1);
  for (int i = 0; i < n; ++i) {
    int z = int((I(p[i]) + a[i]) % mod);
    p[i + 1] = z < 0 ? z + mod : z;
  }
  auto vals = p;
  std::sort(vals.begin(), vals.end());
  vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
  FenwickTree<int> tree(vals.size());
  int q = 0;
  I previous = 0;
  std::vector<I> out;
  out.reserve(n);
  for (int z : p) {
    auto id =
        static_cast<std::size_t>(std::lower_bound(vals.begin(), vals.end(), z) - vals.begin());
    if (q) {
      int larger = q - tree.prefix_sum(id + 1);
      out.push_back(I(q) * z - previous + I(mod) * larger);
    }
    tree.add(id, 1);
    previous += z;
    ++q;
  }
  return out;
}
} // namespace eez::daily
