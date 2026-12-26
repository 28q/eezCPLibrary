#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GroupedQuotaRepayment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GroupedQuotaRepayment.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::uint64_t> grouped_quota_repayment(std::uint64_t amount,
                                                            std::uint64_t days,
                                                            std::uint64_t minimum,
                                                            std::uint64_t cap) {
  if (!minimum) {
    throw std::invalid_argument("positive minimum required");
  }
  if (!cap || (amount && !days)) {
    return std::nullopt;
  }
  if (!amount) {
    return cap;
  }
  auto ok = [&](std::uint64_t x) {
    auto left = amount, time = days;
    while (left && time) {
      auto y = left / x;
      if (y <= minimum) {
        return left / minimum + (left % minimum != 0) <= time;
      }
      auto same = (left - y * x) / y + 1;
      auto take = std::min(same, time);
      left -= take * y;
      time -= take;
    }
    return !left;
  };
  std::uint64_t lo = 1, hi = cap;
  while (lo < hi) {
    auto delta = hi - lo, m = lo + delta / 2 + delta % 2;
    if (ok(m)) {
      lo = m;
    } else {
      hi = m - 1;
    }
  }
  return lo;
}
} // namespace eez::daily
