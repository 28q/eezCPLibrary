// https://28q.github.io/eezCPLibrary/daily/algorithm/CuboidMultiplicityVolumeProfile.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CuboidMultiplicityVolumeProfile.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
#include "../geometry/BoxUnionVolume.hpp"
namespace eez::daily::board {
inline std::vector<std::uint64_t>
cuboid_multiplicity_volume_profile(const std::vector<eez::daily::AxisAlignedBox3> &boxes) {
  using I = std::int64_t;
  using U = std::uint64_t;
  if (boxes.size() > 1000000) {
    throw std::length_error("box count");
  }
  std::vector<U> ans(boxes.size() + 1);
  std::array<std::vector<I>, 3> ax;
  for (auto b : boxes) {
    std::array<I, 3> l{b.xl, b.yl, b.zl}, r{b.xr, b.yr, b.zr};
    for (int d = 0; d < 3; ++d) {
      if (l[d] > r[d]) {
        throw std::invalid_argument("reversed box");
      }
    }
    if (b.xl == b.xr || b.yl == b.yr || b.zl == b.zr) {
      continue;
    }
    for (int d = 0; d < 3; ++d) {
      ax[d].push_back(l[d]);
      ax[d].push_back(r[d]);
    }
  }
  if (ax[0].empty()) {
    return ans;
  }
  std::array<int, 3> size;
  int V = 1;
  for (int d = 0; d < 3; ++d) {
    auto &v = ax[d];
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
    if (v.size() > std::size_t(4000000 / V)) {
      throw std::length_error("compressed coordinates");
    }
    size[d] = v.size();
    V *= size[d];
  }
  auto idx = [&](int x, int y, int z) { return (x * size[1] + y) * size[2] + z; };
  std::vector<int> freq(V);
  for (auto b : boxes) {
    if (b.xl == b.xr || b.yl == b.yr || b.zl == b.zr) {
      continue;
    }
    std::array<I, 3> l{b.xl, b.yl, b.zl}, r{b.xr, b.yr, b.zr};
    std::array<int, 3> p, q;
    for (int d = 0; d < 3; ++d) {
      p[d] = std::lower_bound(ax[d].begin(), ax[d].end(), l[d]) - ax[d].begin();
      q[d] = std::lower_bound(ax[d].begin(), ax[d].end(), r[d]) - ax[d].begin();
    }
    for (unsigned m = 0; m < 8; ++m) {
      freq[idx(m & 1 ? q[0] : p[0], m & 2 ? q[1] : p[1], m & 4 ? q[2] : p[2])] +=
          (std::popcount(m) % 2 ? -1 : 1);
    }
  }
  for (int axis = 0; axis < 3; ++axis) {
    for (int x = 0; x < size[0]; ++x) {
      for (int y = 0; y < size[1]; ++y) {
        for (int z = 0; z < size[2]; ++z) {
          if ((axis == 0 && x) || (axis == 1 && y) || (axis == 2 && z)) {
            freq[idx(x, y, z)] += freq[idx(x - (axis == 0), y - (axis == 1), z - (axis == 2))];
          }
        }
      }
    }
  }
  constexpr U hi = std::numeric_limits<U>::max();
  for (int x = 0; x + 1 < size[0]; ++x) {
    for (int y = 0; y + 1 < size[1]; ++y) {
      for (int z = 0; z + 1 < size[2]; ++z) {
        int k = freq[idx(x, y, z)];
        if (!k) {
          continue;
        }
        U v = 1;
        std::array<int, 3> at{x, y, z};
        for (int d = 0; d < 3; ++d) {
          U len = U(ax[d][at[d] + 1]) - U(ax[d][at[d]]);
          if (v > hi / len) {
            throw std::overflow_error("volume");
          }
          v *= len;
        }
        if (hi - ans[k] < v) {
          throw std::overflow_error("volume");
        }
        ans[k] += v;
      }
    }
  }
  for (std::size_t i = boxes.size(); i > 1; --i) {
    if (hi - ans[i - 1] < ans[i]) {
      throw std::overflow_error("volume");
    }
    ans[i - 1] += ans[i];
  }
  return ans;
}
} // namespace eez::daily::board
