// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MirroredCommonSumRepairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MirroredCommonSumRepairs.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct MirroredSumRepair {
  std::int64_t target = 2;
  int edits = 0;
  std::vector<int> result;
};
inline MirroredSumRepair mirrored_common_sum_repairs(const std::vector<int> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  if (k < 1 || a.size() % 2) {
    throw std::invalid_argument("bound or odd length");
  }
  int n = (int)a.size();
  std::map<I, int> changes;
  changes[2] = 0;
  for (int i = 0; i < n / 2; ++i) {
    I x = a[i], y = a[n - 1 - i];
    if (x < 1 || x > k || y < 1 || y > k) {
      throw std::invalid_argument("entry out of range");
    }
    --changes[std::min(x, y) + 1];
    ++changes[std::max(x, y) + k + 1];
    --changes[x + y];
    ++changes[x + y + 1];
  }
  MirroredSumRepair out;
  out.result = a;
  out.edits = n + 1;
  int cnt = n;
  for (auto [p, delta] : changes) {
    cnt += delta;
    if (p <= 2 * static_cast<I>(k) && cnt < out.edits) {
      out.edits = cnt;
      out.target = p;
    }
  }
  for (int i = 0; i < n / 2; ++i) {
    int &x = out.result[i];
    int &y = out.result[n - 1 - i];
    I z = out.target;
    if (static_cast<I>(x) + y == z) {
      continue;
    }
    if (1 <= z - x && z - x <= k) {
      y = static_cast<int>(z - x);
    } else if (1 <= z - y && z - y <= k) {
      x = static_cast<int>(z - y);
    } else {
      x = static_cast<int>(std::max<I>(1, z - k));
      y = static_cast<int>(z - x);
    }
  }
  return out;
}
} // namespace eez::daily
