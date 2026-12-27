// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedColumnVariationChain.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedColumnVariationChain.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<int> bounded_column_variation_chain(const Matrix &a, std::int64_t limit) {
  auto [h, w] = detail::shape(a);
  if (limit < 0) {
    throw std::invalid_argument("limit");
  }
  if (!w) {
    return {};
  }
  std::vector<int> len(w, 1), pred(w, -1);
  for (int j = 1; j < w; ++j) {
    for (int i = 0; i < j; ++i) {
      if (len[i] + 1 <= len[j]) {
        continue;
      }
      bool ok = true;
      for (int r = 0; r < h; ++r) {
        if (std::abs(std::int64_t(a[r][i]) - a[r][j]) > limit) {
          ok = false;
          break;
        }
      }
      if (ok) {
        len[j] = len[i] + 1;
        pred[j] = i;
      }
    }
  }
  int end = std::max_element(len.begin(), len.end()) - len.begin();
  std::vector<int> answer;
  for (; end >= 0; end = pred[end]) {
    answer.push_back(end);
  }
  std::reverse(answer.begin(), answer.end());
  return answer;
}
} // namespace eez::daily::board
