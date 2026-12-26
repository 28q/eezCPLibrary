#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedJobPeakPartition.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedJobPeakPartition.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct JobPeakPartition {
  std::int64_t cost;
  std::vector<int> ends;
};
inline std::optional<JobPeakPartition> ordered_job_peak_partition(const std::vector<int> &a,
                                                                  int days, bool recover = true) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using L = std::int64_t;
  int n = (int)a.size();
  if (days < 0) {
    throw std::invalid_argument("negative day count");
  }
  if (days > n || (!days && n)) {
    return std::nullopt;
  }
  if (!days) {
    return JobPeakPartition{0, {}};
  }
  constexpr L inf = std::numeric_limits<L>::max();
  std::vector<L> prev(n + 1, inf), cur(n + 1, inf);
  prev[0] = 0;
  std::vector<std::vector<int>> par;
  if (recover) {
    par.assign(days, std::vector<int>(n + 1));
  }
  for (int day = 1; day <= days; ++day) {
    std::fill(cur.begin(), cur.end(), inf);
    std::vector<int> st, origin(n + 1);
    for (int i = day - 1; i < n; ++i) {
      if (prev[i] != inf) {
        cur[i + 1] = prev[i] + a[i];
        origin[i + 1] = i;
      }
      while (!st.empty() && a[st.back()] <= a[i]) {
        int j = st.back();
        st.pop_back();
        L c = cur[j + 1] - a[j] + a[i];
        if (c < cur[i + 1]) {
          cur[i + 1] = c;
          origin[i + 1] = origin[j + 1];
        }
      }
      if (!st.empty() && cur[st.back() + 1] < cur[i + 1]) {
        cur[i + 1] = cur[st.back() + 1];
        origin[i + 1] = origin[st.back() + 1];
      }
      st.push_back(i);
    }
    if (recover) {
      par[day - 1] = std::move(origin);
    }
    prev.swap(cur);
  }
  std::vector<int> e;
  if (recover) {
    int end = n;
    for (int d = days - 1; d >= 0; --d) {
      e.push_back(end);
      end = par[d][end];
    }
    std::reverse(e.begin(), e.end());
  }
  return JobPeakPartition{prev[n], e};
}
} // namespace eez::daily
