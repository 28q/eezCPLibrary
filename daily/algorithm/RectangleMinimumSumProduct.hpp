// https://28q.github.io/eezCPLibrary/daily/algorithm/RectangleMinimumSumProduct.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangleMinimumSumProduct.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t rectangle_minimum_sum_product(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  for (auto &row : a) {
    for (int x : row) {
      if (x < 0) {
        throw std::invalid_argument("negative entries");
      }
    }
  }
  int H = std::min(h, w), W = std::max(h, w);
  using L = std::int64_t;
  L ans = 0;
  for (int t = 0; t < H; ++t) {
    std::vector<int> low(W, std::numeric_limits<int>::max()), left(W), st;
    std::vector<L> sum(W), p(W + 1);
    for (int b = t; b < H; ++b) {
      st.clear();
      for (int j = 0; j < W; ++j) {
        int x = h <= w ? a[b][j] : a[j][b];
        low[j] = std::min(low[j], x);
        sum[j] += x;
        p[j + 1] = p[j] + sum[j];
        while (!st.empty() && low[st.back()] >= low[j]) {
          st.pop_back();
        }
        left[j] = st.empty() ? 0 : st.back() + 1;
        st.push_back(j);
      }
      st.clear();
      for (int j = W - 1; j >= 0; --j) {
        while (!st.empty() && low[st.back()] >= low[j]) {
          st.pop_back();
        }
        int end = st.empty() ? W : st.back();
        L s = p[end] - p[left[j]];
        if (low[j] && s > std::numeric_limits<L>::max() / low[j]) {
          throw std::overflow_error("rectangle product");
        }
        ans = std::max(ans, s * low[j]);
        st.push_back(j);
      }
    }
  }
  return ans;
}
} // namespace eez::daily::board
