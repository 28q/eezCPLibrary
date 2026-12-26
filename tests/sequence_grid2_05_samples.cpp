#include "../daily/algorithm/DragonCurveUnitSquares.hpp"
#include "../daily/algorithm/GrowingFishHunt.hpp"
#include "../daily/algorithm/ReflectingLakeHarvest.hpp"
#include "../daily/algorithm/ForcedOpeningTimesWalk.hpp"
#include "../daily/algorithm/MaxClearanceGridRoute.hpp"
#include "../daily/algorithm/MixedApartmentLights.hpp"
#include "../daily/algorithm/ColumnMajorStarPacking.hpp"
#include "../daily/algorithm/SeparatedLTrominoes.hpp"
#include "../daily/algorithm/ScoredThreeInRow.hpp"
#include <iostream>
using namespace eez::daily::board;
namespace {
int get() {
  int x;
  std::cin >> x;
  return x;
}
Matrix ints(int h, int w) {
  Matrix a(h, std::vector<std::int32_t>(w));
  for (auto &row : a) {
    for (auto &x : row) {
      x = get();
    }
  }
  return a;
}
Bits strings(int h) {
  Bits g(h);
  for (auto &row : g) {
    std::cin >> row;
    for (char &c : row) {
      if (c == '.') {
        c = '0';
      } else if (c == '*') {
        c = '1';
      }
    }
  }
  return g;
}
} // namespace
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string s = argv[1];
  if (s == "abc349e") {
    std::array<std::int32_t, 9> a{};
    for (auto &x : a) {
      x = get();
    }
    std::cout << (scored_three_in_row(a).outcome == 1 ? "Takahashi" : "Aoki");
  } else if (s == "boj15685") {
    int n = get();
    std::vector<DragonStroke> curves;
    while (n--) {
      int x = get(), y = get(), d = get(), g = get();
      curves.push_back({{y, x}, d, g});
    }
    std::cout << dragon_curve_unit_squares(curves);
  } else if (s == "boj16236") {
    int n = get();
    auto a = ints(n, n);
    Cell p{-1, -1};
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        if (a[i][j] == 9) {
          p = {i, j};
          a[i][j] = 0;
        }
      }
    }
    std::cout << growing_fish_hunt(a, p).time;
  } else if (s == "boj17143") {
    int h = get(), w = get(), n = get();
    std::vector<LakeFish> fish;
    constexpr int dirs[] = {-1, 0, 2, 1, 3};
    while (n--) {
      int r = get() - 1, c = get() - 1, speed = get(), d = get(), z = get();
      fish.push_back({{r, c}, dirs[d], static_cast<std::uint64_t>(speed), z});
    }
    std::cout << reflecting_lake_harvest(h, w, fish);
  } else if (s == "lc2577") {
    int h = get(), w = get();
    std::cout << forced_opening_times_walk(ints(h, w)).value_or(-1);
  } else if (s == "lc2812") {
    int h = get(), w = get();
    auto a = ints(h, w);
    Bits g(h, std::string(w, '0'));
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        g[i][j] = char('0' + a[i][j]);
      }
    }
    std::cout << max_clearance_grid_route(g).clearance;
  } else if (s == "cf1804D") {
    int h = get(), w = get();
    auto [a, b] = mixed_apartment_lights(strings(h), w / 4);
    std::cout << a << ' ' << b;
  } else if (s == "cf1674F") {
    int h = get();
    get();
    int n = get();
    auto g = strings(h);
    std::vector<Cell> t;
    while (n--) {
      int i = get() - 1, j = get() - 1;
      t.push_back({i, j});
    }
    for (int k : column_major_star_packing(g, t)) {
      std::cout << k << ' ';
    }
  } else if (s == "cf1722F") {
    int n = get();
    while (n--) {
      int h = get();
      get();
      std::cout << (separated_l_trominoes(strings(h)) ? "YES" : "NO") << ' ';
    }
  } else {
    return 2;
  }
}
