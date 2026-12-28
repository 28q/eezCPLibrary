// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedParityXorWindow.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedParityXorWindow.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
#include <map>
#include <utility>
#include <optional>
namespace eez::daily {
inline std::optional<std::pair<int, int>>
balanced_parity_xor_window(const std::vector<std::uint32_t> &a, std::uint32_t target_xor = 0,
                           int even_minus_odd = 0) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::map<std::pair<std::uint32_t, std::int64_t>, int> first;
  first[{0, 0}] = 0;
  std::int64_t bal = 0;
  std::uint32_t xr = 0;
  std::optional<std::pair<int, int>> best;
  for (int r = 1; r <= int(a.size()); ++r) {
    xr ^= a[r - 1];
    bal += a[r - 1] % 2 ? -1 : 1;
    auto it = first.find({xr ^ target_xor, bal - even_minus_odd});
    if (it != first.end() && (!best || r - it->second > best->second - best->first)) {
      best = {it->second, r};
    }
    first.try_emplace({xr, bal}, r);
  }
  return best;
}
} // namespace eez::daily
