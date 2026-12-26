// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixEntryBallPushes.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixEntryBallPushes.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct EntryBallPush {
  bool row;
  int index;
};
inline std::optional<std::vector<EntryBallPush>> prefix_entry_ball_pushes(const Bits &g) {
  auto [h, w] = detail::bits(g);
  std::vector<bool> top(w, true);
  std::vector<EntryBallPush> plan;
  for (int i = 0; i < h; ++i) {
    bool left = true;
    for (int j = 0; j < w; ++j) {
      if (g[i][j] == '0') {
        left = false;
        top[j] = false;
        continue;
      }
      if (left) {
        plan.push_back({true, i});
      } else if (top[j]) {
        plan.push_back({false, j});
      } else {
        return std::nullopt;
      }
    }
  }
  return plan;
}
} // namespace eez::daily::board
