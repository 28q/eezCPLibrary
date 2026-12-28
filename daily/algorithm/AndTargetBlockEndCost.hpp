// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AndTargetBlockEndCost.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AndTargetBlockEndCost.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct AndTargetCuts {
  std::int64_t cost;
  std::vector<int> ends;
};
inline std::optional<AndTargetCuts> and_target_block_end_cost(const std::vector<int> &a,
                                                              const std::vector<int> &target) {
  using I = std::int64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative value");
    }
  }
  for (int x : target) {
    if (x < 0) {
      throw std::invalid_argument("negative AND target");
    }
  }
  if (target.size() > a.size()) {
    return std::nullopt;
  }
  int n = int(a.size()), m = int(target.size());
  constexpr I inf = std::numeric_limits<I>::max();
  std::vector<I> dp(n + 1, inf);
  dp[0] = 0;
  std::vector<std::vector<int>> par(m, std::vector<int>(n + 1, -1));
  struct E {
    int mask;
    I cost;
    int cut;
  };
  for (int j = 0; j < m; ++j) {
    std::vector<I> nd(n + 1, inf);
    std::vector<E> old;
    for (int i = 0; i < n; ++i) {
      std::vector<E> cur;
      auto add = [&](int mask, I cost, int cut) {
        if (!cur.empty() && cur.back().mask == mask) {
          if (cost < cur.back().cost) {
            cur.back() = {mask, cost, cut};
          }
        } else {
          cur.push_back({mask, cost, cut});
        }
      };
      if (dp[i] != inf) {
        add(a[i], dp[i], i);
      }
      for (auto [mask, cost, cut] : old) {
        add(mask & a[i], cost, cut);
      }
      for (auto [mask, cost, cut] : cur) {
        if (mask == target[j]) {
          nd[i + 1] = cost + a[i];
          par[j][i + 1] = cut;
        }
      }
      old.swap(cur);
    }
    dp.swap(nd);
  }
  if (dp[n] == inf) {
    return std::nullopt;
  }
  AndTargetCuts result{dp[n], std::vector<int>(m)};
  for (int j = m, r = n; j-- > 0;) {
    result.ends[j] = r;
    r = par[j][r];
  }
  return result;
}
} // namespace eez::daily
