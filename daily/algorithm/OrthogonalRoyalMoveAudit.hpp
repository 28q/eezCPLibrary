// https://28q.github.io/eezCPLibrary/daily/algorithm/OrthogonalRoyalMoveAudit.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrthogonalRoyalMoveAudit.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
enum class RoyalMoveStatus { illegal_state, illegal_move, not_allowed, go, stop };
struct RoyalMoveAudit {
  RoyalMoveStatus status;
  std::vector<Cell> replies;
};
inline RoyalMoveAudit orthogonal_royal_move_audit(int h, int w, Cell k, Cell q, Cell t) {
  auto inside = [&](Cell p) { return p.r >= 0 && p.r < h && p.c >= 0 && p.c < w; };
  if (!inside(k) || !inside(q) || !inside(t)) {
    throw std::out_of_range("cell");
  }
  if (k == q) {
    return {RoyalMoveStatus::illegal_state, {}};
  }
  bool crosses = std::min(q.r, t.r) <= k.r && k.r <= std::max(q.r, t.r) &&
                 std::min(q.c, t.c) <= k.c && k.c <= std::max(q.c, t.c);
  if (q == t || (q.r != t.r && q.c != t.c) || crosses) {
    return {RoyalMoveStatus::illegal_move, {}};
  }
  if (std::abs(std::int64_t(k.r) - t.r) + std::abs(std::int64_t(k.c) - t.c) == 1) {
    return {RoyalMoveStatus::not_allowed, {}};
  }
  RoyalMoveAudit z{RoyalMoveStatus::go, {}};
  for (int d = 0; d < 4; ++d) {
    Cell p{k.r + detail::dr[d], k.c + detail::dc[d]};
    if (inside(p) && p.r != t.r && p.c != t.c) {
      z.replies.push_back(p);
    }
  }
  if (z.replies.empty()) {
    z.status = RoyalMoveStatus::stop;
  }
  return z;
}
} // namespace eez::daily::board
