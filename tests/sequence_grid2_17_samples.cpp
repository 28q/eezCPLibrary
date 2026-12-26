#include "../daily/algorithm/ColoredHopscotchPaths.hpp"
#include "../daily/algorithm/InvertedGravityRescue.hpp"
#include "../daily/algorithm/ExpandingRobotFootprint.hpp"
#include "../daily/algorithm/RoutedBorderHerd.hpp"
#include "../daily/algorithm/CarvedCubeLines.hpp"
#include "../daily/algorithm/MaximalTwoColorPatches.hpp"
#include "../daily/algorithm/PeriodicGrassTollRoute.hpp"
#include "../daily/algorithm/TwoRowToggleCorridor.hpp"
#include "../daily/algorithm/NearRegularOneBoard.hpp"
#include "../daily/algorithm/OddEvenSquareFlips.hpp"
#include <iostream>
#include <numeric>
using namespace eez::daily::board;
namespace {
int get() {
  int x;
  std::cin >> x;
  return x;
}
Bits rows(int h) {
  Bits a(h);
  for (auto &row : a) {
    std::cin >> row;
  }
  return a;
}
Matrix nums(int h, int w) {
  Matrix a(h, std::vector<std::int32_t>(w));
  for (auto &row : a) {
    for (auto &x : row) {
      std::cin >> x;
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
  if (s == "hop") {
    int h = get(), w = get();
    get();
    std::cout << colored_hopscotch_paths(nums(h, w), 1000000007);
  } else if (s == "gravity") {
    int h = get(), w = get();
    auto a = rows(h);
    Cell p{-1, -1}, q = p;
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        if (a[r][c] == 'C') {
          p = {r, c};
        }
        if (a[r][c] == 'D') {
          q = {r, c};
        }
        a[r][c] = a[r][c] == '#' ? '1' : '0';
      }
    }
    std::cout << inverted_gravity_rescue(a, p, q);
  } else if (s == "rep") {
    int n = get(), d = get();
    auto a = expanding_robot_footprint(rows(n), d);
    int k = 0;
    for (auto &row : a) {
      k += std::count(row.begin(), row.end(), '1');
    }
    std::cout << k;
  } else if (s == "flow") {
    int n = get();
    Bits g(n);
    std::vector<int> r(n), b(n);
    for (int i = 0; i < n; ++i) {
      std::cin >> g[i];
      r[i] = get();
    }
    for (int &x : b) {
      x = get();
    }
    RoutedBorderHerd h(g, r, b);
    std::cout << h.total() << '\n';
    for (int j = get(); j > 0; --j) {
      int x = get(), y = get();
      std::cout << h.flip({x - 1, y - 1}) << '\n';
    }
  } else if (s == "cheese") {
    int n = get(), q = get();
    CarvedCubeLines b(n);
    while (q--) {
      int x = get(), y = get(), z = get();
      std::cout << b.erase(x, y, z) << '\n';
    }
  } else if (s == "pcl") {
    std::cout << maximal_two_color_patches(rows(get())).size();
  } else if (s == "visit") {
    int n = get(), t = get();
    std::cout << periodic_grass_toll_route(nums(n, n), {0, 0}, {n - 1, n - 1}, t, 3);
  } else if (s == "neko") {
    int w = get(), q = get();
    TwoRowToggleCorridor c(w);
    while (q--) {
      int x = get(), y = get();
      std::cout << (c.toggle({x - 1, y - 1}) ? "Yes" : "No") << '\n';
    }
  } else if (s == "balance") {
    for (int t = get(); t > 0; --t) {
      int n = get(), k = get();
      auto [s0, b] = near_regular_one_board(n, k);
      std::vector<int> r(n), c(n);
      for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
          char x = b.at(i).at(j);
          if (x != '0' && x != '1') {
            return 2;
          }
          r[i] += x - '0';
          c[j] += x - '0';
        }
      }
      auto span = [](auto &v) {
        auto [l, h] = std::minmax_element(v.begin(), v.end());
        return *h - *l;
      };
      int x = span(r), y = span(c);
      if (std::accumulate(r.begin(), r.end(), 0) != k || s0 != x * x + y * y ||
          s0 != (k % n ? 2 : 0)) {
        return 2;
      }
    }
    std::cout << "VALID";
  } else if (s == "odd") {
    int n = get();
    get();
    std::cout << odd_even_square_flips(rows(n));
  } else {
    return 1;
  }
}
