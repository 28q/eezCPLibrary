// https://28q.github.io/eezCPLibrary/daily/algorithm/CuboidFaceContacts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CuboidFaceContacts.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
#include "../geometry/BoxUnionVolume.hpp"
namespace eez::daily::board {
struct CuboidContact {
  int a, b, area;
};
inline std::vector<CuboidContact>
cuboid_face_contacts(const std::vector<eez::daily::AxisAlignedBox3> &boxes) {
  if (boxes.empty()) {
    return {};
  }
  if (boxes.size() > 4000000) {
    throw std::length_error("box count");
  }
  using I = std::int64_t;
  using U = std::uint64_t;
  std::array<I, 3> lo{boxes[0].xl, boxes[0].yl, boxes[0].zl}, hi = lo;
  for (auto b : boxes) {
    std::array<I, 3> l{b.xl, b.yl, b.zl}, r{b.xr, b.yr, b.zr};
    for (int j = 0; j < 3; ++j) {
      if (l[j] >= r[j]) {
        throw std::invalid_argument("empty or reversed box");
      }
      lo[j] = std::min(lo[j], l[j]);
      hi[j] = std::max(hi[j], r[j]);
    }
  }
  int V = 1;
  std::array<int, 3> d;
  for (int j = 0; j < 3; ++j) {
    U len = U(hi[j]) - U(lo[j]);
    if (len > U(4000000 / V)) {
      throw std::length_error("voxel volume");
    }
    d[j] = int(len);
    V *= d[j];
  }
  auto id = [&](int x, int y, int z) { return (x * d[1] + y) * d[2] + z; };
  std::vector<int> who(V, -1);
  for (std::size_t i = 0; i < boxes.size(); ++i) {
    auto b = boxes[i];
    for (int x = int(b.xl - lo[0]); x < b.xr - lo[0]; ++x) {
      for (int y = int(b.yl - lo[1]); y < b.yr - lo[1]; ++y) {
        for (int z = int(b.zl - lo[2]); z < b.zr - lo[2]; ++z) {
          int &cell = who[id(x, y, z)];
          if (cell >= 0) {
            throw std::invalid_argument("overlapping interiors");
          }
          cell = int(i);
        }
      }
    }
  }
  std::map<std::pair<int, int>, int> area;
  for (int x = 0; x < d[0]; ++x) {
    for (int y = 0; y < d[1]; ++y) {
      for (int z = 0; z < d[2]; ++z) {
        int a = who[id(x, y, z)];
        if (a < 0) {
          continue;
        }
        for (int j : {x + 1 < d[0] ? id(x + 1, y, z) : -1, y + 1 < d[1] ? id(x, y + 1, z) : -1,
                      z + 1 < d[2] ? id(x, y, z + 1) : -1}) {
          if (j >= 0 && who[j] >= 0 && who[j] != a) {
            ++area[std::minmax(a, who[j])];
          }
        }
      }
    }
  }
  std::vector<CuboidContact> out;
  for (auto [p, v] : area) {
    out.push_back({p.first, p.second, v});
  }
  return out;
}
} // namespace eez::daily::board
