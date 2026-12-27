#include "../daily/algorithm/SquaredNeighborLabelFill.hpp"
#include "../daily/algorithm/ExactRightEdgeMaze.hpp"
#include "../daily/algorithm/TargetSumRectangleCount.hpp"
#include "../daily/algorithm/MonochromaticAxisSubsets.hpp"
#include "../daily/algorithm/SaddleFreeGridPermutations.hpp"
#include "../daily/algorithm/PrescribedLineMinorities.hpp"
#include "../daily/algorithm/EqualLineDominoTouches.hpp"
#include "../daily/algorithm/DownwardCascadeSelection.hpp"
#include "../daily/algorithm/PlusSilhouetteCover.hpp"
#include "../daily/algorithm/DihedralStarClusters.hpp"
#include <iostream>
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
  for (auto &x : a) {
    std::cin >> x;
  }
  return a;
}
Matrix mat(int h, int w) {
  Matrix a(h, std::vector<std::int32_t>(w));
  for (auto &row : a) {
    for (auto &x : row) {
      x = get();
    }
  }
  return a;
}
bool dominoes(int n, const std::vector<std::pair<Cell, Cell>> &vs) {
  if (vs.empty()) {
    return false;
  }
  std::set<std::pair<int, int>> used;
  std::vector<int> rows(n), cols(n);
  for (auto [a, b] : vs) {
    if (std::abs(a.r - b.r) + std::abs(a.c - b.c) != 1) {
      return false;
    }
    for (Cell p : {a, b}) {
      if (p.r < 0 || p.r >= n || p.c < 0 || p.c >= n || !used.emplace(p.r, p.c).second) {
        return false;
      }
    }
    ++rows[a.r];
    if (a.r != b.r) {
      ++rows[b.r];
    }
    ++cols[a.c];
    if (a.c != b.c) {
      ++cols[b.c];
    }
  }
  return std::count(rows.begin(), rows.end(), rows[0]) == n &&
         std::count(cols.begin(), cols.end(), rows[0]) == n;
}
} // namespace
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string s = argv[1];
  if (s == "abc347_g") {
    int n = get();
    auto a = mat(n, n);
    auto [cost, b] = squared_neighbor_label_fill(a, 5);
    std::int64_t score = 0;
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        int v = b[i][j];
        if (v < 1 || v > 5 || (a[i][j] && a[i][j] != v)) {
          return 2;
        }
        if (i) {
          score += (v - b[i - 1][j]) * (v - b[i - 1][j]);
        }
        if (j) {
          score += (v - b[i][j - 1]) * (v - b[i][j - 1]);
        }
      }
    }
    if (score != cost) {
      return 2;
    }
    std::cout << cost;
  } else if (s == "abc358_f") {
    int h = get(), w = get(), k = get();
    auto p = exact_right_edge_maze(h, w, k);
    if (!p) {
      std::cout << "No";
      return 0;
    }
    if (int(p->size()) != k || p->front() != Cell{0, w - 1} || p->back() != Cell{h - 1, w - 1}) {
      return 2;
    }
    std::set<std::pair<int, int>> used;
    for (int i = 0; i < k; ++i) {
      auto c = (*p)[i];
      if (c.r < 0 || c.r >= h || c.c < 0 || c.c >= w || !used.emplace(c.r, c.c).second) {
        return 2;
      }
      if (i && std::abs(c.r - (*p)[i - 1].r) + std::abs(c.c - (*p)[i - 1].c) != 1) {
        return 2;
      }
    }
    std::cout << "VALID";
  } else if (s == "abc461_d") {
    int h = get(), w = get(), k = get();
    auto b = rows(h);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        a[i][j] = b[i][j] - '0';
      }
    }
    std::cout << target_sum_rectangle_count(a, k);
  } else if (s == "typical90_bk") {
    int h = get(), w = get();
    std::cout << monochromatic_axis_subsets(mat(h, w))->area;
  } else if (s == "arc143_b") {
    int n = get();
    std::cout << saddle_free_grid_permutations(n, n);
  } else if (s == "agc038_a") {
    int h = get(), w = get(), a = get(), b = get();
    auto q = prescribed_line_minorities(h, w, a, b);
    if (!q) {
      std::cout << "-1";
      return 0;
    }
    for (auto &row : *q) {
      int ones = std::count(row.begin(), row.end(), '1');
      if (std::min(ones, w - ones) != a) {
        return 2;
      }
    }
    for (int j = 0; j < w; ++j) {
      int ones = 0;
      for (auto &row : *q) {
        ones += row[j] == '1';
      }
      if (std::min(ones, h - ones) != b) {
        return 2;
      }
    }
    std::cout << "VALID";
  } else if (s == "agc041_c") {
    int n = get();
    auto q = equal_line_domino_touches(n);
    if (!q) {
      std::cout << "-1";
      return 0;
    }
    if (!dominoes(n, *q)) {
      return 2;
    }
    std::cout << "VALID";
  } else if (s == "abc472_g") {
    int h = get();
    get();
    std::cout << downward_cascade_selection(rows(h)).first;
  } else if (s == "stars") {
    int h = get(), w = get();
    auto a = rows(h);
    for (auto &row : a) {
      for (char &c : row) {
        c = c == '*' ? '1' : '0';
      }
    }
    auto q = plus_silhouette_cover(a);
    if (!q) {
      std::cout << "-1";
      return 0;
    }
    Bits b(h, std::string(w, '0'));
    for (auto [p, d] : *q) {
      if (d < 1 || p.r - d < 0 || p.r + d >= h || p.c - d < 0 || p.c + d >= w) {
        return 2;
      }
      for (int v = -d; v <= d; ++v) {
        b[p.r][p.c + v] = '1';
        b[p.r + v][p.c] = '1';
      }
    }
    if (b != a) {
      return 2;
    }
    std::cout << "VALID";
  } else if (s == "sky") {
    get();
    int h = get();
    auto m = dihedral_star_clusters(rows(h));
    for (auto &row : m) {
      for (int v : row) {
        std::cout << (v ? char('a' + v - 1) : '0');
      }
      std::cout << '\n';
    }
  } else {
    return 1;
  }
}
