// https://28q.github.io/eezCPLibrary/daily/algorithm/SlidingDistinctValueGap.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SlidingDistinctValueGap.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <set>
#include <iterator>
namespace eez::daily::board {
inline std::vector<std::vector<std::int64_t>> sliding_distinct_value_gap(const Matrix &a, int k) {
  auto [h, w] = detail::shape(a);
  if (k <= 0) {
    throw std::invalid_argument("window");
  }
  if (k > h || k > w) {
    return {};
  }
  using I = std::int64_t;
  std::vector<std::vector<I>> ans(h - k + 1, std::vector<I>(w - k + 1));
  for (int r = 0; r <= h - k; ++r) {
    std::map<int, int> freq;
    std::multiset<I> gaps;
    auto change = [&](int x, bool plus) {
      auto it = freq.lower_bound(x);
      if (plus && it != freq.end() && it->first == x) {
        ++it->second;
        return;
      }
      if (!plus && --it->second > 0) {
        return;
      }
      auto right = plus ? it : std::next(it);
      auto gap = [&](I len, bool add) {
        if (add) {
          gaps.insert(len);
        } else {
          gaps.erase(gaps.find(len));
        }
      };
      if (it != freq.begin()) {
        int left = std::prev(it)->first;
        gap(I(x) - left, plus);
        if (right != freq.end()) {
          gap(I(right->first) - left, !plus);
        }
      }
      if (right != freq.end()) {
        gap(I(right->first) - x, plus);
      }
      if (plus) {
        freq.emplace_hint(it, x, 1);
      } else {
        freq.erase(it);
      }
    };
    for (int c = 0; c < w; ++c) {
      for (int y = r; y < r + k; ++y) {
        if (c >= k) {
          change(a[y][c - k], false);
        }
        change(a[y][c], true);
      }
      if (c >= k - 1) {
        ans[r][c - k + 1] = gaps.empty() ? 0 : *gaps.begin();
      }
    }
  }
  return ans;
}
} // namespace eez::daily::board
