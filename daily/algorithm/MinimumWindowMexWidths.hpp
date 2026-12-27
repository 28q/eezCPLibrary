// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumWindowMexWidths.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumWindowMexWidths.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct WidthMexWitness {
  int mex, left;
};
inline std::vector<WidthMexWitness> minimum_window_mex_widths(const std::vector<int> &a) {
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  std::vector<int> last(n + 1, -1), gap(n + 1), start(n + 1);
  auto update = [&](int v, int r) {
    int width = r - last[v] - 1;
    if (width > gap[v]) {
      gap[v] = width;
      start[v] = last[v] + 1;
    }
    last[v] = r;
  };
  for (int i = 0; i < n; ++i) {
    if (a[i] >= 0 && a[i] <= n) {
      update(a[i], i);
    }
  }
  std::vector<WidthMexWitness> res(n);
  int filled = 0;
  for (int v = 0; v <= n && filled < n; ++v) {
    update(v, n);
    while (filled < gap[v]) {
      res[filled++] = {v, start[v]};
    }
  }
  return res;
}
} // namespace eez::daily
