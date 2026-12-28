// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedBottleExchangePlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedBottleExchangePlan.hpp.html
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
struct BottleExchangePlan {
  std::uint64_t exchanges, remaining;
  std::vector<std::uint64_t> times;
};
inline BottleExchangePlan
repeated_bottle_exchange_plan(std::uint64_t held, const std::vector<std::pair<int, int>> &offers) {
  using U = std::uint64_t;
  if (offers.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many offers");
  }
  for (auto [need, back] : offers) {
    if (need <= 0 || back < 0 || need <= back) {
      throw std::invalid_argument("exchange must consume net positive bottles");
    }
  }
  std::vector<int> order(offers.size());
  std::iota(order.begin(), order.end(), 0);
  std::sort(order.begin(), order.end(), [&](int i, int j) {
    auto [a, b] = offers[i];
    auto [c, d] = offers[j];
    return std::pair{a - b, a} < std::pair{c - d, c};
  });
  BottleExchangePlan out{0, held, std::vector<U>(offers.size())};
  for (int i : order) {
    auto [a, b] = offers[i];
    U fee = U(a - b);
    if (out.remaining < U(a)) {
      continue;
    }
    U num = (out.remaining - U(a)) / fee + 1;
    out.times[i] = num;
    out.remaining -= num * fee;
    out.exchanges += num;
  }
  return out;
}
} // namespace eez::daily
