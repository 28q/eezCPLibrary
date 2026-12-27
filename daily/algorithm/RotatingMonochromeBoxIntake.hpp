// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatingMonochromeBoxIntake.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingMonochromeBoxIntake.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> rotating_monochrome_box_intake(const std::vector<int> &a, int m, int k) {
  if (m < 0 || k <= 0) {
    throw std::invalid_argument("invalid boxes");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  std::vector<int> out(n);
  if (!m || !n) {
    return out;
  }
  auto v = a;
  std::sort(v.begin(), v.end());
  v.erase(std::unique(v.begin(), v.end()), v.end());
  std::vector<int> ids, total(v.size()), c(v.size());
  for (int x : a) {
    int id = int(std::lower_bound(v.begin(), v.end(), x) - v.begin());
    ++total[id];
    ids.push_back(id);
  }
  int used = 0, got = 0;
  auto edit = [&](int x, int delta) {
    auto boxes = [&](int count) { return count == 0 ? 0 : 1 + (count - 1) / k; };
    int b = boxes(c[x]);
    c[x] += delta;
    int f = boxes(c[x]);
    used += f - b;
    auto full = [&](int z) { return int(std::min<std::int64_t>(total[x], std::int64_t(z) * k)); };
    got += full(f) - full(b);
  };
  for (int l = 0, r = 0; l < n; ++l) {
    while (r < l + n && used < m) {
      edit(ids[r % n], 1);
      ++r;
    }
    out[l] = got;
    edit(ids[l], -1);
  }
  return out;
}
} // namespace eez::daily
