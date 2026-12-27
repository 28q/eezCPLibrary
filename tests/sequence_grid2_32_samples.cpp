#include "../daily/algorithm/SquareSumBudgetWindow.hpp"
#include "../daily/algorithm/ValueTollFallingPath.hpp"
#include "../daily/algorithm/ComponentBoundaryRecolor.hpp"
#include "../daily/algorithm/ParallelDiagonalOrdering.hpp"
#include "../daily/algorithm/UniformRowsAfterColumnFlips.hpp"
#include "../daily/algorithm/SmoothPatchAverageFilter.hpp"
#include "../daily/algorithm/SharedLineStoneRemoval.hpp"
#include "../daily/algorithm/AisleFamilySeatPacking.hpp"
#include "../daily/algorithm/AnchoredXorOrderStatistic.hpp"
#include "../daily/algorithm/DynamicCornerSquareMultiset.hpp"
#include <iostream>
using namespace eez::daily::board;
using std::cin;
using std::cout;
Matrix matrix() {
  int h, w;
  cin >> h >> w;
  Matrix a(h, std::vector<int>(w));
  for (auto &r : a) {
    for (auto &v : r) {
      cin >> v;
    }
  }
  return a;
}
void print(const Matrix &a) {
  for (auto &r : a) {
    for (auto x : r) {
      cout << x << ' ';
    }
    cout << '\n';
  }
}
int main(int ac, char **av) {
  if (ac != 2) {
    return 2;
  }
  std::string n = av[1];
  if (n == "detect-squares") {
    int k;
    cin >> k;
    DynamicCornerSquareMultiset d;
    for (int i = 0; i < k; ++i) {
      std::string op;
      Cell p;
      cin >> op >> p.r >> p.c;
      if (op == "add") {
        d.add(p);
      } else if (op == "count") {
        cout << d.count(p) << ' ';
      } else {
        return 3;
      }
    }
  } else if (n == "cinema-seat-allocation") {
    int r;
    cin >> r;
    auto a = matrix();
    std::vector<Cell> seats;
    for (auto &row : a) {
      seats.push_back({row[0] - 1, row[1] - 1});
    }
    cout << aisle_family_seat_packing(r, seats);
  } else {
    auto a = matrix();
    if (n == "maximum-side-length-of-a-square-with-sum-less-than-or-equal-to-threshold") {
      int k;
      cin >> k;
      cout << square_sum_budget_window(a, k).size;
    } else if (n == "minimum-path-cost-in-a-grid") {
      auto b = matrix();
      cout << value_toll_falling_path(a, b)->cost;
    } else if (n == "coloring-a-border") {
      int r, c, v;
      cin >> r >> c >> v;
      print(component_boundary_recolor(a, {r, c}, v).colors);
    } else if (n == "sort-the-matrix-diagonally" || n == "sort-matrix-by-diagonals") {
      print(parallel_diagonal_ordering(a, n == "sort-matrix-by-diagonals", false));
    } else if (n == "flip-columns-for-maximum-number-of-equal-rows") {
      Bits b;
      for (auto &row : a) {
        std::string s;
        for (int x : row) {
          s += char('0' + x);
        }
        b.push_back(s);
      }
      cout << uniform_rows_after_column_flips(b).rows.size();
    } else if (n == "find-the-grid-of-region-average") {
      int t;
      cin >> t;
      print(smooth_patch_average_filter(a, t));
    } else if (n == "most-stones-removed-with-same-row-or-column") {
      std::vector<Cell> p;
      for (auto &r : a) {
        p.push_back({r[0], r[1]});
      }
      cout << shared_line_stone_removal(p).erase.size();
    } else if (n == "find-kth-largest-xor-coordinate-value") {
      int k;
      cin >> k;
      std::vector<std::vector<std::uint32_t>> b;
      for (auto &r : a) {
        b.emplace_back(r.begin(), r.end());
      }
      cout << anchored_xor_order_statistic(b, k).first;
    } else {
      return 2;
    }
  }
}
