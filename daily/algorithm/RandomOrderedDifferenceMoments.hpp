// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RandomOrderedDifferenceMoments.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RandomOrderedDifferenceMoments.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
namespace eez::daily {
struct DifferenceMoments {
  int sum_square = 0, squares_sum = 0;
};
inline std::vector<DifferenceMoments> random_ordered_difference_moments(const std::vector<int> &a) {
  using I = std::int64_t;
  constexpr I M = 998244353;
  if (a.empty() || a.size() >= M) {
    throw std::invalid_argument("invalid size");
  }
  int n = int(a.size());
  I sum = 0, sq = 0;
  for (int v : a) {
    I x = (I(v) % M + M) % M;
    sum = (sum + x) % M;
    sq = (sq + x * x) % M;
  }
  std::vector<I> inv(n + 1);
  inv[1] = 1;
  for (int j = 2; j <= n; ++j) {
    inv[j] = M - M / j * inv[M % j] % M;
  }
  std::vector<DifferenceMoments> out(n + 1);
  out[n] = {int(sum * sum % M), int(sq)};
  for (int j = n; j >= 2; --j) {
    I s = out[j].sum_square, u = out[j].squares_sum, d = (u - s + M) % M;
    out[j - 1] = {int((s + 4 * inv[j] % M * d) % M),
                  int((u + 2 * inv[j] % M * inv[j - 1] % M * d) % M)};
  }
  return out;
}
} // namespace eez::daily
