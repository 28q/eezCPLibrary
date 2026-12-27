// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ErasureRunSumSpectrum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ErasureRunSumSpectrum.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> erasure_run_sum_spectrum(const std::vector<int> &a, int limit) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (limit < 0) {
    throw std::invalid_argument("negative limit");
  }
  if (limit > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("limit too large");
  }
  int inf = (int)a.size() + 1;
  std::vector<int> keep(limit + 1, inf), del(keep);
  keep[0] = 0;
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative value");
    }
    std::vector<int> nk(limit + 1, inf), nd(nk);
    for (int j = 0; j <= limit; ++j) {
      nd[j] = std::min(del[j], keep[j] + 1);
      if (x <= limit - j) {
        nk[j + x] = std::min(keep[j], del[j]);
      }
    }
    keep.swap(nk);
    del.swap(nd);
  }
  for (int j = 0; j <= limit; ++j) {
    keep[j] = std::min(keep[j], del[j]);
    if (keep[j] >= inf) {
      keep[j] = -1;
    }
  }
  return keep;
}
} // namespace eez::daily
