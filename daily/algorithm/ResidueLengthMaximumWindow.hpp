// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResidueLengthMaximumWindow.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ResidueLengthMaximumWindow.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ResidueLengthWindow {
  std::int64_t sum;
  int l, r;
};
inline std::optional<ResidueLengthWindow> residue_length_maximum_window(const std::vector<int> &a,
                                                                        int mod, int residue = 0) {
  if (mod < 1 || residue < 0 || residue >= mod) {
    throw std::invalid_argument("invalid length residue");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  using I = std::int64_t;
  struct P {
    I sum = 0;
    int pos = -1;
  };
  std::vector<P> prior(std::min<std::int64_t>(I(n) + 1, mod));
  prior[0] = {0, 0};
  I sum = 0;
  std::optional<ResidueLengthWindow> ans;
  for (int r = 1; r <= n; ++r) {
    sum += a[r - 1];
    int j = int((I(r) - residue + mod) % mod);
    if (j < int(prior.size()) && prior[j].pos >= 0) {
      auto p = prior[j];
      auto s = sum - p.sum;
      if (!ans || s > ans->sum) {
        ans = ResidueLengthWindow{s, p.pos, r};
      }
    }
    auto &cur = prior[r % mod];
    if (cur.pos < 0 || sum < cur.sum) {
      cur = {sum, r};
    }
  }
  return ans;
}
} // namespace eez::daily
