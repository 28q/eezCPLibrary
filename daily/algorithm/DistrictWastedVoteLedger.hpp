#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistrictWastedVoteLedger.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistrictWastedVoteLedger.hpp.html
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
struct DistrictVoteLedger {
  struct Row {
    bool a_wins;
    std::uint64_t wasted_a, wasted_b;
  };
  std::vector<Row> district;
  std::uint64_t gap_numerator = 0, total = 0;
};
inline DistrictVoteLedger district_wasted_vote_ledger(
    std::size_t n,
    std::span<const std::tuple<std::size_t, std::uint32_t, std::uint32_t>> precincts) {
  using U = std::uint64_t;
  std::vector<std::pair<U, U>> v(n);
  for (auto [d, a, b] : precincts) {
    auto &z = v.at(d);
    z.first += a;
    z.second += b;
  }
  DistrictVoteLedger out;
  U wa = 0, wb = 0;
  for (auto [a, b] : v) {
    if (a == b) {
      throw std::invalid_argument("tied district");
    }
    auto total = a + b, win = total / 2 + 1;
    bool first = a > b;
    auto x = first ? a - win : a, y = first ? b : b - win;
    out.district.push_back({first, x, y});
    out.total += total;
    wa += x;
    wb += y;
  }
  out.gap_numerator = wa >= wb ? wa - wb : wb - wa;
  return out;
}
} // namespace eez::daily
