#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SkipSetAddStream.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SkipSetAddStream.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <queue>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct SetOrAddStep {
  bool assignment;
  int value;
};
inline std::int64_t skip_set_add_stream(const std::vector<SetOrAddStep> &a, int k,
                                        int initial = 0) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0) {
    throw std::invalid_argument("negative budget");
  }
  std::priority_queue<int> dropped;
  std::int64_t tail = 0, best = std::numeric_limits<std::int64_t>::min();
  for (int i = static_cast<int>(a.size()) - 1; i >= -1; --i) {
    bool set = (i < 0 || a[i].assignment);
    int x = i < 0 ? initial : a[i].value;
    if (set) {
      best = std::max(best, tail + x);
      if (i < 0 || k == 0) {
        break;
      }
      --k;
    } else if (x < 0) {
      dropped.push(x);
    } else {
      tail += x;
    }
    while (static_cast<int>(dropped.size()) > k) {
      tail += dropped.top();
      dropped.pop();
    }
  }
  return best;
}
} // namespace eez::daily
