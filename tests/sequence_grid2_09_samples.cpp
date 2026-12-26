#include "../daily/algorithm/BinaryImageQuadtree.hpp"
#include "../daily/algorithm/CheckerPatchRepaints.hpp"
#include "../daily/algorithm/SkiWaypointThreshold.hpp"
#include "../daily/algorithm/SharedDoorsForTwo.hpp"
#include "../daily/algorithm/TerritoryExpansionTurns.hpp"
#include "../daily/algorithm/TwoRowClearingDuel.hpp"
#include "../daily/algorithm/SkylineHeightIncreases.hpp"
#include "../daily/algorithm/PopulationBorderAveraging.hpp"
#include "../daily/algorithm/DisjointPaintCoatGains.hpp"
#include "../daily/algorithm/ComfortableCowClosure.hpp"
#include <iostream>
using namespace eez::daily::board;
namespace {
int get() {
  int v;
  std::cin >> v;
  return v;
}
Bits chars(int h) {
  Bits g(h);
  for (auto &s : g) {
    std::cin >> s;
  }
  return g;
}
Matrix matrix(int h, int w) {
  Matrix a(h, std::vector<std::int32_t>(w));
  for (auto &row : a) {
    for (auto &v : row) {
      v = get();
    }
  }
  return a;
}
} // namespace
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string s = argv[1];
  if (s == "boj1992") {
    std::cout << binary_image_quadtree(chars(get()));
  } else if (s == "boj25682") {
    int h = get();
    get();
    int k = get();
    auto b = chars(h);
    for (auto &row : b) {
      for (char &x : row) {
        x = x == 'B' ? '1' : '0';
      }
    }
    std::cout << checker_patch_repaints(b, k, k).edits;
  } else if (s == "ski") {
    int h = get(), w = get();
    auto terrain = matrix(h, w);
    std::vector<Cell> points;
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        if (get()) {
          points.push_back({i, j});
        }
      }
    }
    std::cout << ski_waypoint_threshold(terrain, points);
  } else if (s == "boj9376") {
    int T = get();
    while (T--) {
      int h = get(), w = get();
      auto g = chars(h);
      std::vector<Cell> p;
      for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
          if (g[i][j] == '$') {
            p.push_back({i, j});
            g[i][j] = '.';
          }
        }
      }
      std::cout << shared_doors_for_two(g, p[0], p[1]).value_or(-1) << '\n';
    }
  } else if (s == "boj16920") {
    int h = get(), w = get(), p = get();
    std::vector<int> speed(p);
    for (auto &x : speed) {
      x = get();
    }
    auto raw = chars(h);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        char x = raw[i][j];
        a[i][j] = x == '#' ? -2 : x == '.' ? -1 : x - '1';
      }
    }
    for (int v : territory_expansion_turns(a, speed).counts) {
      std::cout << v << ' ';
    }
  } else if (s == "lc2017") {
    int h = get(), w = get();
    std::cout << two_row_clearing_duel(matrix(h, w)).second_score;
  } else if (s == "lc807") {
    int h = get(), w = get();
    std::cout << skyline_height_increases(matrix(h, w)).total_increase;
  } else if (s == "boj16234") {
    int n = get(), l = get(), r = get();
    std::cout << population_border_averaging(matrix(n, n), l, r).days;
  } else if (s == "barn") {
    int n = get(), k = get();
    Matrix a(200, std::vector<std::int32_t>(200));
    while (n--) {
      int x1 = get(), y1 = get(), x2 = get(), y2 = get();
      for (int i = y1; i < y2; ++i) {
        for (int j = x1; j < x2; ++j) {
          ++a[i][j];
        }
      }
    }
    std::cout << disjoint_paint_coat_gains(a, k).exact_cells;
  } else if (s == "cow") {
    int n = get();
    std::vector<Cell> p;
    while (n--) {
      int x = get(), y = get();
      p.push_back({x, y});
    }
    for (auto v : comfortable_cow_closure(p)) {
      std::cout << v << ' ';
    }
  } else {
    return 2;
  }
}
