// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndpointDifferenceMaxSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EndpointDifferenceMaxSum.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct EndpointDifferenceSum {
  std::int64_t sum;
  int l, r;
};
inline std::optional<EndpointDifferenceSum> endpoint_difference_max_sum(const std::vector<int> &a,
                                                                        std::int64_t k) {
  using I = std::int64_t;
  if (k < 0 || k > 4294967295LL) {
    throw std::invalid_argument("invalid gap");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::map<I, std::pair<I, int>> pre;
  std::optional<EndpointDifferenceSum> best;
  I p = 0;
  for (int i = 0; i < int(a.size()); ++i) {
    I x = a[i], end = p + x;
    for (I z : {x - k, x + k}) {
      auto it = pre.find(z);
      if (it != pre.end()) {
        I val = end - it->second.first;
        int l = it->second.second;
        if (!best || val > best->sum ||
            (val == best->sum && std::pair{l, i + 1} < std::pair{best->l, best->r})) {
          best = EndpointDifferenceSum{val, l, i + 1};
        }
      }
    }
    auto [it, fresh] = pre.emplace(x, std::pair{p, i});
    if (!fresh) {
      it->second = std::min(it->second, std::pair{p, i});
    }
    p = end;
  }
  return best;
}
} // namespace eez::daily
