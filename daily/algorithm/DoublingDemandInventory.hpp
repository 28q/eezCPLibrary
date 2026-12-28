#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoublingDemandInventory.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DoublingDemandInventory.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
struct DoublingDemandResult {
  std::optional<std::size_t> first_shortage;
  std::uint32_t final_residue;
};
inline DoublingDemandResult doubling_demand_inventory(std::span<const std::uint64_t> use,
                                                      std::uint64_t initial, std::uint32_t mod) {
  if (!mod) {
    throw std::invalid_argument("positive modulus required");
  }
  std::uint64_t h = 0;
  for (auto d : use) {
    h = std::max(h, d);
  }
  auto x = std::min(h, initial);
  std::uint64_t r = initial % mod;
  for (std::size_t i = 0; i < use.size(); ++i) {
    auto d = use[i];
    if (x < d / 2 + (d & 1)) {
      return {i, 0};
    }
    if (x >= d) {
      x += std::min(h - x, x - d);
    } else {
      x -= d - x;
    }
    r = (2 * r + mod - d % mod) % mod;
  }
  return {std::nullopt, static_cast<std::uint32_t>(r)};
}
} // namespace eez::daily
