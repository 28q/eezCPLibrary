#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedFairGiftContributions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CappedFairGiftContributions.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<std::uint32_t>>
capped_fair_gift_contributions(std::span<const std::uint32_t> cap, std::uint64_t total) {
  std::vector<std::size_t> order(cap.size());
  std::iota(order.begin(), order.end(), std::size_t{0});
  std::sort(order.begin(), order.end(),
            [&](auto i, auto j) { return cap[i] != cap[j] ? cap[i] > cap[j] : i < j; });
  std::vector<std::uint32_t> out(cap.size());
  auto left = total;
  for (auto n = cap.size(); n; --n) {
    auto i = order[n - 1];
    if (left / n >= cap[i]) {
      out[i] = cap[i];
      left -= cap[i];
      continue;
    }
    for (std::size_t j = 0; j < n; ++j) {
      out[order[j]] = static_cast<std::uint32_t>(left / n + (j < left % n));
    }
    left = 0;
    break;
  }
  if (left) {
    return std::nullopt;
  }
  return out;
}
} // namespace eez::daily
