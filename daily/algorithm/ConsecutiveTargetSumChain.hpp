// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveTargetSumChain.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveTargetSumChain.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<int>>
consecutive_target_sum_chain(const std::vector<int> &a, const std::vector<std::int64_t> &targets) {
  using I = std::int64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2) ||
      targets.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("chain too long");
  }
  int n = int(a.size()), K = int(targets.size());
  if (!K) {
    return std::vector<int>{0};
  }
  if (K > n) {
    return std::nullopt;
  }
  std::vector<I> p(n + 1);
  for (int i = 0; i < n; ++i) {
    p[i + 1] = p[i] + a[i];
  }
  std::vector<std::vector<int>> take(K, std::vector<int>(n + 1, -1));
  std::vector<unsigned char> ok(n + 1, 1);
  for (int j = K - 1; j >= 0; --j) {
    std::map<I, int> next;
    std::vector<unsigned char> can(n + 1);
    I d = targets[j];
    for (int i = n - 1; i >= 0; --i) {
      if (ok[i + 1]) {
        next[p[i + 1]] = i + 1;
      }
      if ((d > 0 && p[i] > std::numeric_limits<I>::max() - d) ||
          (d < 0 && p[i] < std::numeric_limits<I>::min() - d)) {
        continue;
      }
      auto pos = next.find(p[i] + d);
      if (pos != next.end()) {
        can[i] = 1;
        take[j][i] = pos->second;
      }
    }
    ok.swap(can);
  }
  int st = 0;
  while (st <= n && !ok[st]) {
    ++st;
  }
  if (st > n) {
    return std::nullopt;
  }
  std::vector<int> v{st};
  for (int j = 0; j < K; ++j) {
    v.push_back(take[j][v.back()]);
  }
  return v;
}
} // namespace eez::daily
