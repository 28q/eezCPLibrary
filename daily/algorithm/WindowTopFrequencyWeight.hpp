// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindowTopFrequencyWeight.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WindowTopFrequencyWeight.hpp.html
#pragma once
#include <iterator>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::int64_t> window_top_frequency_weight(const std::vector<int> &a, int k,
                                                             int x) {
  using I = std::int64_t;
  using P = std::pair<int, int>;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k <= 0 || k > int(a.size()) || x < 0) {
    throw std::invalid_argument("invalid window or quota");
  }
  std::map<int, int> freq;
  std::set<P> top, rest;
  I sum = 0;
  std::vector<I> out;
  auto weight = [](P p) { return I(p.first) * p.second; };
  auto change = [&](int val, int add) {
    int &c = freq[val];
    P old{c, val};
    if (c) {
      if (top.erase(old)) {
        sum -= weight(old);
      } else {
        rest.erase(old);
      }
    }
    c += add;
    if (c) {
      rest.emplace(c, val);
    } else {
      freq.erase(val);
    }
    while (int(top.size()) < x && !rest.empty()) {
      auto i = std::prev(rest.end());
      sum += weight(*i);
      top.insert(*i);
      rest.erase(i);
    }
    while (!top.empty() && !rest.empty() && *top.begin() < *rest.rbegin()) {
      P low = *top.begin(), high = *rest.rbegin();
      rest.erase(high);
      top.erase(low);
      sum += weight(high) - weight(low);
      top.insert(high);
      rest.insert(low);
    }
  };
  for (int i = 0; i < int(a.size()); ++i) {
    if (i >= k) {
      change(a[i - k], -1);
    }
    change(a[i], 1);
    if (i + 1 >= k) {
      out.push_back(sum);
    }
  }
  return out;
}
} // namespace eez::daily
