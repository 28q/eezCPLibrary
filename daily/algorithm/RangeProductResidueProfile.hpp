// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeProductResidueProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RangeProductResidueProfile.hpp.html
#pragma once
#include "../data-structure/SegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class RangeProductResidueProfile {
  using U = std::uint64_t;

public:
  struct Profile {
    int product;
    std::vector<U> prefix, suffix, windows;
  };

private:
  struct Join {
    int m;
    Profile operator()(const Profile &a, const Profile &b) const {
      Profile c{a.product * b.product % m, a.prefix, b.suffix, a.windows};
      for (int i = 0; i < m; ++i) {
        c.windows[i] += b.windows[i];
        c.prefix[a.product * i % m] += b.prefix[i];
        c.suffix[b.product * i % m] += a.suffix[i];
        for (int j = 0; j < m; ++j) {
          c.windows[i * j % m] += a.suffix[i] * b.prefix[j];
        }
      }
      return c;
    }
  };
  int m_;
  SegmentTree<Profile, Join> tree;
  static Profile empty(int m) {
    if (m < 1 || m > 32) {
      throw std::invalid_argument("modulus must be 1..32");
    }
    return {1 % m, std::vector<U>(m), std::vector<U>(m), std::vector<U>(m)};
  }
  static Profile one(int x, int m) {
    auto p = empty(m);
    int r = x % m;
    if (r < 0) {
      r += m;
    }
    p.product = r;
    p.prefix[r] = p.suffix[r] = p.windows[r] = 1;
    return p;
  }
  static std::vector<Profile> leaves(const std::vector<int> &a, int m) {
    if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    std::vector<Profile> v;
    v.reserve(a.size());
    for (int x : a) {
      v.push_back(one(x, m));
    }
    return v;
  }

public:
  RangeProductResidueProfile(const std::vector<int> &a, int m)
      : m_(m), tree(leaves(a, m), empty(m), Join{m}) {}
  void set(std::size_t i, int x) { tree.set(i, one(x, m_)); }
  Profile query(std::size_t l, std::size_t r) const { return tree.fold(l, r); }
};
} // namespace eez::daily
