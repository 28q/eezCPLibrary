#include "../daily/algorithm/SingleDepotCoverRadius.hpp"
#include "../daily/algorithm/VisitedCellSkipWalk.hpp"
#include "../daily/algorithm/RowRangeRectangle.hpp"
#include "../daily/algorithm/SightlineEliminationRounds.hpp"
#include "../daily/algorithm/SupportedLetterAssembly.hpp"
#include "../daily/algorithm/LipschitzRaiseClosure.hpp"
#include "../daily/algorithm/DoubleArmElbowPlots.hpp"
#include "../daily/algorithm/PascalSumTrail.hpp"
#include "../daily/algorithm/RectangularHoleSurvival.hpp"
#include "../daily/algorithm/TriangularPaintingDuel.hpp"
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int checks = 0;
void ck(bool b) {
  if (!b) {
    throw std::runtime_error("mismatch at " + std::to_string(checks));
  }
  ++checks;
}
std::mt19937 rng(281234);
int rd(int n) { return rng() % n; }
void numeric() {
  for (int it = 0; it < 2000; ++it) {
    int h = 1 + rd(6), w = 1 + rd(6), n = h * w, k = rd(9);
    Matrix a(h, std::vector<int>(w));
    Bits b(h, std::string(w, '0'));
    for (int i = 0; i < n; ++i) {
      a[i / w][i % w] = 1 + rd(14);
      b[i / w][i % w] += rd(2);
    }
    auto distance = [&](int i, int j) { return std::abs(i / w - j / w) + std::abs(i % w - j % w); };
    int rad = 1000;
    for (int pos = 0; pos < n; ++pos) {
      int bad = 0;
      for (int i = 0; i < n; ++i) {
        int v = distance(pos, i);
        for (int j = 0; j < n; ++j) {
          if (b[j / w][j % w] == '1') {
            v = std::min(v, distance(i, j));
          }
        }
        bad = std::max(bad, v);
      }
      rad = std::min(rad, bad);
    }
    auto p = single_depot_cover_radius(b);
    ck(p.radius == rad);
    for (int i = 0; i < n; ++i) {
      int v = 1000;
      for (int j = 0; j < n; ++j) {
        if (b[j / w][j % w] == '1' || (p.added && *p.added == Cell{j / w, j % w})) {
          v = std::min(v, distance(i, j));
        }
      }
      ck(v <= p.radius);
    }
    int rect = 0;
    for (int r = 0; r < h; ++r) {
      for (int y = r; y < h; ++y) {
        for (int c = 0; c < w; ++c) {
          for (int x = c; x < w; ++x) {
            bool ok = true;
            for (int i = r; i <= y; ++i) {
              auto [mn, mx] = std::minmax_element(a[i].begin() + c, a[i].begin() + x + 1);
              ok &= (*mx - *mn <= k);
            }
            if (ok) {
              rect = std::max(rect, (y - r + 1) * (x - c + 1));
            }
          }
        }
      }
    }
    ck(row_range_rectangle(a, k) == rect);
    Matrix orig = a;
    auto raised = lipschitz_raise_closure(a);
    std::int64_t add = 0;
    bool changed;
    do {
      changed = false;
      for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
          if (distance(i, j) == 1 && a[j / w][j % w] + 1 < a[i / w][i % w]) {
            ++a[j / w][j % w];
            ++add;
            changed = true;
          }
        }
      }
    } while (changed);
    ck(raised.heights == a && raised.added == add);
    a = orig;
    std::vector<std::int64_t> sums;
    while (true) {
      std::int64_t sum = 0;
      std::vector<int> lost;
      for (int i = 0; i < n; ++i) {
        int v = a[i / w][i % w];
        if (v == 0) {
          continue;
        }
        sum += v;
        int tot = 0, cnt = 0;
        for (int d = 0; d < 4; ++d) {
          for (int step = 1;; ++step) {
            int r = i / w + detail::dr[d] * step, c = i % w + detail::dc[d] * step;
            if (r < 0 || r >= h || c < 0 || c >= w) {
              break;
            }
            if (a[r][c]) {
              tot += a[r][c];
              ++cnt;
              break;
            }
          }
        }
        if (tot > v * cnt) {
          lost.push_back(i);
        }
      }
      sums.push_back(sum);
      if (lost.empty()) {
        break;
      }
      for (int i : lost) {
        a[i / w][i % w] = 0;
      }
    }
    auto game = sightline_elimination_rounds(orig);
    ck(game.sums == sums &&
       game.total == std::accumulate(sums.begin(), sums.end(), std::int64_t{}));
    std::int64_t elbows = 0;
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        for (int u : {-1, 1}) {
          for (int v : {-1, 1}) {
            for (int x = 2; x <= w; ++x) {
              for (int y = 2; y <= h; ++y) {
                if (x != 2 * y && y != 2 * x) {
                  continue;
                }
                bool all = true;
                for (int j = 0; j < x && all; ++j) {
                  int e = c + v * j;
                  all = e >= 0 && e < w && b[r][e] == '1';
                }
                for (int i = 0; i < y && all; ++i) {
                  int e = r + u * i;
                  all = e >= 0 && e < h && b[e][c] == '1';
                }
                elbows += all;
              }
            }
          }
        }
      }
    }
    ck(double_arm_elbow_plots(b) == elbows);
  }
}
void walks() {
  for (int it = 0; it < 8000; ++it) {
    int h = 1 + rd(9), w = 1 + rd(9);
    Cell a{rd(h), rd(w)}, p = a;
    std::set<std::pair<int, int>> vis{{a.r, a.c}};
    std::string s;
    bool ok = true;
    int L = rd(15);
    for (int t = 0; t < L; ++t) {
      int d = rd(4);
      s += "NESW"[d];
      if (!ok) {
        continue;
      }
      do {
        p.r += detail::dr[d];
        p.c += detail::dc[d];
      } while (vis.count({p.r, p.c}));
      ok = p.r >= 0 && p.r < h && p.c >= 0 && p.c < w;
      if (ok) {
        vis.emplace(p.r, p.c);
      }
    }
    auto q = visited_cell_skip_walk(h, w, a, s);
    ck(bool(q) == ok && (!q || *q == p));
  }
  for (int it = 0; it < 2500; ++it) {
    int h = 1 + rd(9), w = 1 + rd(9);
    int a = rd(h), b = rd(w), c = a + rd(h - a), d = b + rd(w - b);
    std::vector<double> dp(h * w);
    dp[0] = 1;
    for (int i = 0; i < h * w; ++i) {
      int r = i / w, x = i % w;
      if (a <= r && r <= c && b <= x && x <= d) {
        dp[i] = 0;
        continue;
      }
      if (r + 1 < h) {
        dp[i + w] += dp[i] * (x + 1 == w ? 1. : 0.5);
      }
      if (x + 1 < w) {
        dp[i + 1] += dp[i] * (r + 1 == h ? 1. : 0.5);
      }
    }
    ck(std::abs(rectangular_hole_survival(h, w, {a, b}, {c, d}) - dp.back()) < 1e-12L);
  }
  for (int it = 0; it < 3000; ++it) {
    int h = 1 + rd(4), w = 1 + rd(4);
    Bits a(h, std::string(w, 'A'));
    std::set<char> vs;
    for (auto &r : a) {
      for (char &c : r) {
        c += rd(5);
        vs.insert(c);
      }
    }
    std::string order(vs.begin(), vs.end());
    std::optional<std::string> best;
    do {
      bool possible = true;
      Bits filled(h, std::string(w, '.'));
      for (char z : order) {
        for (int r = 0; r < h; ++r) {
          for (int c = 0; c < w; ++c) {
            if (a[r][c] == z) {
              filled[r][c] = z;
            }
          }
        }
        for (int r = 0; r + 1 < h; ++r) {
          for (int c = 0; c < w; ++c) {
            if (filled[r][c] != '.' && filled[r + 1][c] == '.') {
              possible = false;
            }
          }
        }
      }
      if (possible) {
        best = order;
        break;
      }
    } while (std::next_permutation(order.begin(), order.end()));
    ck(best == supported_letter_assembly(a));
  }
}
void triangles() {
  std::int64_t C[64][64] = {};
  for (int r = 0; r < 64; ++r) {
    C[r][0] = C[r][r] = 1;
    for (int c = 1; c < r; ++c) {
      C[r][c] = std::min<std::int64_t>(2000000000, C[r - 1][c - 1] + C[r - 1][c]);
    }
  }
  for (int it = 0; it < 6000; ++it) {
    int target = it < 1000 ? it + 1 : (it == 1000 ? 1000000000 : 1 + rd(1000000000));
    auto p = pascal_sum_trail(target);
    bool ok = !p.empty() && p.front() == Cell{0, 0} && p.size() <= 500;
    std::set<std::pair<int, int>> t;
    std::int64_t sum = 0;
    for (std::size_t k = 0; k < p.size(); ++k) {
      auto [r, c] = p[k];
      if (r < 0 || r >= 64 || c < 0 || c > r) {
        ok = false;
        break;
      }
      ok &= t.emplace(r, c).second;
      if (k) {
        int x = c - p[k - 1].c, y = r - p[k - 1].r;
        ok &= std::max({std::abs(x), std::abs(y), std::abs(x - y)}) == 1;
      }
      sum += C[r][c];
    }
    ck(ok && sum == target);
  }
  for (int it = 0; it < 1400; ++it) {
    int s = 2 + rd(2), n = s * s, ia = rd(n), ib = rd(n - 1);
    if (ib >= ia) {
      ++ib;
    }
    std::vector<Cell> cells;
    for (int r = 0; r < s; ++r) {
      for (int c = 0; c <= 2 * r; ++c) {
        cells.push_back({r, c});
      }
    }
    std::vector<Cell> blocks;
    std::vector<int> used(n);
    used[ia] = used[ib] = 1;
    for (int i = 0; i < n; ++i) {
      if (!used[i] && rd(3) == 0) {
        used[i] = 1;
        blocks.push_back(cells[i]);
      }
    }
    auto neighbors = [&](int i, int j) {
      auto [r, c] = cells[i];
      auto [v, d] = cells[j];
      if (r == v) {
        return std::abs(c - d) == 1;
      }
      if (r > v) {
        return (d % 2 == 0) && r == v + 1 && c == d + 1;
      }
      return (c % 2 == 0) && v == r + 1 && d == c + 1;
    };
    auto f = [&](auto &&self, int a, int b, bool second, bool prev) -> int {
      int v = second ? 100 : -100;
      bool move = false;
      for (int i = 0; i < n; ++i) {
        if (!used[i] && neighbors(second ? b : a, i)) {
          move = true;
          used[i] = 1;
          int t = second ? -1 + self(self, a, i, false, false) : 1 + self(self, i, b, true, false);
          used[i] = 0;
          if (second) {
            v = std::min(v, t);
          } else {
            v = std::max(v, t);
          }
        }
      }
      return move ? v : (prev ? 0 : self(self, a, b, !second, true));
    };
    ck(triangular_painting_duel(s, cells[ia], cells[ib], blocks) == f(f, ia, ib, false, false));
  }
}
} // namespace
int main() {
  numeric();
  walks();
  triangles();
  ck(row_range_rectangle({{INT32_MIN, INT32_MAX}}, INT64_MAX) == 2);
  ck(lipschitz_raise_closure({{INT32_MAX, INT32_MIN}}).added == 4294967294LL);
  std::cout << checks << " independent board comparisons\n";
}
