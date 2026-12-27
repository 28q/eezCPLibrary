// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncomeConstrainedOffers.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IncomeConstrainedOffers.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct IncomeOfferResult {
  std::int64_t reward = 0, spent = 0;
};
inline IncomeOfferResult income_constrained_offers(const std::vector<std::pair<int, int>> &a,
                                                   int income) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (income < 0) {
    throw std::invalid_argument("negative income");
  }
  using I = std::int64_t;
  I total = 0;
  int fixed = -1;
  bool same = true;
  for (auto [c, h] : a) {
    if (c < 0 || h < 0) {
      throw std::invalid_argument("negative offer");
    }
    if (h > 0) {
      if (fixed < 0) {
        fixed = h;
      } else if (fixed != h) {
        same = false;
      }
    }
    total += h;
  }
  if (fixed < 0) {
    return {};
  }
  if (same) {
    std::priority_queue<int> buy;
    I spent = 0;
    for (int i = 0; i < (int)a.size(); ++i) {
      auto [c, h] = a[i];
      if (!h) {
        continue;
      }
      buy.push(c);
      spent += c;
      if (spent > static_cast<I>(i) * income) {
        spent -= buy.top();
        buy.pop();
      }
    }
    return {static_cast<I>(buy.size()) * fixed, spent};
  }
  if (total > 2000000) {
    throw std::length_error("combined rewards outside dense DP bound");
  }
  const I inf = std::numeric_limits<I>::max();
  std::vector<I> dp(static_cast<int>(total) + 1, inf);
  dp[0] = 0;
  int top = 0;
  for (int i = 0; i < (int)a.size(); ++i) {
    auto [c, h] = a[i];
    if (!h) {
      continue;
    }
    I allowed = static_cast<I>(i) * income;
    for (int j = top; j >= 0; --j) {
      if (dp[j] <= allowed - c) {
        dp[j + h] = std::min(dp[j + h], dp[j] + c);
      }
    }
    top += h;
  }
  for (int j = top; j >= 0; --j) {
    if (dp[j] != inf) {
      return {j, dp[j]};
    }
  }
  return {};
}
} // namespace eez::daily
