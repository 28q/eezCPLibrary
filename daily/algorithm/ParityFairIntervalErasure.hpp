#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParityFairIntervalErasure.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ParityFairIntervalErasure.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct FairIntervalErasure {
  std::int64_t count;
  int single_count;
  std::optional<std::pair<int, int>> shortest;
};
inline FairIntervalErasure parity_fair_interval_erasure(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using L = std::int64_t;
  int n = (int)a.size();
  std::vector<L> pre(n + 1);
  for (int i = 0; i < n; ++i) {
    pre[i + 1] = pre[i] + (i % 2 ? -L(a[i]) : L(a[i]));
  }
  std::array<std::map<L, std::pair<int, int>>, 2> seen;
  seen[0][0] = {1, 0};
  FairIntervalErasure out{0, 0, std::nullopt};
  for (int r = 1; r <= n; ++r) {
    L s = pre[n] - pre[r];
    for (int p = 0; p < 2; ++p) {
      L need = p == (r & 1) ? -s : s;
      auto it = seen[p].find(need);
      if (it == seen[p].end()) {
        continue;
      }
      auto [cnt, l] = it->second;
      out.count += cnt;
      if (l + 1 == r) {
        ++out.single_count;
      }
      if (!out.shortest || r - l < out.shortest->second - out.shortest->first) {
        out.shortest = std::pair(l, r);
      }
    }
    auto &v = seen[r & 1][pre[r]];
    ++v.first;
    v.second = r;
  }
  return out;
}
} // namespace eez::daily
