// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedNonemptyRunSubsequences.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedNonemptyRunSubsequences.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int ordered_nonempty_run_subsequences(const std::vector<int> &a,
                                             const std::vector<int> &order, int mod = 1000000007) {
  if (mod < 1) {
    throw std::invalid_argument("positive modulus required");
  }
  std::map<int, std::size_t> ix;
  for (std::size_t i = 0; i < order.size(); ++i) {
    if (!ix.emplace(order[i], i).second) {
      throw std::invalid_argument("order labels not distinct");
    }
  }
  std::vector<int> ways(order.size());
  for (int x : a) {
    auto it = ix.find(x);
    if (it == ix.end()) {
      continue;
    }
    auto j = it->second;
    ways[j] = int((std::int64_t(ways[j]) * 2 + (j ? ways[j - 1] : 1)) % mod);
  }
  return ways.empty() ? 1 % mod : ways.back();
}
} // namespace eez::daily
