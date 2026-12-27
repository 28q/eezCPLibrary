#include "../daily/algorithm/NorthWestMexGrid.hpp"
#include "../daily/algorithm/FourColorGridDerangement.hpp"
#include "../daily/algorithm/GuillotineSquareCuts.hpp"
#include "../daily/algorithm/SparseTrapMonotonePaths.hpp"
#include "../daily/algorithm/DisjointLetterPermutationCompletions.hpp"
#include "../daily/algorithm/QuadrantKnightDistance.hpp"
#include "../daily/algorithm/KnightCircuitEight.hpp"
#include "../daily/algorithm/IndependentRobotVacancies.hpp"
#include "../daily/algorithm/NonattackingBishopCounts.hpp"
#include "../daily/algorithm/SquareColorSymmetryClasses.hpp"
#include <iostream>
#include <iomanip>
#include <set>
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
} // namespace
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string s = argv[1];
  if (s == "mex") {
    int n = get();
    for (auto row : north_west_mex_window(0, 0, n, n)) {
      for (auto x : row) {
        std::cout << x << ' ';
      }
      std::cout << '\n';
    }
  } else if (s == "mexq") {
    std::uint64_t a, b;
    std::cin >> a >> b;
    std::cout << north_west_mex_cell(a - 1, b - 1);
  } else if (s == "color") {
    int h = get(), w = get();
    auto g = rows(h), a = four_color_grid_derangement(g);
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        char v = a.at(r).at(c);
        if (v < 'A' || v > 'D' || v == g[r][c] || (r && v == a[r - 1][c]) ||
            (c && v == a[r][c - 1])) {
          return 2;
        }
      }
    }
    std::cout << "VALID";
  } else if (s == "cut") {
    int h = get(), w = get();
    std::cout << guillotine_square_cuts(h, w).size();
  } else if (s == "trap") {
    int n = get(), k = get();
    std::vector<Cell> b;
    while (k--) {
      b.push_back({get() - 1, get() - 1});
    }
    std::cout << sparse_trap_monotone_paths(n, n, b);
  } else if (s == "two") {
    std::cout << disjoint_letter_permutation_completions(rows(get()));
  } else if (s == "knightq") {
    int t = get();
    while (t--) {
      std::int64_t x, y;
      std::cin >> x >> y;
      std::cout << quadrant_knight_distance(x - 1, y - 1) << '\n';
    }
  } else if (s == "tour") {
    int x = get(), y = get();
    Cell start{y - 1, x - 1};
    auto a = knight_circuit_eight(start);
    if (a[0] != start) {
      return 2;
    }
    std::set<std::pair<int, int>> vis;
    for (int i = 0; i < 64; ++i) {
      auto p = a[i], q = a[(i + 1) % 64];
      int r = p.r - q.r, c = p.c - q.c;
      if (p.r < 0 || p.r >= 8 || p.c < 0 || p.c >= 8 || !vis.emplace(p.r, p.c).second ||
          r * r + c * c != 5) {
        return 2;
      }
    }
    std::cout << "VALID";
  } else if (s == "orbit") {
    std::cout << square_color_symmetry_classes(get(), 2).rotations;
  } else if (s == "robots") {
    std::cout << std::fixed << std::setprecision(6)
              << independent_robot_vacancies(8, 8, get()).expected;
  } else if (s == "bishops") {
    int n = get(), k = get();
    std::cout << nonattacking_bishop_counts(n, k, 1000000007);
  } else {
    return 1;
  }
}
