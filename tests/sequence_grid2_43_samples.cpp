#include "../daily/algorithm/PriorityColorFlood.hpp"
#include "../daily/algorithm/KSmallestRowSelections.hpp"
#include "../daily/algorithm/MinimumRowChoiceOr.hpp"
#include "../daily/algorithm/BoundaryPointDispersion.hpp"
#include "../daily/algorithm/MaxCoordinateSteps.hpp"
#include "../daily/algorithm/IntegerDiskUnionRows.hpp"
#include "../daily/algorithm/AlternatingRowShiftPeriod.hpp"
#include "../daily/algorithm/RecursiveQuadrantRanks.hpp"
#include "../daily/algorithm/TwoStripDominoTromino.hpp"
#include "../daily/algorithm/BatchRectangleCoverageDepth.hpp"
#include <iostream>
using namespace eez::daily::board;
using std::cin;
using std::cout;
int get() {
  int x;
  cin >> x;
  return x;
}
Matrix mat() {
  Matrix a(get());
  for (auto &r : a) {
    r.resize(get());
    for (int &x : r) {
      cin >> x;
    }
  }
  return a;
}
void print(const Matrix &a) {
  cout << a.size();
  for (auto &r : a) {
    cout << ' ' << r.size();
    for (int x : r) {
      cout << ' ' << x;
    }
  }
}
int main(int ac, char **av) {
  if (ac != 2) {
    return 2;
  }
  std::string k = av[1];
  if (k == "lc3905") {
    int h = get(), w = get();
    std::vector<FloodSource> v;
    for (auto &r : mat()) {
      v.push_back({{r[0], r[1]}, r[2]});
    }
    print(priority_color_flood(h, w, v).color);
  } else if (k == "lc1439") {
    auto a = mat();
    int n = get();
    cout << k_smallest_row_selections(a, n).back();
  } else if (k == "lc3858") {
    auto a = mat();
    std::vector<std::vector<std::uint32_t>> v;
    for (auto &r : a) {
      v.emplace_back(r.begin(), r.end());
    }
    cout << minimum_row_choice_or(v)->mask;
  } else if (k == "lc3464") {
    int side = get();
    std::vector<Cell> p;
    for (auto &r : mat()) {
      p.push_back({r[1], r[0]});
    }
    int K = get();
    cout << boundary_point_dispersion(side, p, K).distance;
  } else if (k == "lc3609") {
    int a = get(), b = get(), c = get(), d = get();
    auto z = max_coordinate_steps({a, b}, {c, d});
    cout << (z ? int(z->size()) - 1 : -1);
  } else if (k == "lc2249") {
    std::vector<IntegerRowDisk> p;
    for (auto &r : mat()) {
      p.push_back({r[0], r[1], r[2]});
    }
    cout << integer_disk_union_rows(p).count;
  } else if (k == "lc2946") {
    auto a = mat();
    cout << alternating_row_shift_period(a).returns_after(get());
  } else if (k == "lc3537") {
    RecursiveQuadrantRanks z(get());
    Matrix a(z.side(), std::vector<int>(z.side()));
    for (int i = 0; i < z.side(); ++i) {
      for (int j = 0; j < z.side(); ++j) {
        a[i][j] = z.rank({i, j});
      }
    }
    print(a);
  } else if (k == "lc790") {
    int n = get();
    cout << two_strip_domino_tromino(std::vector<int>(n), 1000000007);
  } else if (k == "lc2250") {
    std::vector<ClosedCoverageRect> a;
    for (auto &r : mat()) {
      a.push_back({0, 0, r[0], r[1]});
    }
    std::vector<Cell> p;
    for (auto &r : mat()) {
      p.push_back({r[1], r[0]});
    }
    auto z = batch_rectangle_coverage_depth(a, p);
    cout << z.size();
    for (int v : z) {
      cout << ' ' << v;
    }
  } else {
    return 2;
  }
}
