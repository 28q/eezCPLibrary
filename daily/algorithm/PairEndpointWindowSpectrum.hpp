#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairEndpointWindowSpectrum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PairEndpointWindowSpectrum.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<int> pair_endpoint_window_spectrum(int m,
                                                      const std::vector<std::pair<int, int>> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (m < 0) {
    throw std::invalid_argument("negative line length");
  }
  if (m > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("line too long");
  }
  std::vector<std::vector<int>> ids(m);
  for (int i = 0; i < (int)a.size(); ++i) {
    auto [x, y] = a[i];
    if (x < 0 || x >= m || y < 0 || y >= m) {
      throw std::invalid_argument("invalid endpoint");
    }
    ids[x].push_back(i);
    ids[y].push_back(i);
  }
  std::vector<int> out(m + 1);
  if (a.empty()) {
    for (int d = 1; d <= m; ++d) {
      out[d] = m - d + 1;
    }
    return out;
  }
  std::vector<int> hit(a.size()), diff(m + 2);
  int matched = 0, r = 0;
  for (int l = 0; l < m; ++l) {
    while (r < m && matched < (int)a.size()) {
      for (int id : ids[r++]) {
        matched += !hit[id]++;
      }
    }
    if (matched < (int)a.size()) {
      break;
    }
    ++diff[r - l];
    --diff[m - l + 1];
    for (int id : ids[l]) {
      matched -= !--hit[id];
    }
  }
  for (int d = 1; d <= m; ++d) {
    out[d] = out[d - 1] + diff[d];
  }
  return out;
}
} // namespace eez::daily
