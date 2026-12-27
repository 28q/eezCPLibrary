// https://28q.github.io/eezCPLibrary/daily/algorithm/WildcardMonotoneTrailUnion.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WildcardMonotoneTrailUnion.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct MonotoneTrailUnion {
  std::uint64_t count;
  std::vector<std::pair<int, int>> rows;
};
inline std::optional<MonotoneTrailUnion> wildcard_monotone_trail_union(int h, int w,
                                                                       const std::string &word) {
  if (h < 1 || w < 1 || word.size() != std::uint64_t(h) + w - 2 ||
      word.size() > std::size_t(INT32_MAX - 1)) {
    throw std::invalid_argument("trail dimensions");
  }
  int d = 0, z = 0;
  for (char ch : word) {
    if (ch == 'D') {
      ++d;
    } else if (ch == '?') {
      ++z;
    } else if (ch != 'R') {
      throw std::invalid_argument("trail symbol");
    }
  }
  int need = h - 1 - d;
  if (need < 0 || need > z) {
    return {};
  }
  MonotoneTrailUnion out{1, {{0, 0}}};
  int q = 0, forced = 0;
  for (char ch : word) {
    q += ch == '?';
    forced += ch == 'D';
    int l = forced + std::max(0, need - (z - q)), r = forced + std::min(q, need);
    out.rows.emplace_back(l, r);
    out.count += r - l + 1;
  }
  return out;
}
} // namespace eez::daily::board
