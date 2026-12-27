// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdDealerStoppingPolicy.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdDealerStoppingPolicy.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ThresholdDealerPolicy {
  std::vector<long double> win;
  std::vector<bool> stop;
};
inline ThresholdDealerPolicy threshold_dealer_stopping_policy(int n, int l, int d) {
  if (l < 1 || l > n || d < 1) {
    throw std::invalid_argument("invalid die game");
  }
  if (std::max(n, d) > std::numeric_limits<int>::max() / 4) {
    throw std::length_error("score too large");
  }
  std::vector<long double> reach(l + d), mass(n + 1);
  reach[0] = 1;
  long double active = 1;
  for (int i = 1; i < l + d; ++i) {
    reach[i] = std::clamp(active / d, 0.0L, 1.0L);
    if (i < l) {
      active += reach[i];
    }
    if (i - d >= 0 && i - d < l) {
      active -= reach[i - d];
    }
  }
  long double bust = 0;
  for (int y = l; y < l + d; ++y) {
    if (y > n) {
      bust += reach[y];
    } else {
      mass[y] = reach[y];
    }
  }
  long double less = 0;
  for (auto &x : mass) {
    long double prev = x;
    x = std::clamp(bust + less, 0.0L, 1.0L);
    less += prev;
  }
  ThresholdDealerPolicy out{std::vector<long double>(n + 1), std::vector<bool>(n + 1)};
  long double sum = 0;
  for (int s = n; s >= 0; --s) {
    long double roll = std::clamp(sum / d, 0.0L, 1.0L);
    out.stop[s] = mass[s] >= roll;
    out.win[s] = std::max(mass[s], roll);
    sum += out.win[s];
    if (s + d <= n) {
      sum -= out.win[s + d];
    }
  }
  return out;
}
} // namespace eez::daily
