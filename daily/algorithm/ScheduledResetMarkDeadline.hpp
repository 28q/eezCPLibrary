// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScheduledResetMarkDeadline.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ScheduledResetMarkDeadline.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<int> scheduled_reset_mark_deadline(const std::vector<int> &a,
                                                        const std::vector<int> &cal) {
  using I = std::int64_t;
  if (std::max(a.size(), cal.size()) > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("calendar too long");
  }
  int n = int(a.size()), d = int(cal.size());
  I baseline = n;
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative counter");
    }
    baseline += x;
  }
  std::vector<int> first(n, d);
  for (int t = 0; t < d; ++t) {
    int i = cal[t];
    if (i < -1 || i >= n) {
      throw std::out_of_range("calendar item");
    }
    if (i >= 0) {
      first[i] = std::min(first[i], t);
    }
  }
  auto possible = [&](int L) {
    I gain = 0;
    std::priority_queue<int, std::vector<int>, std::greater<int>> used;
    for (int i = L - 1; i >= 0; --i) {
      int j = cal[i];
      if (j >= 0 && first[j] == i && a[j] > 1) {
        int w = a[j] - 1;
        used.push(w);
        gain += w;
      }
      if (int(used.size()) > (L - i) / 2) {
        gain -= used.top();
        used.pop();
      }
    }
    return baseline - gain <= L;
  };
  if (!possible(d)) {
    return std::nullopt;
  }
  int l = 0, r = d;
  while (l < r) {
    int mid = l + (r - l) / 2;
    if (possible(mid)) {
      r = mid;
    } else {
      l = mid + 1;
    }
  }
  return l;
}
} // namespace eez::daily
