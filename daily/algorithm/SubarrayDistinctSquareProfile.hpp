// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayDistinctSquareProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayDistinctSquareProfile.hpp.html
#pragma once
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct DistinctSquareProfile {
  std::vector<int> ending;
  int total;
};
inline DistinctSquareProfile subarray_distinct_square_profile(const std::vector<int> &a,
                                                              int mod = 1000000007) {
  using I = std::int64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (mod <= 0) {
    throw std::invalid_argument("invalid modulus");
  }
  std::map<int, int> last;
  RangeFenwickTree<I> f(a.size());
  DistinctSquareProfile out{{}, 0};
  I squares = 0;
  for (int i = 0; i < int(a.size()); ++i) {
    int &pos = last[a[i]];
    int l = pos, r = i + 1;
    squares = (squares + 2 * (f.sum(l, r) % mod) + r - l) % mod;
    f.add(l, r, 1);
    pos = r;
    out.ending.push_back(int(squares));
    out.total = int((out.total + squares) % mod);
  }
  return out;
}
} // namespace eez::daily
