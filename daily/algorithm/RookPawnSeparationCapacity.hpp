// https://28q.github.io/eezCPLibrary/daily/algorithm/RookPawnSeparationCapacity.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RookPawnSeparationCapacity.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::int64_t> rook_pawn_capacity(int n, int rooks) {
  if (n < 0 || rooks < 0) {
    throw std::invalid_argument("piece counts");
  }
  if (rooks > n) {
    return {};
  }
  int free = n - rooks;
  return std::int64_t(free) * std::min(free, n / 2 + n % 2);
}
struct RookPawnLayout {
  std::vector<Cell> rooks, pawns;
};
inline std::optional<RookPawnLayout> rook_pawn_layout(int n, int a, std::int64_t b,
                                                      std::size_t cap = 200000) {
  auto v = rook_pawn_capacity(n, a);
  if (b < 0) {
    throw std::invalid_argument("pawn count");
  }
  if (!v || b > *v) {
    return {};
  }
  if (std::uint64_t(a) + std::uint64_t(b) > cap) {
    throw std::length_error("piece output");
  }
  int f = n - a, p = std::min(f, n / 2 + n % 2);
  RookPawnLayout out;
  for (int r = 0; int(out.rooks.size()) < a; ++r) {
    if (r % 2 == 0 && r / 2 < p) {
      continue;
    }
    out.rooks.push_back({r, int(out.rooks.size())});
  }
  for (int c = a; c < n && b; ++c) {
    for (int j = 0; j < p && b; ++j) {
      out.pawns.push_back({2 * j, c});
      --b;
    }
  }
  return out;
}
} // namespace eez::daily::board
