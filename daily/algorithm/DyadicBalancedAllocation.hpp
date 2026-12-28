// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicBalancedAllocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicBalancedAllocation.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <stdexcept>

namespace eez::daily {
class DyadicBalancedAllocation {
  using U = std::uint64_t;
  int depth_;
  U total_;

public:
  DyadicBalancedAllocation(int depth, U total) : depth_(depth), total_(total) {
    if (depth < 0 || depth > 63) {
      throw std::invalid_argument("depth must be 0..63");
    }
  }
  U size() const { return U(1) << depth_; }
  U subtree_sum(int d, U index) const {
    if (d < 0 || d > depth_ || index >= (U(1) << d)) {
      throw std::out_of_range("node");
    }
    U rank = 0;
    for (int j = 0; j < d; ++j) {
      rank = rank * 2 + (index & 1);
      index >>= 1;
    }
    return (total_ >> d) + (rank < (total_ & ((U(1) << d) - 1)));
  }
  U at(U i) const { return subtree_sum(depth_, i); }
  int optimum_spread() const { return (total_ & (size() - 1)) != 0; }
};
} // namespace eez::daily
