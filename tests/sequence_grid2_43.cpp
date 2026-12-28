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
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::board;
int times;
void test(bool ok) {
  assert(ok);
  ++times;
}
int main() {
  std::mt19937 g(432119);
  for (int t = 0; t < 550; ++t) {
    int h = 1 + g() % 6, w = 1 + g() % 6;
    std::vector<FloodSource> s;
    for (int i = 0; i < 5; ++i) {
      if (g() % 3) {
        s.push_back({{int(g() % h), int(g() % w)}, int(g() % 11) - 5});
      }
    }
    auto z = priority_color_flood(h, w, s);
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        int dt = 999, c = 0;
        for (auto p : s) {
          int v = std::abs(p.at.r - i) + std::abs(p.at.c - j);
          if (v < dt) {
            dt = v;
            c = p.color;
          } else if (v == dt) {
            c = std::max(c, p.color);
          }
        }
        test(z.time[i][j] == (dt == 999 ? -1 : dt) && z.color[i][j] == c);
      }
    }
    Matrix a(h);
    std::vector<std::vector<std::uint32_t>> b(h);
    for (int i = 0; i < h; ++i) {
      int n = g() % 5;
      for (int j = 0; j < n; ++j) {
        int x = int(g() % 12) - 4;
        a[i].push_back(x);
        b[i].push_back(g() % 7 == 0 ? g() : (g() % 64));
      }
      std::sort(a[i].begin(), a[i].end());
    }
    std::vector<std::int64_t> all;
    std::optional<std::uint32_t> best;
    auto dfs = [&](auto &&self, int i, int sum, std::uint32_t v) -> void {
      if (i == h) {
        all.push_back(sum);
        if (!best || v < *best) {
          best = v;
        }
        return;
      }
      for (std::size_t j = 0; j < a[i].size(); ++j) {
        self(self, i + 1, sum + a[i][j], v | b[i][j]);
      }
    };
    dfs(dfs, 0, 0, 0);
    std::sort(all.begin(), all.end());
    int K = g() % 18;
    if (int(all.size()) > K) {
      all.resize(K);
    }
    test(all == k_smallest_row_selections(a, K));
    auto o = minimum_row_choice_or(b);
    test(bool(o) == bool(best));
    if (o) {
      std::uint32_t val = 0;
      for (int i = 0; i < h; ++i) {
        val |= b[i].at(o->columns[i]);
      }
      test(val == *best && val == o->mask);
    }
    Matrix raw(h, std::vector<int>(w));
    for (auto &r : raw) {
      for (int &x : r) {
        x = g() % 3;
      }
    }
    auto copy = raw;
    auto per = alternating_row_shift_period(raw);
    int pi = 0;
    for (int k = 1; k <= 3 * w; ++k) {
      for (int i = 0; i < h; ++i) {
        auto &r = copy[i];
        if (i % 2) {
          std::rotate(r.begin(), r.end() - 1, r.end());
        } else {
          std::rotate(r.begin(), r.begin() + 1, r.end());
        }
      }
      if (!pi && raw == copy) {
        pi = k;
      }
      test(per.returns_after(k) == (raw == copy));
    }
    test(per.period == pi);
    std::vector<IntegerRowDisk> disks;
    for (int i = 0; i < 5; ++i) {
      if (g() % 4) {
        disks.push_back({int(g() % 9) - 4, int(g() % 9) - 4, int(g() % 4)});
      }
    }
    std::set<std::pair<int, int>> brute;
    for (int r = -8; r <= 8; ++r) {
      for (int c = -8; c <= 8; ++c) {
        for (auto p : disks) {
          if ((p.x - c) * (p.x - c) + (p.y - r) * (p.y - r) <= p.r * p.r) {
            brute.emplace(r, c);
          }
        }
      }
    }
    auto u = integer_disk_union_rows(disks);
    std::set<std::pair<int, int>> set;
    for (auto &[r, sp] : u.rows) {
      int last = -100;
      for (auto [l, hi] : sp) {
        test(last + 1 < l);
        for (auto x = l; x <= hi; ++x) {
          set.emplace(r, x);
        }
        last = hi;
      }
    }
    test(set == brute && u.count == brute.size());
    std::vector<ClosedCoverageRect> rs;
    std::vector<Cell> qs;
    for (int i = 0; i < 15; ++i) {
      int x = int(g() % 20) - 10, y = int(g() % 20) - 10, X = x + g() % 5, Y = y + g() % 5;
      rs.push_back({x, y, X, Y});
      qs.push_back({int(g() % 25) - 12, int(g() % 25) - 12});
    }
    auto cov = batch_rectangle_coverage_depth(rs, qs);
    for (int j = 0; j < 15; ++j) {
      int n = 0;
      for (auto r : rs) {
        n += r.x0 <= qs[j].c && qs[j].c <= r.x1 && r.y0 <= qs[j].r && qs[j].r <= r.y1;
      }
      test(cov[j] == n);
    }
  }
  for (int t = 0; t < 350; ++t) {
    int side = 2 + g() % 4;
    std::vector<Cell> p;
    for (int r = 0; r <= side; ++r) {
      for (int c = 0; c <= side; ++c) {
        if (!r || !c || r == side || c == side) {
          p.push_back({r, c});
        }
      }
    }
    std::shuffle(p.begin(), p.end(), g);
    p.resize(4 + g() % (std::min(11, int(p.size())) - 3));
    int k = 4 + g() % (p.size() - 3);
    int best = 0;
    for (unsigned m = 0; m < (1u << p.size()); ++m) {
      if (std::popcount(m) == k) {
        int v = 100;
        for (std::size_t i = 0; i < p.size(); ++i) {
          if (m >> i & 1) {
            for (std::size_t j = 0; j < i; ++j) {
              if (m >> j & 1) {
                v = std::min(v, std::abs(p[i].r - p[j].r) + std::abs(p[i].c - p[j].c));
              }
            }
          }
        }
        best = std::max(best, v);
      }
    }
    auto z = boundary_point_dispersion(side, p, k);
    test(z.distance == best && int(z.ids.size()) == k);
    for (int i = 0; i < k; ++i) {
      for (int j = 0; j < i; ++j) {
        test(std::abs(p[z.ids[i]].r - p[z.ids[j]].r) + std::abs(p[z.ids[i]].c - p[z.ids[j]].c) >=
             best);
      }
    }
  }
  for (int sr = 0; sr <= 5; ++sr) {
    for (int sc = 0; sc <= 5; ++sc) {
      constexpr int N = 28;
      Matrix d(N, std::vector<int>(N, -1));
      d[sr][sc] = 0;
      for (int r = sr; r < N; ++r) {
        for (int c = sc; c < N; ++c) {
          if (d[r][c] >= 0) {
            int m = std::max(r, c);
            if (!m) {
              continue;
            }
            for (auto q : {Cell{r + m, c}, Cell{r, c + m}}) {
              if (q.r < N && q.c < N && (d[q.r][q.c] < 0 || d[q.r][q.c] > d[r][c] + 1)) {
                d[q.r][q.c] = d[r][c] + 1;
              }
            }
          }
        }
      }
      for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
          auto ans = max_coordinate_steps({sr, sc}, {i, j});
          test((ans ? int(ans->size()) - 1 : -1) == d[i][j]);
          if (ans) {
            test(ans->front() == Cell{sr, sc} && ans->back() == Cell{i, j});
            for (std::size_t k = 1; k < ans->size(); ++k) {
              auto [x, y] = (*ans)[k - 1];
              int m = std::max(x, y);
              test((*ans)[k] == Cell{x + m, y} || (*ans)[k] == Cell{x, y + m});
            }
          }
        }
      }
    }
  }
  for (int k = 0; k < 7; ++k) {
    RecursiveQuadrantRanks z(k);
    std::uint64_t rank = 0;
    auto visit = [&](auto &&self, int r, int c, int n) -> void {
      if (n == 1) {
        test(z.rank({r, c}) == rank && z.cell(rank) == Cell{r, c});
        ++rank;
        return;
      }
      int m = n / 2;
      self(self, r, c + m, m);
      self(self, r + m, c + m, m);
      self(self, r + m, c, m);
      self(self, r, c, m);
    };
    visit(visit, 0, 0, z.side());
  }
  for (int w = 0; w <= 5; ++w) {
    std::vector<unsigned> pieces;
    for (int c = 0; c < w; ++c) {
      pieces.push_back(3u << (2 * c));
      if (c + 1 < w) {
        for (unsigned p : {5u, 10u, 7u, 11u, 13u, 14u}) {
          pieces.push_back(p << (2 * c));
        }
      }
    }
    unsigned full = (1u << (2 * w)) - 1;
    std::map<unsigned, int> dp{{full, 1}};
    auto solve = [&](auto &&self, unsigned v) -> int {
      if (dp.contains(v)) {
        return dp.at(v);
      }
      int n = 0;
      for (auto p : pieces) {
        if ((p & v) == 0 && (p & (1u << std::countr_one(v)))) {
          n += self(self, v | p);
        }
      }
      return dp[v] = n;
    };
    for (unsigned mask = 0; mask <= full; ++mask) {
      std::vector<int> blocked;
      for (int c = 0; c < w; ++c) {
        blocked.push_back(mask >> (2 * c) & 3);
      }
      test(two_strip_domino_tromino(blocked, 1000000007) == unsigned(solve(solve, mask)));
    }
  }
  std::cout << times << " independent grid comparisons\n";
}
