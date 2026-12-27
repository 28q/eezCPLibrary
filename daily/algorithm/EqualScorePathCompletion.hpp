// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualScorePathCompletion.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualScorePathCompletion.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct EqualScoreCompletion {
  std::vector<std::string> board;
  std::int64_t score;
  int free_layers;
};
inline std::optional<EqualScoreCompletion> equal_score_path_completion(std::vector<std::string> a) {
  auto [h, w] = detail::shape(a);
  if (!h || !w) {
    throw std::invalid_argument("empty digit board");
  }
  std::string diag(h + w - 1, '?');
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      auto ch = a[r][c];
      if (ch == '?') {
        continue;
      }
      if (ch < '0' || ch > '9') {
        throw std::invalid_argument("digit");
      }
      if (diag[r + c] != '?' && diag[r + c] != ch) {
        return {};
      }
      diag[r + c] = ch;
    }
  }
  int free = 0;
  std::int64_t sum = 0;
  for (char &ch : diag) {
    if (ch == '?') {
      ++free;
      ch = '0';
    }
    sum += ch - '0';
  }
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      a[r][c] = diag[r + c];
    }
  }
  return EqualScoreCompletion{std::move(a), sum, free};
}
} // namespace eez::daily::board
