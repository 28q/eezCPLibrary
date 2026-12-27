#include "../daily/algorithm/BorderRayReversi.hpp"
#include "../daily/algorithm/ThreeRayQueenPathCount.hpp"
#include "../daily/algorithm/NestedRectangleStampDuel.hpp"
#include "../daily/algorithm/SeparatedColorRookCounts.hpp"
#include "../daily/algorithm/SignedRowColumnCollection.hpp"
#include "../daily/algorithm/RowMajorWildcardSort.hpp"
#include "../daily/algorithm/MandatoryDominoWitness.hpp"
#include "../daily/algorithm/DownDiagonalInkClosures.hpp"
#include "../daily/algorithm/SingleToggleComponentProfile.hpp"
#include "../daily/algorithm/UncoveredDominoObjectives.hpp"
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
std::mt19937 gen(348200);
int rnd(int n) { return gen() % n; }
Bits bits(int h, int w, unsigned mask) {
  Bits a(h, std::string(w, '0'));
  for (int i = 0; i < h * w; ++i) {
    a[i / w][i % w] += mask >> i & 1u;
  }
  return a;
}
int queen(const Bits &b) {
  int h = b.size(), w = b[0].size();
  if (b[0][0] == '1') {
    return 0;
  }
  auto f = [&](auto &&self, int i, int j) -> int {
    if (i == h - 1 && j == w - 1) {
      return 1;
    }
    int z = 0;
    for (auto [u, v] : {std::pair{1, 0}, std::pair{0, 1}, std::pair{1, 1}}) {
      int r = i + u, c = j + v;
      while (r < h && c < w && b[r][c] == '0') {
        z += self(self, r, c);
        r += u;
        c += v;
      }
    }
    return z;
  };
  return f(f, 0, 0);
}
int stamps(const Matrix &a, int A, int B, int C, int D) {
  int h = a.size(), w = a[0].size(), best = 0;
  for (int i = 0; i + A <= h; ++i) {
    for (int j = 0; j + B <= w; ++j) {
      int worst = 1 << 27;
      for (int x = 0; x + C <= h; ++x) {
        for (int y = 0; y + D <= w; ++y) {
          int score = 0;
          for (int u = i; u < i + A; ++u) {
            for (int v = j; v < j + B; ++v) {
              if (u < x || u >= x + C || v < y || v >= y + D) {
                score += a[u][v];
              }
            }
          }
          worst = std::min(worst, score);
        }
      }
      best = std::max(best, worst);
    }
  }
  return best;
}
int line_score(const Matrix &a, int rm, int cm) {
  int h = a.size(), w = a[0].size(), z = 0;
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      int r = rm >> i & 1, c = cm >> j & 1;
      if (r && c && a[i][j] < 0) {
        return -99999;
      }
      if (r || c) {
        z += a[i][j];
      }
    }
  }
  return z;
}
bool sorted(const Matrix &a, const std::vector<int> &rows, const std::vector<int> &cols) {
  int last = 0;
  for (int r : rows) {
    for (int c : cols) {
      if (a[r][c]) {
        if (a[r][c] < last) {
          return false;
        }
        last = a[r][c];
      }
    }
  }
  return true;
}
bool brute_sort(const Matrix &a) {
  std::vector<int> rows(a.size()), cols(a[0].size());
  std::iota(rows.begin(), rows.end(), 0);
  std::iota(cols.begin(), cols.end(), 0);
  do {
    do {
      if (sorted(a, rows, cols)) {
        return true;
      }
    } while (std::next_permutation(cols.begin(), cols.end()));
  } while (std::next_permutation(rows.begin(), rows.end()));
  return false;
}
template <class F> void tile_matchings(int h, int w, F f) {
  int n = h * w;
  auto rec = [&](auto &&self, int i, int used) -> void {
    if (i == n) {
      f(used);
      return;
    }
    self(self, i + 1, used);
    if (!(used >> i & 1)) {
      for (int j = i + 1; j < n; ++j) {
        if (!(used >> j & 1) && std::abs(i / w - j / w) + std::abs(i % w - j % w) == 1) {
          self(self, i + 1, used | (1 << i) | (1 << j));
        }
      }
    }
  };
  rec(rec, 0, 0);
}
bool closed(int h, int w, int m) {
  for (int i = 0; i < h - 1; ++i) {
    for (int j = 0; j < w; ++j) {
      if ((m >> (i * w + j) & 1) &&
          (!(m >> ((i + 1) * w + j) & 1) || (j + 1 < w && !(m >> ((i + 1) * w + j + 1) & 1)))) {
        return false;
      }
    }
  }
  return true;
}
int components(int h, int w, int m) {
  int count = 0;
  while (m) {
    int i = std::countr_zero(unsigned(m)), seen = 1 << i;
    for (int t = 0; t < h * w; ++t) {
      int old = seen;
      for (int a = 0; a < h * w; ++a) {
        if (old >> a & 1) {
          for (int b = 0; b < h * w; ++b) {
            if ((m >> b & 1) && std::abs(a / w - b / w) + std::abs(a % w - b % w) == 1) {
              seen |= 1 << b;
            }
          }
        }
      }
      if (old == seen) {
        break;
      }
    }
    m &= ~seen;
    ++count;
  }
  return count;
}
} // namespace
int main() {
  for (int n = 3; n <= 10; ++n) {
    for (int it = 0; it < 20; ++it) {
      BorderRayReversi m(n);
      Bits a(n, std::string(n, '0'));
      for (int i = 1; i < n - 1; ++i) {
        for (int j = 1; j < n - 1; ++j) {
          a[i][j] = '1';
        }
      }
      for (int t = 0; t < 20; ++t) {
        int x = 1 + rnd(n - 2);
        std::int64_t result;
        if (rnd(2)) {
          int r = 1;
          while (a[r][x] == '1') {
            a[r++][x] = '0';
          }
          result = m.down(x);
        } else {
          int c = 1;
          while (a[x][c] == '1') {
            a[x][c++] = '0';
          }
          result = m.right(x);
        }
        int count = 0;
        for (auto &row : a) {
          count += std::count(row.begin(), row.end(), '1');
        }
        ck(result == count && m.remaining() == count);
      }
    }
  }
  for (int m = 0; m < 4096; ++m) {
    auto b = bits(3, 4, m);
    int mod = 1 + rnd(301);
    ck(three_ray_queen_path_count(b, mod) == unsigned(queen(b) % mod));
  }
  for (int it = 0; it < 680; ++it) {
    int h = 1 + rnd(4), w = 1 + rnd(5), A = 1 + rnd(h), B = 1 + rnd(w), C = 1 + rnd(h),
        D = 1 + rnd(w);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (int &x : row) {
        x = rnd(11);
      }
    }
    ck(nested_rectangle_stamp_duel(a, A, B, C, D) == stamps(a, A, B, C, D));
  }
  for (int h = 1; h <= 3; ++h) {
    for (int w = 1; w <= 3; ++w) {
      int n = h * w;
      std::vector<std::vector<int>> values(n + 1, std::vector<int>(n + 1));
      for (int b = 0; b < 1 << n; ++b) {
        for (int x = ((1 << n) - 1) ^ b, m = x;; m = (m - 1) & x) {
          bool ok = true;
          for (int i = 0; i < n; ++i) {
            if (b >> i & 1) {
              for (int j = 0; j < n; ++j) {
                if ((m >> j & 1) && (i / w == j / w || i % w == j % w)) {
                  ok = false;
                }
              }
            }
          }
          if (ok) {
            ++values[std::popcount(unsigned(b))][std::popcount(unsigned(m))];
          }
          if (!m) {
            break;
          }
        }
      }
      for (int b = 0; b <= n; ++b) {
        for (int x = 0; x <= n; ++x) {
          ck(separated_color_rook_counts(h, w, b, x) == values[b][x]);
        }
      }
    }
  }
  for (int it = 0; it < 640; ++it) {
    int h = 1 + rnd(4), w = 1 + rnd(4);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (int &x : row) {
        x = rnd(15) - 7;
      }
    }
    int best = 0;
    for (int r = 0; r < 1 << h; ++r) {
      for (int c = 0; c < 1 << w; ++c) {
        best = std::max(best, line_score(a, r, c));
      }
    }
    auto p = signed_row_column_collection(a);
    int rm = 0, cm = 0;
    for (int r : p.rows) {
      rm |= 1 << r;
    }
    for (int c : p.columns) {
      cm |= 1 << c;
    }
    ck(p.score == best && line_score(a, rm, cm) == best);
  }
  for (int it = 0; it < 600; ++it) {
    int h = 1 + rnd(4), w = 1 + rnd(4);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (int &x : row) {
        x = rnd(10) < 5 ? 0 : 1 + rnd(4);
      }
    }
    auto p = row_major_wildcard_sort(a);
    ck(bool(p) == brute_sort(a));
    if (p) {
      ck(sorted(a, p->rows, p->columns));
      int last = 1;
      for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
          int old = a[p->rows[i]][p->columns[j]], v = p->completed[i][j];
          ck(v >= last && (!old || old == v));
          last = v;
        }
      }
    }
  }
  for (int it = 0; it < 870; ++it) {
    int h = 1 + rnd(3), w = 1 + rnd(4), n = h * w, need = 0, ban = 0;
    Bits a(h, std::string(w, '?'));
    for (int i = 0; i < n; ++i) {
      char x = "12?"[rnd(3)];
      a[i / w][i % w] = x;
      if (x == '2') {
        need |= 1 << i;
      }
      if (x == '1') {
        ban |= 1 << i;
      }
    }
    bool yes = false;
    tile_matchings(h, w, [&](int m) {
      if (!(m & ban) && (m & need) == need) {
        yes = true;
      }
    });
    auto q = mandatory_domino_witness(a);
    ck(bool(q) == yes);
    if (q) {
      int used = 0;
      for (auto [p, b] : *q) {
        ck(std::abs(p.r - b.r) + std::abs(p.c - b.c) == 1);
        int m = (1 << (p.r * w + p.c)) | (1 << (b.r * w + b.c));
        ck(!(used & m));
        used |= m;
      }
      ck(!(used & ban) && (used & need) == need);
    }
  }
  for (int h = 1; h <= 3; ++h) {
    for (int w = 1; w <= 3; ++w) {
      for (int mask = 0; mask < 1 << (h * w); ++mask) {
        int count = 0;
        for (int m = mask; m < 1 << (h * w); m = (m + 1) | mask) {
          if (closed(h, w, m)) {
            ++count;
          }
        }
        int mod = 1 + rnd(919);
        auto a = bits(h, w, mask);
        ck(down_diagonal_ink_closures(a, mod) == unsigned(count % mod));
        auto [base, after] = single_toggle_component_profile(a);
        ck(base == components(h, w, mask));
        for (int i = 0; i < h * w; ++i) {
          ck(after[i / w][i % w] == components(h, w, mask ^ (1 << i)));
        }
      }
    }
  }
  for (int it = 0; it < 400; ++it) {
    int h = 1 + rnd(3), w = 1 + rnd(4), n = h * w;
    std::vector<std::vector<std::int64_t>> a(h, std::vector<std::int64_t>(w));
    std::vector<std::vector<std::uint64_t>> b(h, std::vector<std::uint64_t>(w));
    for (int i = 0; i < n; ++i) {
      a[i / w][i % w] = rnd(30) - 15;
      b[i / w][i % w] = (std::uint64_t(gen()) << 32) | gen();
    }
    std::int64_t bs = -999999;
    std::uint64_t bx = 0;
    tile_matchings(h, w, [&](int m) {
      std::int64_t s = 0;
      std::uint64_t x = 0;
      for (int i = 0; i < n; ++i) {
        if (!(m >> i & 1)) {
          s += a[i / w][i % w];
          x ^= b[i / w][i % w];
        }
      }
      bs = std::max(bs, s);
      bx = std::max(bx, x);
    });
    ck(uncovered_domino_sum(a) == bs);
    ck(uncovered_domino_xor(b) == bx);
  }
  std::cout << checks << " independent checks\n";
}
