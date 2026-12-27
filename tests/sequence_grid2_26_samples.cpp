#include "../daily/algorithm/MazeDiameterWitness.hpp"
#include "../daily/algorithm/AlternatingRookDigitWords.hpp"
#include "../daily/algorithm/SkybridgeStairIndex.hpp"
#include "../daily/algorithm/RedPivotLineErasure.hpp"
#include "../daily/algorithm/MonotoneMarkedEdgeMoments.hpp"
#include "../daily/algorithm/OverwritingRookStream.hpp"
#include "../daily/algorithm/RowBandWindowCounts.hpp"
#include "../daily/algorithm/HexDiameterSubsetCount.hpp"
#include "../daily/algorithm/CornerTileCubeAssemblies.hpp"
#include "../daily/algorithm/ManhattanBudgetLatticePoints.hpp"
#include <iostream>
using namespace eez::daily::board;
int take() {
  int x;
  std::cin >> x;
  return x;
}
Bits rows(int h) {
  Bits a(h);
  for (auto &s : a) {
    std::cin >> s;
  }
  return a;
}
Matrix mat(int h, int w) {
  Matrix a(h, std::vector<std::int32_t>(w));
  for (auto &row : a) {
    for (auto &x : row) {
      x = take();
    }
  }
  return a;
}
std::vector<std::pair<int, int>> points(int n) {
  std::vector<std::pair<int, int>> a(n);
  for (auto &[x, y] : a) {
    x = take();
    y = take();
  }
  return a;
}
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string s = argv[1];
  if (s == "abc151_d") {
    int h = take();
    take();
    auto a = rows(h);
    for (auto &row : a) {
      for (auto &c : row) {
        c = c == '#' ? '1' : '0';
      }
    }
    std::cout << maze_diameter_witness(a)->length;
  } else if (s == "abc228_g") {
    int h = take();
    take();
    int n = take();
    std::cout << alternating_rook_digit_words(rows(h), n, 998244353);
  } else if (s == "abc394_g") {
    int h = take(), w = take();
    SkybridgeStairIndex index(mat(h, w));
    for (int z = take(); z--;) {
      int r = take() - 1, c = take() - 1, x = take(), R = take() - 1, C = take() - 1, y = take();
      std::cout << index.stairs({r, c}, x, {R, C}, y) << '\n';
    }
  } else if (s == "arc119_d") {
    int h = take(), w = take();
    auto a = rows(h);
    auto sol = red_pivot_line_erasure(a);
    for (auto [row, at] : sol.moves) {
      auto [r, c] = at;
      if (r < 0 || r >= h || c < 0 || c >= w || a[r][c] != 'R') {
        return 2;
      }
      if (row) {
        std::fill(a[r].begin(), a[r].end(), 'W');
      } else {
        for (auto &line : a) {
          line[c] = 'W';
        }
      }
    }
    int count = 0;
    for (auto &row : a) {
      count += std::count(row.begin(), row.end(), 'W');
    }
    if (count != sol.white) {
      return 2;
    }
    std::cout << count;
  } else if (s == "arc157_c") {
    int h = take();
    take();
    auto a = rows(h);
    for (auto &row : a) {
      for (char &c : row) {
        c = c == 'Y' ? '1' : '0';
      }
    }
    std::cout << monotone_marked_edge_moments(a, 998244353)[2];
  } else if (s == "abc466_d") {
    int n = take(), m = take();
    std::vector<Cell> p(m);
    for (auto &[r, c] : p) {
      r = take() - 1;
      c = take() - 1;
    }
    std::cout << overwriting_rook_stream(n, n, p).second.size();
  } else if (s == "abc477_f") {
    int n = take(), w = take(), q = take();
    auto b = points(n);
    for (auto &p : b) {
      --p.first;
    }
    std::vector<std::array<int, 4>> v(q);
    for (auto &[r, R, c, C] : v) {
      r = take() - 1;
      R = take();
      c = take() - 1;
      C = take();
    }
    for (auto x : row_band_window_counts(w, b, v)) {
      std::cout << x << '\n';
    }
  } else if (s == "abc280_g") {
    int n = take();
    std::int64_t d;
    std::cin >> d;
    std::cout << hex_diameter_subset_count(points(n), d, 998244353);
  } else if (s == "arc062_c") {
    std::vector<std::array<int, 4>> a(take());
    for (auto &t : a) {
      for (int &x : t) {
        x = take();
      }
    }
    std::cout << corner_tile_cube_assemblies(a);
  } else if (s == "abc366_e") {
    int n = take(), d = take();
    std::cout << manhattan_budget_lattice_points(points(n), d);
  } else {
    return 1;
  }
}
