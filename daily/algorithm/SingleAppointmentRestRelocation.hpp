// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleAppointmentRestRelocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleAppointmentRestRelocation.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct RestRelocation {
  int rest, index, new_day;
};
inline RestRelocation single_appointment_rest_relocation(const std::vector<int> &a, int horizon) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.empty() || horizon < 1) {
    throw std::invalid_argument("empty or invalid horizon");
  }
  int n = (int)a.size(), old = 0, minrest = horizon, pos = 0;
  for (int i = 0; i < n; ++i) {
    if (a[i] <= old || a[i] > horizon) {
      throw std::invalid_argument("not increasing or outside horizon");
    }
    int gap = a[i] - old - 1;
    if (gap < minrest) {
      minrest = gap;
      pos = i;
    }
    old = a[i];
  }
  RestRelocation best{minrest, -1, -1};
  for (int rm : {pos, pos - 1}) {
    if (rm >= 0) {
      std::vector<int> v{0};
      for (int i = 0; i < n; ++i) {
        if (i != rm) {
          v.push_back(a[i]);
        }
      }
      int m = (int)v.size() - 1;
      std::vector<int> pre(m + 1, horizon), suf(m + 1, horizon);
      for (int i = 0; i < m; ++i) {
        pre[i + 1] = std::min(pre[i], v[i + 1] - v[i] - 1);
      }
      for (int i = m - 1; i >= 0; --i) {
        suf[i] = std::min(suf[i + 1], v[i + 1] - v[i] - 1);
      }
      for (int i = 0; i < m; ++i) {
        if (v[i + 1] - v[i] >= 2) {
          int mid = v[i] + (v[i + 1] - v[i]) / 2;
          int r = std::min({pre[i], suf[i + 1], mid - v[i] - 1, v[i + 1] - mid - 1});
          if (r > best.rest) {
            best = {r, rm, mid};
          }
        }
      }
      if (v.back() < horizon) {
        int r = std::min(pre[m], horizon - v.back() - 1);
        if (r > best.rest) {
          best = {r, rm, horizon};
        }
      }
    }
  }
  return best;
}
} // namespace eez::daily
