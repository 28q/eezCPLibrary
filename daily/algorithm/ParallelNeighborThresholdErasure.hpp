#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelNeighborThresholdErasure.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelNeighborThresholdErasure.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ThresholdErasureRounds {
  std::vector<std::vector<int>> rounds;
  std::vector<int> survivors;
};
inline ThresholdErasureRounds parallel_neighbor_threshold_erasure(const std::vector<int> &a,
                                                                  const std::vector<int> &tol) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.size() != tol.size()) {
    throw std::invalid_argument("different lengths");
  }
  int n = static_cast<int>(a.size());
  std::vector<int> l(n), r(n), cand(n);
  std::vector<bool> alive(n, true);
  std::vector<int> seen(n, -1);
  for (int i = 0; i < n; ++i) {
    if (a[i] < 0 || tol[i] < 0) {
      throw std::invalid_argument("negative weight");
    }
    l[i] = i - 1;
    r[i] = i + 1;
    cand[i] = i;
  }
  ThresholdErasureRounds out;
  while (!cand.empty()) {
    std::vector<int> gone, next;
    for (int i : cand) {
      auto w = (l[i] >= 0 ? std::int64_t(a[l[i]]) : 0) + (r[i] < n ? std::int64_t(a[r[i]]) : 0);
      if (w > tol[i]) {
        gone.push_back(i);
      }
    }
    if (gone.empty()) {
      break;
    }
    for (int i : gone) {
      alive[i] = false;
    }
    int round = static_cast<int>(out.rounds.size());
    for (int i : gone) {
      for (int j : {l[i], r[i]}) {
        if (j >= 0 && j < n && alive[j] && seen[j] != round) {
          seen[j] = round;
          next.push_back(j);
        }
      }
      if (l[i] >= 0) {
        r[l[i]] = r[i];
      }
      if (r[i] < n) {
        l[r[i]] = l[i];
      }
    }
    out.rounds.push_back(std::move(gone));
    cand.swap(next);
  }
  for (int i = 0; i < n; ++i) {
    if (alive[i]) {
      out.survivors.push_back(i);
    }
  }
  return out;
}
} // namespace eez::daily
