// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedBracketRatingProbabilities.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedBracketRatingProbabilities.hpp.html
#pragma once
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::vector<long double>>
fixed_bracket_rating_probabilities(const std::vector<int> &rating) {
  if (rating.empty() || !std::has_single_bit(rating.size())) {
    throw std::invalid_argument("power of two bracket required");
  }
  if (rating.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("bracket too long");
  }
  int n = int(rating.size());
  std::vector<std::vector<long double>> rounds(1, std::vector<long double>(n, 1));
  for (int w = 1; w < n; w *= 2) {
    std::vector<long double> next(n);
    auto &old = rounds.back();
    for (int l = 0; l < n; l += 2 * w) {
      for (int i = l; i < l + w; ++i) {
        for (int j = l + w; j < l + 2 * w; ++j) {
          long double d = (static_cast<long double>(rating[i]) - rating[j]) / 400;
          long double z = std::pow(10.0L, -std::abs(d));
          long double large = 1 / (1 + z), small = z / (1 + z), mass = old[i] * old[j];
          next[i] += mass * (d >= 0 ? large : small);
          next[j] += mass * (d >= 0 ? small : large);
        }
      }
    }
    rounds.push_back(std::move(next));
  }
  return rounds;
}
} // namespace eez::daily
