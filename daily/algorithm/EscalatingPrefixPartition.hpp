// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EscalatingPrefixPartition.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EscalatingPrefixPartition.hpp.html
#pragma once
#include "../math/RationalCompare.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct EscalatingPrefixCut {
  std::int64_t cost;
  std::vector<int> ends;
};
inline EscalatingPrefixCut escalating_prefix_partition(const std::vector<int> &values,
                                                       const std::vector<int> &weights, int fee) {
  using I = std::int64_t;
  if (values.size() != weights.size() || fee < 0) {
    throw std::invalid_argument("bad input");
  }
  if (values.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  I sp = 0, sw = 0;
  for (int x : values) {
    if (x < 0) {
      throw std::invalid_argument("negative value");
    }
    sp += x;
  }
  for (int w : weights) {
    if (w < 0) {
      throw std::invalid_argument("negative weight");
    }
    sw += w;
  }
  if (sw && (sp > 1000000000000000000LL / sw || fee > 1000000000000000000LL / sw)) {
    throw std::overflow_error("input products too large");
  }
  int n = int(values.size());
  struct Line {
    I m, b;
    int parent;
    I at(I x) const { return m * x + b; }
  };
  std::deque<Line> dq;
  auto insert = [&](Line l) {
    while (!dq.empty() && dq.back().m == l.m) {
      if (dq.back().b <= l.b) {
        return;
      }
      dq.pop_back();
    }
    while (dq.size() >= 2) {
      auto a = dq[dq.size() - 2], b = dq.back();
      if (rational_compare(b.b - a.b, a.m - b.m, l.b - b.b, b.m - l.m) < 0) {
        break;
      }
      dq.pop_back();
    }
    dq.push_back(l);
  };
  I x = 0, y = 0, dp = 0;
  std::vector<int> parent(n + 1);
  for (int i = 0; i < n; ++i) {
    insert({-y, dp + I(fee) * (sw - y), i});
    x += values[i];
    y += weights[i];
    while (dq.size() > 1 && dq[1].at(x) < dq[0].at(x)) {
      dq.pop_front();
    }
    dp = x * y + dq.front().at(x);
    parent[i + 1] = dq.front().parent;
  }
  EscalatingPrefixCut res{dp, {}};
  for (int i = n; i; i = parent[i]) {
    res.ends.push_back(i);
  }
  std::reverse(res.ends.begin(), res.ends.end());
  return res;
}
} // namespace eez::daily
