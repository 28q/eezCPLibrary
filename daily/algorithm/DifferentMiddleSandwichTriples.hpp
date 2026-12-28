// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DifferentMiddleSandwichTriples.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DifferentMiddleSandwichTriples.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::int64_t> different_middle_sandwich_triples(const std::vector<int> &a) {
  using I = std::int64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::map<int, std::pair<I, I>> freq;
  for (int x : a) {
    ++freq[x].second;
  }
  I pairs = 0;
  std::vector<I> out;
  for (int x : a) {
    auto &[l, r] = freq[x];
    --r;
    pairs -= l;
    out.push_back(pairs - l * r);
    ++l;
    pairs += r;
  }
  return out;
}
} // namespace eez::daily
