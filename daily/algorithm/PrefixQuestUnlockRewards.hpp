// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixQuestUnlockRewards.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixQuestUnlockRewards.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct PrefixQuestRewards {
  std::int64_t score;
  int first_count, repeat_index, repeat_count;
};
inline PrefixQuestRewards prefix_quest_unlock_rewards(const std::vector<std::pair<int, int>> &a,
                                                      int limit) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (limit < 0) {
    throw std::invalid_argument("negative limit");
  }
  using I = std::int64_t;
  PrefixQuestRewards best{0, 0, -1, 0};
  I prefix = 0;
  int top = -1;
  for (int i = 0; i < (int)a.size(); ++i) {
    auto [v, w] = a[i];
    if (v < 0 || w < 0) {
      throw std::invalid_argument("negative reward");
    }
    if (i >= limit) {
      continue;
    }
    prefix += v;
    if (top < 0 || a[top].second < w) {
      top = i;
    }
    int repeat = a[top].second ? limit - i - 1 : 0;
    I score = prefix + I(repeat) * a[top].second;
    if (score > best.score) {
      best = {score, i + 1, repeat ? top : -1, repeat};
    }
  }
  return best;
}
} // namespace eez::daily
