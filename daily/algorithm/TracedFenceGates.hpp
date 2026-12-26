// https://28q.github.io/eezCPLibrary/daily/algorithm/TracedFenceGates.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TracedFenceGates.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <set>
#include <string_view>
namespace eez::daily::board {
inline std::size_t traced_fence_gates(std::string_view path) {
  using P = std::pair<std::int64_t, std::int64_t>;
  if (path.size() > static_cast<std::size_t>(std::numeric_limits<std::int64_t>::max())) {
    throw std::length_error("path");
  }
  P at{};
  std::set<P> visited{at};
  std::set<std::pair<P, P>> edges;
  std::size_t count = 0;
  for (char x : path) {
    auto next = at;
    switch (x) {
    case 'N':
      ++next.first;
      break;
    case 'S':
      --next.first;
      break;
    case 'E':
      ++next.second;
      break;
    case 'W':
      --next.second;
      break;
    default:
      throw std::invalid_argument("move");
    }
    auto canonical = std::minmax(at, next);
    bool fresh = edges.emplace(canonical.first, canonical.second).second;
    bool old = !visited.insert(next).second;
    if (fresh && old) {
      ++count;
    }
    at = next;
  }
  return count;
}
} // namespace eez::daily::board
