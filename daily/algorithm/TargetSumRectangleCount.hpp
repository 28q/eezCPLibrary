// https://28q.github.io/eezCPLibrary/daily/algorithm/TargetSumRectangleCount.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TargetSumRectangleCount.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <unordered_map>
namespace eez::daily::board {
inline std::uint64_t target_sum_rectangle_count(const Matrix &a, std::int64_t k) {
  auto [h, w] = detail::shape(a);
  bool nonneg = true;
  for (auto &row : a) {
    for (int x : row) {
      if (x < 0) {
        nonneg = false;
      }
    }
  }
  if (nonneg && k < 0) {
    return 0;
  }
  using L = std::int64_t;
  using U = std::uint64_t;
  int A = std::min(h, w), B = std::max(h, w);
  U ans = 0;
  for (int t = 0; t < A; ++t) {
    std::vector<L> sum(B);
    for (int b = t; b < A; ++b) {
      for (int j = 0; j < B; ++j) {
        sum[j] += h <= w ? a[b][j] : a[j][b];
      }
      if (nonneg) {
        auto le = [&](L x) {
          U n = 0;
          if (x < 0) {
            return n;
          }
          int l = 0;
          L cur = 0;
          for (int j = 0; j < B; ++j) {
            cur += sum[j];
            while (cur > x) {
              cur -= sum[l++];
            }
            n += j + 1 - l;
          }
          return n;
        };
        ans += le(k) - le(k - 1);
      } else {
        L s = 0;
        std::unordered_map<L, int> cnt{{0, 1}};
        for (L v : sum) {
          s += v;
          if (!((k > 0 && s < std::numeric_limits<L>::min() + k) ||
                (k < 0 && s > std::numeric_limits<L>::max() + k))) {
            auto it = cnt.find(s - k);
            if (it != cnt.end()) {
              ans += it->second;
            }
          }
          ++cnt[s];
        }
      }
    }
  }
  return ans;
}
} // namespace eez::daily::board
