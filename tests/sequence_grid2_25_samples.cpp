#include "../daily/algorithm/SingleCellEmblemRepair.hpp"
#include "../daily/algorithm/TriangularNailUnion.hpp"
#include "../daily/algorithm/SparseAxisSwitchMansion.hpp"
#include "../daily/algorithm/SquareRampartInventory.hpp"
#include "../daily/algorithm/OrthoconvexAltitudePartition.hpp"
#include "../daily/algorithm/AlternatingWalkExit.hpp"
#include "../daily/algorithm/BoundaryMaxColorHistogram.hpp"
#include "../daily/algorithm/SlipperySteppingRows.hpp"
#include "../daily/algorithm/SmokeBlockedDeliveryTours.hpp"
#include "../daily/algorithm/RepeatedPatrolUnitSquares.hpp"
#include <iostream>
using namespace eez::daily::board;
int take() {
  int x;
  std::cin >> x;
  return x;
}
std::string str() {
  std::string v;
  std::cin >> v;
  return v;
}
Bits rows(int h) {
  Bits a(h);
  for (auto &row : a) {
    row = str();
  }
  return a;
}
std::vector<int> seq(int n) {
  std::vector<int> a(n);
  for (auto &x : a) {
    x = take();
  }
  return a;
}
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string s = argv[1];
  if (s == "joi2014ho1") {
    int h = take();
    take();
    auto a = rows(h), motif = rows(2);
    std::cout << single_cell_emblem_repair(a, motif).best;
  } else if (s == "joi2012ho4") {
    int n = take(), m = take();
    std::vector<std::array<int, 3>> v(m);
    for (auto &[r, c, k] : v) {
      r = take() - 1;
      c = take() - 1;
      k = take();
    }
    std::cout << triangular_nail_union(n, v);
  } else if (s == "joi2013ho3") {
    int w = take(), h = take(), k = take();
    std::vector<Cell> p(k);
    for (auto &[r, c] : p) {
      c = take() - 1;
      r = take() - 1;
    }
    std::cout << sparse_axis_switch_mansion(h, w, p);
  } else if (s == "joi2015ho_e") {
    int h = take(), w = take(), l = take(), n = take();
    Bits a(h, std::string(w, '0'));
    for (int j = 0; j < n; ++j) {
      int r = take() - 1, c = take() - 1;
      a[r][c] = '1';
    }
    std::cout << square_rampart_inventory(a, l);
  } else if (s == "joi2017ho_c") {
    int h = take(), w = take();
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &x : row) {
        x = take();
      }
    }
    std::cout << *orthoconvex_altitude_partition(a);
  } else if (s == "joi2009ho_d") {
    int h = take(), w = take(), k = take();
    Bits a(h, std::string(w, '0'));
    for (auto &row : a) {
      for (auto &x : row) {
        x = '0' + take();
      }
    }
    auto [r, c] = alternating_walk_exit(a, k);
    std::cout << r + 1 << ' ' << c + 1;
  } else if (s == "joi2025ho_a") {
    int n = take();
    auto l = seq(n), t = seq(n);
    auto f = boundary_max_color_histogram(l, t);
    std::pair<std::int64_t, int> best{-1, 0};
    for (auto [c, v] : f) {
      best = std::max(best, {v, c});
    }
    std::cout << best.second << ' ' << best.first;
  } else if (s == "joi2008ho_d") {
    int n = take(), k = take();
    std::vector<std::vector<std::pair<int, int>>> a(n);
    for (auto &row : a) {
      int m = take();
      for (int i = 0; i < m; ++i) {
        int x = take(), c = take();
        row.emplace_back(x, c);
      }
    }
    auto v = slippery_stepping_rows(a, k);
    if (!v) {
      return 2;
    }
    std::cout << *v;
  } else if (s == "joi2010yo_f") {
    int w = take(), h = take();
    Bits a(h, std::string(w, '.'));
    for (auto &row : a) {
      for (char &x : row) {
        x = std::string(".HC")[take()];
      }
    }
    std::cout << smoke_blocked_delivery_tours(a);
  } else if (s == "joi2016ho_d") {
    take();
    std::int64_t k;
    std::cin >> k;
    std::cout << repeated_patrol_unit_squares(str(), k);
  } else {
    return 1;
  }
}
