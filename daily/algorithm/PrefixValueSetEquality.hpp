// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixValueSetEquality.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixValueSetEquality.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <limits>
#include <map>
#include <set>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class PrefixValueSetEquality {
  std::vector<int> left_count, right_count, right_max;

public:
  PrefixValueSetEquality(const std::vector<int> &a, const std::vector<int> &b) {
    if (std::max(a.size(), b.size()) > std::size_t(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    std::map<int, int> id;
    left_count.push_back(0);
    for (int x : a) {
      if (!id.contains(x)) {
        int s = int(id.size()) + 1;
        id.emplace(x, s);
      }
      left_count.push_back(int(id.size()));
    }
    right_count.push_back(0);
    right_max.push_back(0);
    std::set<int> all;
    for (int x : b) {
      all.insert(x);
      auto it = id.find(x);
      int rank = it == id.end() ? int(id.size()) + 1 : it->second;
      right_count.push_back(int(all.size()));
      right_max.push_back(std::max(right_max.back(), rank));
    }
  }
  bool equal(int x, int y) const {
    if (x < 0 || x >= int(left_count.size()) || y < 0 || y >= int(right_count.size())) {
      throw std::out_of_range("invalid prefix length");
    }
    return left_count[x] == right_count[y] && left_count[x] == right_max[y];
  }
};
} // namespace eez::daily
