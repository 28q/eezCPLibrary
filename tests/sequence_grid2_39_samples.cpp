#include "../daily/algorithm/SwappedTransposeMatrixView.hpp"
#include "../daily/algorithm/OrderedDigitFieldRoute.hpp"
#include "../daily/algorithm/MirrorRowLetterSelection.hpp"
#include "../daily/algorithm/UpwardActivationGridRoute.hpp"
#include "../daily/algorithm/UnequalNeighborRankCanvas.hpp"
#include "../daily/algorithm/NoMonochromeCornersPalette.hpp"
#include "../daily/algorithm/SquareFullSideContactLimit.hpp"
#include "../daily/algorithm/CrossDiagonalSwapLayout.hpp"
#include "../daily/algorithm/BinaryRetilingCost.hpp"
#include "../daily/algorithm/BoxLatticeTriangleArea.hpp"
#include <iostream>
#include <set>
using namespace eez::daily::board;
using std::cin;
using std::cout;
Matrix matrix(int h, int w) {
  Matrix a(h, std::vector<int>(w));
  for (auto &r : a) {
    for (auto &x : r) {
      cin >> x;
    }
  }
  return a;
}
Bits board(int h, char a = 0, char b = 0) {
  Bits z(h);
  for (auto &r : z) {
    cin >> r;
    if (a) {
      for (char &x : r) {
        x = x == a ? '0' : (x == b ? '1' : '?');
      }
    }
  }
  return z;
}
bool ranks(const Matrix &g) {
  int h = g.size(), w = g[0].size();
  std::set<int> v;
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      int a = 0, b = 0;
      v.insert(g[i][j]);
      for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
          int r = i + dr, c = j + dc;
          if (0 <= r && r < h && 0 <= c && c < w) {
            a += g[r][c] < g[i][j];
            b += g[r][c] > g[i][j];
          }
        }
      }
      if (a == b) {
        return false;
      }
    }
  }
  return int(v.size()) == h * w && *v.begin() == 1 && *v.rbegin() == h * w;
}
bool colors(const Matrix &g) {
  int h = g.size(), w = g[0].size();
  for (auto &r : g) {
    for (int v : r) {
      if (v < 1 || v > 25) {
        return false;
      }
    }
  }
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < i; ++j) {
      std::set<int> same;
      for (int c = 0; c < w; ++c) {
        if (g[i][c] == g[j][c] && !same.insert(g[i][c]).second) {
          return false;
        }
      }
    }
  }
  return true;
}
bool valid(const std::array<Cell, 3> &p, int w, int h, long long a) {
  for (auto v : p) {
    if (v.r < 0 || v.r > h || v.c < 0 || v.c > w) {
      return false;
    }
  }
  return std::abs(1LL * (p[1].r - p[0].r) * (p[2].c - p[0].c) -
                  1LL * (p[1].c - p[0].c) * (p[2].r - p[0].r)) == a;
}
int main(int ac, char **av) {
  if (ac != 2) {
    return 2;
  }
  std::string k = av[1];
  int h, w;
  if (k == "past202005_i") {
    int q;
    cin >> h >> q;
    SwappedTransposeMatrixView z(h, h);
    while (q--) {
      int op;
      cin >> op;
      if (op == 3) {
        z.transpose();
      } else {
        int i, j;
        cin >> i >> j;
        --i;
        --j;
        if (op == 1) {
          z.swap_rows(i, j);
        } else if (op == 2) {
          z.swap_cols(i, j);
        } else {
          Cell p = z.original({i, j});
          cout << 1LL * p.r * h + p.c << '\n';
        }
      }
    }
  } else if (k == "past202004_h") {
    cin >> h >> w;
    cout << ordered_digit_field_route(board(h), "S123456789G").value_or(-1);
  } else if (k == "past202005_f") {
    cin >> h;
    auto g = board(h);
    std::string ref;
    cin >> ref;
    auto z = mirror_row_letter_selection(g);
    auto ok = [&](const std::string &s) {
      if (int(s.size()) != h) {
        return false;
      }
      for (int i = 0; i < h; ++i) {
        if (s[i] != s[h - i - 1] || g[i].find(s[i]) == std::string::npos) {
          return false;
        }
      }
      return true;
    };
    if (ref == "-1" ? !z : (z && ok(ref) && ok(z->word))) {
      cout << "OK";
    }
  } else if (k == "zone2021_e") {
    cin >> h >> w;
    auto a = matrix(h, w - 1), b = matrix(h - 1, w);
    cout << upward_activation_grid_route(a, b, {0, 0}, {h - 1, w - 1});
  } else if (k == "arc142_b") {
    cin >> h;
    auto ref = matrix(h, h);
    if (ranks(ref) && ranks(unequal_neighbor_rank_canvas(h, h))) {
      cout << "OK";
    }
  } else if (k == "arc140_e") {
    cin >> h >> w;
    auto ref = matrix(h, w);
    if (colors(ref) && colors(no_monochrome_corners_palette(h, w))) {
      cout << "OK";
    }
  } else if (k == "arc224_b") {
    int t;
    cin >> t;
    while (t--) {
      std::int64_t n;
      cin >> n;
      cout << square_full_side_contact_limit(n).pairs << '\n';
    }
  } else if (k == "x_squared") {
    cin >> h;
    cout << (cross_diagonal_swap_layout(board(h, '.', 'X')) ? "POSSIBLE" : "IMPOSSIBLE");
  } else if (k == "retiling") {
    int f, s;
    cin >> h >> w >> f >> s;
    auto a = board(h, 'M', 'G');
    auto b = board(h, 'M', 'G');
    cout << binary_retiling_cost(a, b, f, s);
  } else if (k == "triangle_areas") {
    long long a;
    cin >> w >> h >> a;
    std::string first;
    cin >> first;
    auto z = box_lattice_triangle_area(w, h, a);
    if (first == "IMPOSSIBLE") {
      if (!z) {
        cout << "OK";
      }
    } else {
      std::array<Cell, 3> p{};
      p[0].c = std::stoi(first);
      cin >> p[0].r;
      for (int i = 1; i < 3; ++i) {
        cin >> p[i].c >> p[i].r;
      }
      if (z && valid(p, w, h, a) && valid(*z, w, h, a)) {
        cout << "OK";
      }
    }
  } else {
    return 2;
  }
}
