#include "../daily/algorithm/BitwiseMarginBoard.hpp"
#include "../daily/algorithm/NonnegativeRowColumnSummands.hpp"
#include "../daily/algorithm/ConnectedColorQuantities.hpp"
#include "../daily/algorithm/TwoRowDominoColorings.hpp"
#include "../daily/algorithm/PinnedRegularBinaryBoard.hpp"
#include "../daily/algorithm/NumberedCheckerRectangleSum.hpp"
#include "../daily/algorithm/ToggleDoorMazeRoute.hpp"
#include "../daily/algorithm/DistinctMarginMaximumBoard.hpp"
#include "../daily/algorithm/AllDirectionLabelPaths.hpp"
#include "../daily/algorithm/PeriodicWordBoardWalk.hpp"
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int checks = 0;
void ck(bool b) {
  ++checks;
  if (!b) {
    throw std::logic_error("case " + std::to_string(checks));
  }
}
std::mt19937 gen(283434);
int rnd(int n) { return gen() % n; }
int aggregate(const Bits &a, const std::string &ro, const std::string &co) {
  int h = a.size(), w = a[0].size(), mask = 0;
  for (int r = 0; r < h; ++r) {
    bool b = ro[r] == 'A';
    for (int c = 0; c < w; ++c) {
      b = ro[r] == 'A' ? (b && a[r][c] == '1') : (b || a[r][c] == '1');
    }
    if (b) {
      mask |= 1 << r;
    }
  }
  for (int c = 0; c < w; ++c) {
    bool b = co[c] == 'A';
    for (int r = 0; r < h; ++r) {
      b = co[c] == 'A' ? (b && a[r][c] == '1') : (b || a[r][c] == '1');
    }
    if (b) {
      mask |= 1 << (h + c);
    }
  }
  return mask;
}
int domino(const std::string &v, int colors) {
  std::vector<int> a, b;
  int k = 0;
  for (char z : v) {
    if (z == 'V') {
      a.push_back(k);
      b.push_back(k);
      ++k;
    } else {
      a.insert(a.end(), 2, k);
      b.insert(b.end(), 2, k + 1);
      k += 2;
    }
  }
  std::set<std::pair<int, int>> e;
  auto edge = [&](int i, int j) {
    if (i != j) {
      e.emplace(std::min(i, j), std::max(i, j));
    }
  };
  for (int j = 0; j < int(a.size()); ++j) {
    edge(a[j], b[j]);
    if (j) {
      edge(a[j - 1], a[j]);
      edge(b[j - 1], b[j]);
    }
  }
  std::vector<int> c(k);
  auto f = [&](auto &&self, int i) -> int {
    if (i == k) {
      return 1;
    }
    int ways = 0;
    for (int col = 0; col < colors; ++col) {
      bool ok = true;
      for (auto [p, q] : e) {
        if (q == i && c[p] == col) {
          ok = false;
        }
      }
      if (ok) {
        c[i] = col;
        ways += self(self, i + 1);
      }
    }
    return ways;
  };
  return f(f, 0);
}
int toggle(const Bits &a) {
  int h = a.size(), w = a[0].size();
  using T = std::pair<int, Bits>;
  std::set<T> front, seen;
  for (int i = 0; i < h * w; ++i) {
    if (a[i / w][i % w] == 'S') {
      front.insert({i, a});
    }
  }
  seen = front;
  for (int t = 0; !front.empty(); ++t) {
    std::set<T> next;
    for (auto [i, g] : front) {
      if (g[i / w][i % w] == 'G') {
        return t;
      }
      for (int j = 0; j < h * w; ++j) {
        if (std::abs(i / w - j / w) + std::abs(i % w - j % w) == 1 && g[j / w][j % w] != 'x' &&
            g[j / w][j % w] != '#') {
          auto z = g;
          if (g[j / w][j % w] == '?') {
            for (auto &row : z) {
              for (char &x : row) {
                if (x == 'o') {
                  x = 'x';
                } else if (x == 'x') {
                  x = 'o';
                }
              }
            }
          }
          T st{j, z};
          if (seen.insert(st).second) {
            next.insert(st);
          }
        }
      }
    }
    front.swap(next);
  }
  return -1;
}
std::pair<std::vector<int>, std::vector<int>> margins(const Matrix &a) {
  int w = a[0].size();
  std::vector<int> rows, cols(w);
  for (auto &row : a) {
    rows.push_back(*std::max_element(row.begin(), row.end()));
    for (int j = 0; j < w; ++j) {
      cols[j] = std::max(cols[j], row[j]);
    }
  }
  return {rows, cols};
}
int label(Bits a) {
  int h = a.size(), w = a[0].size();
  auto route = [&](auto &&self, int i, int j) -> int {
    if (i == h - 1 && j == w - 1) {
      return 1;
    }
    int ans = 0;
    if (i + 1 < h && a[i][j] != 'R') {
      ans += self(self, i + 1, j);
    }
    if (j + 1 < w && a[i][j] != 'D') {
      ans += self(self, i, j + 1);
    }
    return ans;
  };
  auto set = [&](auto &&self, int i) -> int {
    if (i == h * w) {
      return route(route, 0, 0);
    }
    auto &x = a[i / w][i % w];
    if (x != '?') {
      return self(self, i + 1);
    }
    int ans = 0;
    for (char c : {'R', 'D', 'X'}) {
      x = c;
      ans += self(self, i + 1);
    }
    x = '?';
    return ans;
  };
  return set(set, 0);
}
int wordwalk(const Bits &a, const std::string &word, Cell s, Cell t) {
  int h = a.size(), w = a[0].size();
  if (a[s.r][s.c] != word.front()) {
    return -1;
  }
  std::set<int> cur{s.r * w + s.c};
  for (int k = 0; k <= int(h * w * word.size()); ++k) {
    if (cur.contains(t.r * w + t.c)) {
      return k;
    }
    std::set<int> next;
    for (int v : cur) {
      for (int j = 0; j < h * w; ++j) {
        if (std::abs(v / w - j / w) + std::abs(v % w - j % w) == 1 &&
            a[j / w][j % w] == word[(k + 1) % word.size()]) {
          next.insert(j);
        }
      }
    }
    cur.swap(next);
  }
  return -1;
}
} // namespace
int main() {
  for (int h = 1; h <= 2; ++h) {
    for (int w = 1; w <= 3; ++w) {
      for (int ops = 0; ops < 1 << (h + w); ++ops) {
        std::string ro(h, 'A'), co(w, 'A');
        for (int r = 0; r < h; ++r) {
          if (ops >> r & 1) {
            ro[r] = 'O';
          }
        }
        for (int c = 0; c < w; ++c) {
          if (ops >> (h + c) & 1) {
            co[c] = 'O';
          }
        }
        std::set<int> possible;
        Bits b(h, std::string(w, '0'));
        for (int m = 0; m < 1 << (h * w); ++m) {
          for (int i = 0; i < h * w; ++i) {
            b[i / w][i % w] = char('0' + (m >> i & 1));
          }
          possible.insert(aggregate(b, ro, co));
        }
        for (int want = 0; want < 1 << (h + w); ++want) {
          std::vector<std::uint64_t> r(h), c(w);
          for (int i = 0; i < h; ++i) {
            r[i] = (want >> i & 1) ? ~std::uint64_t(0) : 0;
          }
          for (int j = 0; j < w; ++j) {
            c[j] = (want >> (h + j) & 1) ? ~std::uint64_t(0) : 0;
          }
          auto p = bitwise_margin_board(ro, co, r, c);
          ck(bool(p) == possible.contains(want));
          if (p) {
            for (int k : {0, 17, 63}) {
              for (int i = 0; i < h * w; ++i) {
                b[i / w][i % w] = char('0' + ((*p)[i / w][i % w] >> k & 1));
              }
              ck(aggregate(b, ro, co) == want);
            }
          }
        }
      }
    }
  }
  for (int it = 0; it < 550; ++it) {
    int h = 1 + rnd(4), w = 1 + rnd(4);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (int &z : row) {
        z = rnd(7);
      }
    }
    bool feasible = false;
    for (int root = 0; root <= a[0][0]; ++root) {
      bool yes = true;
      for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
          int row = a[i][0] - (a[0][0] - root), col = a[0][j] - root;
          if (row < 0 || col < 0 || row + col != a[i][j]) {
            yes = false;
          }
        }
      }
      feasible |= yes;
    }
    auto q = nonnegative_row_column_summands(a);
    ck(bool(q) == feasible);
    if (q) {
      for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
          ck(q->first[i] + q->second[j] == a[i][j]);
        }
      }
    }
  }
  for (int it = 0; it < 350; ++it) {
    int h = 1 + rnd(6), w = 1 + rnd(6);
    std::vector<int> f;
    for (int left = h * w; left > 0;) {
      int k = 1 + rnd(left);
      f.push_back(k);
      left -= k;
    }
    auto a = connected_color_quantities(h, w, f);
    for (int k = 0; k < int(f.size()); ++k) {
      std::set<int> s, front;
      for (int i = 0; i < h * w; ++i) {
        if (a[i / w][i % w] == k + 1) {
          s.insert(i);
        }
      }
      ck(int(s.size()) == f[k]);
      front.insert(*s.begin());
      for (int t = 0; t < h * w; ++t) {
        auto old = front;
        for (int x : old) {
          for (int v : s) {
            if (std::abs(v / w - x / w) + std::abs(v % w - x % w) == 1) {
              front.insert(v);
            }
          }
        }
        if (old == front) {
          break;
        }
      }
      ck(s == front);
    }
  }
  for (int len = 0; len <= 4; ++len) {
    for (int m = 0; m < 1 << len; ++m) {
      std::string b(len, 'V');
      for (int j = 0; j < len; ++j) {
        if (m >> j & 1) {
          b[j] = 'H';
        }
      }
      for (int k = 0; k <= 4; ++k) {
        ck(two_row_domino_colorings(b, k, 1000000007) == unsigned(domino(b, k)));
      }
    }
  }
  for (int n = 1; n <= 9; ++n) {
    for (int k = 0; k <= n; ++k) {
      for (int it = 0; it < 20; ++it) {
        std::vector<Cell> pin;
        for (int i = 0; i < k; ++i) {
          pin.push_back({rnd(n), rnd(n)});
        }
        auto a = pinned_regular_binary_board(n, k, pin);
        std::set<std::pair<int, int>> v;
        std::vector<int> r(n), c(n);
        for (auto [y, x] : a) {
          ++r.at(y);
          ++c.at(x);
          v.emplace(y, x);
        }
        ck(v.size() == a.size() && std::count(r.begin(), r.end(), k) == n &&
           std::count(c.begin(), c.end(), k) == n);
        for (auto [y, x] : pin) {
          ck(v.contains({y, x}));
        }
      }
    }
  }
  for (int it = 0; it < 1000; ++it) {
    int w = 1 + rnd(9), t = rnd(13), b = t + rnd(17), l = rnd(w + 1), r = l + rnd(w - l + 1),
        p = 1 + rnd(300);
    int z = 0;
    for (int y = t; y < b; ++y) {
      for (int x = l; x < r; ++x) {
        if ((x + y) % 2 == 0) {
          z += (y * w + x + 1);
        }
      }
    }
    ck(numbered_checker_rectangle_sum(w, t, l, b, r, p) == unsigned(z % p));
  }
  auto U = std::numeric_limits<std::uint64_t>::max();
  ck(numbered_checker_rectangle_sum(U, U - 1, 0, U, 1, 17) == ((U - 1) % 17 * (U % 17) + 1) % 17);
  for (int it = 0; it < 480; ++it) {
    int h = 2 + rnd(3), w = 2 + rnd(3);
    Bits a(h, std::string(w, '.'));
    for (auto &row : a) {
      for (char &c : row) {
        c = "?#.ox"[rnd(5)];
      }
    }
    a[0][0] = 'S';
    a[h - 1][w - 1] = 'G';
    ck(toggle_door_maze_route(a) == toggle(a));
  }
  for (int h = 1; h <= 2; ++h) {
    for (int w = 1; w <= 3; ++w) {
      int n = h * w;
      std::vector<int> p(n);
      std::iota(p.begin(), p.end(), 1);
      std::set<std::pair<std::vector<int>, std::vector<int>>> ok;
      do {
        Matrix a(h, std::vector<std::int32_t>(w));
        for (int i = 0; i < n; ++i) {
          a[i / w][i % w] = p[i];
        }
        ok.insert(margins(a));
      } while (std::next_permutation(p.begin(), p.end()));
      for (int k = 0; k < 1100; ++k) {
        std::vector<int> r(h), c(w);
        for (int &x : r) {
          x = 1 + rnd(n);
        }
        for (int &x : c) {
          x = 1 + rnd(n);
        }
        auto q = distinct_margin_maximum_board(r, c);
        ck(bool(q) == ok.contains({r, c}));
        if (q) {
          std::set<int> nums;
          for (auto &row : *q) {
            nums.insert(row.begin(), row.end());
          }
          ck(nums.size() == std::size_t(n) && *nums.begin() == 1 && *nums.rbegin() == n &&
             margins(*q) == std::pair{r, c});
        }
      }
    }
  }
  for (int it = 0; it < 460; ++it) {
    int h = 1 + rnd(3), w = 1 + rnd(3);
    Bits a(h, std::string(w, '?'));
    for (auto &row : a) {
      for (char &x : row) {
        x = "?DRX"[rnd(4)];
      }
    }
    ck(all_direction_label_paths(a) == unsigned(label(a)));
  }
  for (int it = 0; it < 600; ++it) {
    int h = 1 + rnd(4), w = 1 + rnd(4), len = 1 + rnd(5);
    Bits b(h, std::string(w, 's'));
    for (auto &row : b) {
      for (char &x : row) {
        x = "abc"[rnd(3)];
      }
    }
    std::string v(len, 'a');
    for (auto &x : v) {
      x = "abc"[rnd(3)];
    }
    Cell s{rnd(h), rnd(w)}, g{rnd(h), rnd(w)};
    ck(periodic_word_board_walk(b, v, s, g) == wordwalk(b, v, s, g));
  }
  std::cout << checks << " independent checks\n";
}
