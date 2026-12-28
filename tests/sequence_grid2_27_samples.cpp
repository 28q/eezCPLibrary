#include "../daily/algorithm/TetheredBalloonCeiling.hpp"
#include "../daily/algorithm/FertilePyramidInventory.hpp"
#include "../daily/algorithm/AxisCornerTriangleCount.hpp"
#include "../daily/algorithm/OverlayIslandContainment.hpp"
#include "../daily/algorithm/StrictGridPeakSearch.hpp"
#include "../daily/algorithm/OrderedMatrixRankIndex.hpp"
#include "../daily/algorithm/CatMouseFoodRace.hpp"
#include "../daily/algorithm/FireShelterDeparture.hpp"
#include "../daily/algorithm/StraightArchipelagoSpanning.hpp"
#include "../daily/algorithm/RollingStoneChutes.hpp"
#include "../daily/algorithm/CityStoreSubsetMedian.hpp"
#include <iostream>
using namespace eez::daily::board;
int take() {
  int x;
  std::cin >> x;
  return x;
}
Matrix mat() {
  int h = take(), w = take();
  Matrix a(h, std::vector<std::int32_t>(w));
  for (auto &row : a) {
    for (auto &x : row) {
      x = take();
    }
  }
  return a;
}
Bits bits(const Matrix &a) {
  Bits b;
  for (auto &row : a) {
    std::string s;
    for (auto x : row) {
      s += '0' + x;
    }
    b.push_back(s);
  }
  return b;
}
Bits rows(int h) {
  Bits b(h);
  for (auto &row : b) {
    std::cin >> row;
  }
  return b;
}
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string s = argv[1];
  if (s == "aoj1190") {
    std::vector<BalloonAnchor> a(take());
    for (auto &c : a) {
      c = {take(), take(), take()};
    }
    long double ref;
    std::cin >> ref;
    auto z = tethered_balloon_ceiling(a);
    if (z && std::abs(z->height - ref) < 1e-6L) {
      std::cout << "OK";
    }
    return 0;
  }
  if (s == "lc2088") {
    auto [u, d] = fertile_pyramid_inventory(bits(mat()));
    std::cout << u + d;
  } else if (s == "lc3128") {
    std::cout << axis_corner_triangle_count(bits(mat()));
  } else if (s == "lc1905") {
    auto a = bits(mat()), b = bits(mat());
    int ans = 0;
    for (auto i : overlay_island_containment(a, b)) {
      ans += i.overlap == i.cells;
    }
    std::cout << ans;
  } else if (s == "lc1901") {
    auto a = mat();
    auto p = strict_grid_peak_search(a, true);
    if (!p) {
      return 2;
    }
    int h = a.size(), w = a[0].size();
    auto [r, c] = *p;
    if (r < 0 || r >= h || c < 0 || c >= w) {
      return 2;
    }
    for (int y = 0; y < h; ++y) {
      for (int x = 0; x < w; ++x) {
        if (std::abs(r - y) + std::abs(c - x) == 1 && a[y][x] >= a[r][c]) {
          return 2;
        }
      }
    }
    std::cout << "VALID";
  } else if (s == "lc378") {
    OrderedMatrixRankIndex ix(mat());
    std::cout << ix.select(take()).value;
  } else if (s == "lc1728") {
    int h = take();
    take();
    auto b = rows(h);
    int c = take(), m = take();
    int t = cat_mouse_food_race(b, c, m);
    std::cout << (t >= 0 && t <= 1000 ? "true" : "false");
  } else if (s == "lc2258") {
    auto a = mat();
    int h = a.size(), w = a[0].size();
    auto b = bits(a);
    for (auto &r : b) {
      for (char &c : r) {
        c = std::string(".F#")[c - '0'];
      }
    }
    auto z = fire_shelter_departure(b, {0, 0}, {h - 1, w - 1});
    std::cout << (z.possible ? z.latest.value_or(1000000000) : -1);
  } else if (s == "boj17472") {
    auto z = straight_archipelago_spanning(bits(mat()));
    std::cout << (z ? z->length : -1);
  } else if (s == "boj3025") {
    int h = take();
    take();
    RollingStoneChutes ch(rows(h));
    for (int k = take(); k--;) {
      if (!ch.drop(take() - 1)) {
        return 2;
      }
    }
    for (auto &row : ch.board()) {
      std::cout << row << '\n';
    }
  } else if (s == "boj15686") {
    int n = take(), k = take();
    std::vector<Cell> p, q;
    for (int r = 0; r < n; ++r) {
      for (int c = 0; c < n; ++c) {
        int x = take();
        if (x == 1) {
          p.push_back({r, c});
        }
        if (x == 2) {
          q.push_back({r, c});
        }
      }
    }
    std::cout << city_store_subset_median(p, q, k)->first;
  } else {
    return 1;
  }
}
