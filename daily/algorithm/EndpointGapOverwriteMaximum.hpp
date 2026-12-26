// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndpointGapOverwriteMaximum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EndpointGapOverwriteMaximum.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct EndpointGapOverwrite {
  std::int64_t score = 0;
  std::vector<std::pair<int, int>> operations;
};
inline EndpointGapOverwrite endpoint_gap_overwrite_maximum(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative value");
    }
  }
  int n = (int)a.size();
  EndpointGapOverwrite best{std::accumulate(a.begin(), a.end(), I(0)), {}};
  if (n < 2) {
    return best;
  }
  auto run = [&](std::vector<std::pair<int, int>> ops) {
    auto v = a;
    for (auto [l, r] : ops) {
      int x = v[l] < v[r - 1] ? v[r - 1] - v[l] : v[l] - v[r - 1];
      std::fill(v.begin() + l, v.begin() + r, x);
    }
    I val = std::accumulate(v.begin(), v.end(), I(0));
    if (val > best.score) {
      best = {val, std::move(ops)};
    }
  };
  if (n == 2) {
    run({{0, 2}});
    return best;
  }
  auto spread = [&](std::vector<std::pair<int, int>> ops, int end) {
    std::pair<int, int> other =
        end == 0 ? std::pair<int, int>{n - 2, n} : std::pair<int, int>{0, 2};
    ops.push_back(other);
    ops.push_back(other);
    ops.emplace_back(0, n);
    run(std::move(ops));
  };
  if (n == 3) {
    spread({}, 0);
    spread({}, 2);
    spread({{0, 2}}, 0);
    spread({{1, 3}}, 2);
    return best;
  }
  int i = (int)(std::max_element(a.begin(), a.end()) - a.begin());
  if (i == 0 || i == n - 1) {
    spread({}, i);
  } else if (i >= 2) {
    spread({{0, 2}, {0, 2}, {0, i + 1}}, 0);
  } else {
    spread({{n - 2, n}, {n - 2, n}, {i, n}}, n - 1);
  }
  return best;
}
} // namespace eez::daily
