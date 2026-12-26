#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTrackRisePartition.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTrackRisePartition.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct TwoTrackRisePlan {
  int rises;
  std::vector<int> track;
};
inline TwoTrackRisePlan two_track_rise_partition(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::array<std::int64_t, 2> ends{std::numeric_limits<std::int64_t>::max(),
                                   std::numeric_limits<std::int64_t>::max()};
  TwoTrackRisePlan out{0, {}};
  out.track.reserve(a.size());
  for (int v : a) {
    int small = (ends[0] <= ends[1] ? 0 : 1), large = 1 - small;
    int slot = (ends[small] >= v || ends[large] < v) ? small : large;
    out.rises += ends[slot] < v;
    ends[slot] = v;
    out.track.push_back(slot);
  }
  return out;
}
} // namespace eez::daily
