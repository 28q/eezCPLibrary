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
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::board;
int count;
void test(bool ok) {
  assert(ok);
  ++count;
}
Bits bits(int h, int w, int mask) {
  Bits b(h, std::string(w, '0'));
  for (int i = 0; i < h * w; ++i) {
    b[i / w][i % w] += ((mask >> i) & 1);
  }
  return b;
}
int main() {
  std::mt19937 g(390751);
  for (int t = 0; t < 120; ++t) {
    int h = 1 + g() % 7, w = 1 + g() % 8;
    SwappedTransposeMatrixView z(h, w);
    Matrix a(h, std::vector<int>(w));
    int orig = w;
    for (int i = 0; i < h; ++i) {
      std::iota(a[i].begin(), a[i].end(), i * w);
    }
    for (int it = 0; it < 44; ++it) {
      int op = g() % 3;
      if (op == 0) {
        int r = g() % h, s = g() % h;
        z.swap_rows(r, s);
        std::swap(a[r], a[s]);
      } else if (op == 1) {
        int c = g() % w, d = g() % w;
        z.swap_cols(c, d);
        for (auto &row : a) {
          std::swap(row[c], row[d]);
        }
      } else {
        Matrix b(w, std::vector<int>(h));
        for (int i = 0; i < h; ++i) {
          for (int j = 0; j < w; ++j) {
            b[j][i] = a[i][j];
          }
        }
        a = std::move(b);
        z.transpose();
        std::swap(h, w);
      }
      test(z.height() == h && z.width() == w);
      for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
          Cell u{a[i][j] / orig, a[i][j] % orig};
          test(z.original({i, j}) == u && z.current(u) == Cell{i, j});
        }
      }
    }
  }
  for (int t = 0; t < 600; ++t) {
    int h = 1 + g() % 4, w = 1 + g() % 4, n = h * w, L = 1 + g() % 6;
    Bits a(h, std::string(w, 'A'));
    std::string s(L, 'A');
    for (auto &r : a) {
      for (char &x : r) {
        x += g() % 4;
      }
    }
    for (char &x : s) {
      x += g() % 4;
    }
    std::vector<int> d(n, 99999);
    for (int i = 0; i < n; ++i) {
      if (a[i / w][i % w] == s[0]) {
        d[i] = 0;
      }
    }
    for (int j = 1; j < L; ++j) {
      std::vector<int> e(n, 99999);
      for (int i = 0; i < n; ++i) {
        if (a[i / w][i % w] == s[j]) {
          for (int p = 0; p < n; ++p) {
            e[i] = std::min(e[i], d[p] + std::abs(p / w - i / w) + std::abs(p % w - i % w));
          }
        }
      }
      d = e;
    }
    auto z = ordered_digit_field_route(a, s);
    test(z.value_or(99999) == *std::min_element(d.begin(), d.end()));
    std::set<std::string> paths{""};
    for (auto &r : a) {
      std::set<std::string> next;
      for (auto &v : paths) {
        for (char c : r) {
          next.insert(v + c);
        }
      }
      paths.swap(next);
    }
    std::optional<std::string> best;
    for (auto &p : paths) {
      if (std::equal(p.begin(), p.end(), p.rbegin())) {
        best = p;
        break;
      }
    }
    auto m = mirror_row_letter_selection(a);
    test(bool(m) == bool(best));
    if (m) {
      test(m->word == *best);
      for (int i = 0; i < h; ++i) {
        test(a[i].at(m->columns[i]) == m->word[i]);
      }
    }
  }
  for (int t = 0; t < 160; ++t) {
    int h = 1 + g() % 4, w = 1 + g() % 4, n = h * w, act = g() % 4, unit = g() % 4;
    Matrix a(h, std::vector<int>(w - 1)), b(h - 1, std::vector<int>(w));
    for (auto &r : a) {
      for (int &x : r) {
        x = g() % 9;
      }
    }
    for (auto &r : b) {
      for (int &x : r) {
        x = g() % 9;
      }
    }
    Matrix d(n, std::vector<int>(n, 999));
    for (int p = 0; p < n; ++p) {
      int r = p / w, c = p % w;
      d[p][p] = 0;
      if (c + 1 < w) {
        d[p][p + 1] = d[p + 1][p] = a[r][c];
      }
      if (r + 1 < h) {
        d[p][p + w] = b[r][c];
      }
      for (int dr = 1; dr <= r; ++dr) {
        d[p][p - dr * w] = act + dr * unit;
      }
    }
    for (int k = 0; k < n; ++k) {
      for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
          d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);
        }
      }
    }
    for (int s = 0; s < n; ++s) {
      for (int v = 0; v < n; ++v) {
        test(upward_activation_grid_route(a, b, {s / w, s % w}, {v / w, v % w}, act, unit) ==
             d[s][v]);
      }
    }
  }
  for (int h = 2; h < 14; ++h) {
    for (int w = 2; w < 14; ++w) {
      auto a = unequal_neighbor_rank_canvas(h, w);
      std::set<int> v;
      for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
          v.insert(a[i][j]);
          int bal = 0;
          for (int r = std::max(0, i - 1); r <= std::min(h - 1, i + 1); ++r) {
            for (int c = std::max(0, j - 1); c <= std::min(w - 1, j + 1); ++c) {
              bal += (a[r][c] > a[i][j]) - (a[r][c] < a[i][j]);
            }
          }
          test(bal != 0);
        }
      }
      test(int(v.size()) == h * w && *v.begin() == 1 && *v.rbegin() == h * w);
    }
  }
  for (auto dims : std::array<Cell, 6>{Cell{7, 17}, Cell{25, 20}, Cell{150, 60}, Cell{500, 500},
                                       Cell{529, 529}, Cell{1, 4}}) {
    auto a = no_monochrome_corners_palette(dims.r, dims.c);
    for (int i = 0; i < dims.r; ++i) {
      for (int x : a[i]) {
        test(x >= 1 && x <= 25);
      }
      for (int j = 0; j < i; ++j) {
        int seen = 0;
        bool ok = true;
        for (int c = 0; c < dims.c; ++c) {
          if (a[i][c] == a[j][c]) {
            int bit = 1 << a[i][c];
            if (seen & bit) {
              ok = false;
            }
            seen |= bit;
          }
        }
        test(ok);
      }
    }
  }
  std::array<int, 17> best{};
  for (int m = 1; m < (1 << 16); ++m) {
    int a = 0;
    for (int i = 0; i < 16; ++i) {
      if (m >> i & 1) {
        a += i % 4 < 3 && (m >> (i + 1) & 1);
        a += i < 12 && (m >> (i + 4) & 1);
      }
    }
    int n = std::popcount(unsigned(m));
    best[n] = std::max(best[n], a);
  }
  for (int n = 1; n <= 16; ++n) {
    test(square_full_side_contact_limit(n).pairs == best[n]);
  }
  for (int i = 0; i < 300; ++i) {
    std::int64_t n = 1 + g() % 1000000;
    auto z = square_full_side_contact_limit(n);
    auto c = z.full_rows * (z.width - 1) + (z.full_rows - 1) * z.width +
             std::max<std::int64_t>(z.tail - 1, 0) + z.tail;
    test(c == z.pairs && z.width * z.full_rows + z.tail == n);
  }
  for (int n : {1, 3}) {
    for (int m = 0; m < (1 << (n * n)); ++m) {
      Bits a = bits(n, n, m);
      std::vector<int> p(n), q(n);
      std::iota(p.begin(), p.end(), 0);
      std::iota(q.begin(), q.end(), 0);
      bool ok = false;
      do {
        do {
          bool good = true;
          for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
              good &= (a[p[i]][q[j]] == '1') == (i == j || i + j == n - 1);
            }
          }
          ok |= good;
        } while (std::next_permutation(q.begin(), q.end()));
      } while (std::next_permutation(p.begin(), p.end()));
      auto z = cross_diagonal_swap_layout(a);
      test(ok == bool(z));
      if (z) {
        for (int i = 0; i < n; ++i) {
          for (int j = 0; j < n; ++j) {
            test((a[z->rows[i]][z->cols[j]] == '1') == (i == j || i + j == n - 1));
          }
        }
      }
    }
  }
  for (int f : {0, 1, 5}) {
    for (int s : {0, 1, 3}) {
      for (int src = 0; src < 64; ++src) {
        std::vector<int> d(64, 999);
        d[src] = 0;
        using E = std::pair<int, int>;
        std::priority_queue<E, std::vector<E>, std::greater<E>> q;
        q.push({0, src});
        while (!q.empty()) {
          auto [v, x] = q.top();
          q.pop();
          if (v != d[x]) {
            continue;
          }
          auto go = [&](int t, int w) {
            if (v + w < d[t]) {
              d[t] = v + w;
              q.push({d[t], t});
            }
          };
          for (int p = 0; p < 6; ++p) {
            go(x ^ (1 << p), f);
            for (int t = 0; t < 6; ++t) {
              if (std::abs(t / 3 - p / 3) + std::abs(t % 3 - p % 3) == 1 &&
                  ((x >> t) ^ (x >> p)) % 2 != 0) {
                go(x ^ (1 << p) ^ (1 << t), s);
              }
            }
          }
        }
        for (int tar = 0; tar < 64; ++tar) {
          test(binary_retiling_cost(bits(2, 3, src), bits(2, 3, tar), f, s) == d[tar]);
        }
      }
    }
  }
  for (int h = 0; h <= 6; ++h) {
    for (int w = 0; w <= 6; ++w) {
      std::set<int> areas;
      std::vector<Cell> points;
      for (int i = 0; i <= h; ++i) {
        for (int j = 0; j <= w; ++j) {
          points.push_back({i, j});
        }
      }
      for (auto a : points) {
        for (auto b : points) {
          for (auto c : points) {
            areas.insert(std::abs((b.r - a.r) * (c.c - a.c) - (b.c - a.c) * (c.r - a.r)));
          }
        }
      }
      for (int A = 1; A <= h * w + 2; ++A) {
        auto v = box_lattice_triangle_area(w, h, A);
        test(bool(v) == areas.contains(A));
        if (v) {
          auto [a, b, c] = *v;
          test(std::abs((b.r - a.r) * (c.c - a.c) - (b.c - a.c) * (c.r - a.r)) == A);
          for (auto p : *v) {
            test(p.r >= 0 && p.r <= h && p.c >= 0 && p.c <= w);
          }
        }
      }
    }
  }
  std::cout << count << " independent grid comparisons\n";
}
