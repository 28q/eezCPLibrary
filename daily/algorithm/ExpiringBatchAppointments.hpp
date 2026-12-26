#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExpiringBatchAppointments.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExpiringBatchAppointments.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct AppointmentBatch {
  int left, right;
  std::int64_t opened;
};
inline std::vector<AppointmentBatch>
expiring_batch_appointments(const std::vector<int> &a, int capacity, int lifetime, int wait) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (capacity <= 0 || lifetime < 0 || wait < 0 || !std::is_sorted(a.begin(), a.end())) {
    throw std::invalid_argument("invalid appointment settings");
  }
  int n = (int)a.size();
  std::vector<AppointmentBatch> out;
  for (int i = 0; i < n;) {
    std::int64_t open = std::int64_t(a[i]) + wait;
    int j = i;
    while (j < n && j - i < capacity && a[j] <= open + lifetime) {
      ++j;
    }
    out.push_back({i, j, open});
    i = j;
  }
  return out;
}
} // namespace eez::daily
