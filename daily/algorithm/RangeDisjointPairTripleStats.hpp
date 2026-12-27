// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeDisjointPairTripleStats.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RangeDisjointPairTripleStats.hpp.html
#pragma once
#include "MoOrder.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct PairTripleRangeCount {
  int disjoint_pairs;
  std::uint64_t equal_triples;
};
inline std::vector<PairTripleRangeCount>
range_disjoint_pair_triple_stats(const std::vector<int> &a,
                                 const std::vector<std::pair<int, int>> &ranges) {
  using U = std::uint64_t;
  if (a.size() > 4000000 || ranges.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("range dimension too large");
  }
  int n = int(a.size());
  for (auto [l, r] : ranges) {
    if (l < 0 || r < l || r > n) {
      throw std::out_of_range("invalid half-open range");
    }
  }
  auto keys = a;
  std::sort(keys.begin(), keys.end());
  keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
  std::vector<int> v;
  for (int x : a) {
    v.push_back(int(std::lower_bound(keys.begin(), keys.end(), x) - keys.begin()));
  }
  std::vector<int> freq(keys.size());
  std::vector<PairTripleRangeCount> out(ranges.size());
  int pairs = 0, l = 0, r = 0;
  U triples = 0;
  auto insert = [&](int i) {
    int c = freq[v[i]]++;
    pairs += c & 1;
    triples += U(c) * U(std::max(0, c - 1)) / 2;
  };
  auto erase = [&](int i) {
    int c = --freq[v[i]];
    pairs -= c & 1;
    triples -= U(c) * U(std::max(0, c - 1)) / 2;
  };
  for (std::size_t i : mo_order(n, ranges)) {
    auto [al, ar] = ranges[i];
    while (l > al) {
      insert(--l);
    }
    while (r < ar) {
      insert(r++);
    }
    while (l < al) {
      erase(l++);
    }
    while (r > ar) {
      erase(--r);
    }
    out[i] = {pairs, triples};
  }
  return out;
}
} // namespace eez::daily
