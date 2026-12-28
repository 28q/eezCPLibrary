#include "../daily/algorithm/ChebyshevSensorTiling.hpp"
#include "../daily/algorithm/BudgetedMonotonePrize.hpp"
#include "../daily/algorithm/EqualDisjointClearSquares.hpp"
#include "../daily/algorithm/OccludedGuardSight.hpp"
#include "../daily/algorithm/ClosedLandComponents.hpp"
#include "../daily/algorithm/FreeSquareRectangleTiling.hpp"
#include "../daily/algorithm/EmptyPointFrame.hpp"
#include "../daily/algorithm/SouthEastJumpGain.hpp"
#include "../daily/algorithm/FenceSpanSquare.hpp"
#include "../daily/algorithm/RookBishopQueenCapture.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::board;
int checks;
void test(bool x) {
  assert(x);
  ++checks;
}
int main() {
  std::mt19937 g(420081);
  for (int t = 0; t < 700; ++t) {
    int h = 1 + g() % 5, w = 1 + g() % 5, n = h * w;
    Bits a(h, std::string(w, '0')), b(h, std::string(w, '.'));
    Matrix cost(h, std::vector<int>(w)), pr = cost;
    for (int i = 0; i < n; ++i) {
      a[i / w][i % w] += g() % 2;
      b[i / w][i % w] = ".#G."[g() % 4];
      cost[i / w][i % w] = g() % 3;
      pr[i / w][i % w] = int(g() % 11) - 5;
    }
    int top = g() % 11;
    std::vector<std::optional<std::int64_t>> bs(top + 1);
    auto brute = [&](auto &&self, int r, int c, int fee, int prize) -> void {
      fee += cost[r][c];
      prize += pr[r][c];
      if (fee > top) {
        return;
      }
      if (r == h - 1 && c == w - 1) {
        for (int k = fee; k <= top; ++k) {
          if (!bs[k] || prize > *bs[k]) {
            bs[k] = prize;
          }
        }
        return;
      }
      if (r + 1 < h) {
        self(self, r + 1, c, fee, prize);
      }
      if (c + 1 < w) {
        self(self, r, c + 1, fee, prize);
      }
    };
    brute(brute, 0, 0, 0, 0);
    test(budgeted_monotone_prize(cost, pr, top) == bs);
    auto sight = occluded_guard_sight(b);
    int num = 0;
    for (int i = 0; i < n; ++i) {
      int bits = 0;
      for (int j = 0; j < n; ++j) {
        if (b[j / w][j % w] == 'G' && b[i / w][i % w] == '.' &&
            (j / w == i / w || j % w == i % w)) {
          int step = j / w == i / w ? (i > j ? 1 : -1) : (i > j ? w : -w);
          bool ok = true;
          for (int p = j + step; p != i; p += step) {
            ok &= b[p / w][p % w] == '.';
          }
          if (ok) {
            bits |= 1 << (j / w == i / w ? (i > j ? 1 : 3) : (i > j ? 2 : 0));
          }
        }
      }
      test(sight.directions[i / w][i % w] == bits);
      num += b[i / w][i % w] == '.' && !bits;
    }
    test(sight.blind == num);
    auto clear = [&](Cell p, int s) {
      if (p.r < 0 || p.c < 0 || p.r + s > h || p.c + s > w) {
        return false;
      }
      for (int i = p.r; i < p.r + s; ++i) {
        for (int j = p.c; j < p.c + s; ++j) {
          if (a[i][j] != '1') {
            return false;
          }
        }
      }
      return true;
    };
    int best = 0;
    for (int s = 1; s <= std::min(h, w); ++s) {
      for (int i = 0; i < n; ++i) {
        if (clear({i / w, i % w}, s)) {
          for (int j = 0; j < i; ++j) {
            if ((std::abs(i / w - j / w) >= s || std::abs(i % w - j % w) >= s) &&
                clear({j / w, j % w}, s)) {
              best = s;
            }
          }
        }
      }
    }
    auto square = equal_disjoint_clear_squares(a);
    test((square ? square->side : 0) == best);
    if (square) {
      test(clear(square->a, best) && clear(square->b, best) &&
           (std::abs(square->a.r - square->b.r) >= best ||
            std::abs(square->a.c - square->b.c) >= best));
    }
    auto closed = closed_land_components(a);
    std::set<int> ids;
    int total = 0;
    for (int i = 0; i < n; ++i) {
      int expected = 0;
      if (a[i / w][i % w] == '1') {
        std::set<int> q{i};
        for (int round = 0; round < n; ++round) {
          for (int p : q) {
            for (int x = 0; x < n; ++x) {
              if (a[x / w][x % w] == '1' &&
                  std::abs(p / w - x / w) + std::abs(p % w - x % w) == 1) {
                q.insert(x);
              }
            }
          }
        }
        bool edge = false;
        for (int p : q) {
          edge |= p / w == 0 || p / w == h - 1 || p % w == 0 || p % w == w - 1;
        }
        if (!edge) {
          expected = q.size();
        }
      }
      int id = closed.label[i / w][i % w];
      test((id < 0 ? 0 : closed.area.at(id)) == expected);
      if (id >= 0) {
        ids.insert(id);
        ++total;
      }
    }
    test(total == closed.total && ids.size() == closed.area.size());
    int radius = g() % 4;
    ChebyshevSensorTiling grid(h, w, radius);
    std::set<int> touched;
    for (int rr = 0; rr < grid.rows(); ++rr) {
      for (int cc = 0; cc < grid.cols(); ++cc) {
        auto u = grid.center(rr, cc);
        test(u.r >= 0 && u.r < h && u.c >= 0 && u.c < w);
        for (int t = 0; t < n; ++t) {
          if (std::max(std::abs(t / w - u.r), std::abs(t % w - u.c)) <= radius) {
            touched.insert(t);
          }
        }
      }
    }
    test(int(touched.size()) == n);
    if (n <= 12) {
      int best = n;
      for (int mask = 0; mask < (1 << n); ++mask) {
        if (std::popcount(unsigned(mask)) < best) {
          int hit = 0;
          for (int j = 0; j < n; ++j) {
            if (mask >> j & 1) {
              for (int t = 0; t < n; ++t) {
                if (std::max(std::abs(j / w - t / w), std::abs(j % w - t % w)) <= radius) {
                  hit |= 1 << t;
                }
              }
            }
          }
          if (hit == (1 << n) - 1) {
            best = std::popcount(unsigned(mask));
          }
        }
      }
      test(grid.count() == best);
    }
    int val = -999;
    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j < n; ++j) {
        if (i / w <= j / w && i % w <= j % w) {
          val = std::max(val, pr[j / w][j % w] - pr[i / w][i % w]);
        }
      }
    }
    auto z = south_east_jump_gain(pr);
    test((z ? z->gain : -999) == val);
    if (z) {
      test(z->from.r <= z->to.r && z->from.c <= z->to.c && z->from != z->to &&
           pr[z->to.r][z->to.c] - pr[z->from.r][z->from.c] == val);
    }
  }
  for (int h = 1; h <= 5; ++h) {
    for (int w = 1; w <= 5; ++w) {
      std::map<unsigned, int> memo;
      unsigned full = (1u << (h * w)) - 1;
      auto solve = [&](auto &&self, unsigned mask) -> int {
        if (mask == full) {
          return 0;
        }
        if (memo.contains(mask)) {
          return memo[mask];
        }
        int p = std::countr_one(mask), r = p / w, c = p % w, best = h * w;
        for (int s = 1; r + s <= h && c + s <= w; ++s) {
          unsigned piece = 0;
          for (int i = r; i < r + s; ++i) {
            for (int j = c; j < c + s; ++j) {
              piece |= 1u << (i * w + j);
            }
          }
          if (mask & piece) {
            break;
          }
          best = std::min(best, 1 + self(self, mask | piece));
        }
        return memo[mask] = best;
      };
      auto z = free_square_rectangle_tiling(h, w);
      test(int(z.size()) == solve(solve, 0));
      Matrix cnt(h, std::vector<int>(w));
      for (auto p : z) {
        for (int i = p.at.r; i < p.at.r + p.side; ++i) {
          for (int j = p.at.c; j < p.at.c + p.side; ++j) {
            ++cnt.at(i).at(j);
          }
        }
      }
      for (auto &r : cnt) {
        for (int x : r) {
          test(x == 1);
        }
      }
    }
  }
  for (int t = 0; t < 3000; ++t) {
    std::vector<Cell> pts;
    std::vector<int> row, col;
    for (int i = 0; i < 5; ++i) {
      if (g() % 2) {
        row.push_back(i);
      }
      if (g() % 2) {
        col.push_back(i - 2);
      }
      for (int j = 0; j < 6; ++j) {
        if (g() % 3 == 0) {
          pts.push_back({i, j});
        }
      }
    }
    int best = 0;
    for (auto p : pts) {
      for (auto q : pts) {
        if (p.r < q.r && p.c < q.c) {
          int n = 0;
          bool r = false, s = false;
          for (auto v : pts) {
            n += p.r <= v.r && v.r <= q.r && p.c <= v.c && v.c <= q.c;
            r |= v == Cell{p.r, q.c};
            s |= v == Cell{q.r, p.c};
          }
          if (n == 4 && r && s) {
            best = std::max(best, (q.r - p.r) * (q.c - p.c));
          }
        }
      }
    }
    auto f = empty_point_frame(pts);
    test((f ? f->area : 0) == std::uint64_t(best));
    int bestf = 0;
    for (int i : row) {
      for (int j : row) {
        for (int a : col) {
          for (int b : col) {
            if (i < j && a < b && j - i == b - a) {
              bestf = std::max(bestf, b - a);
            }
          }
        }
      }
    }
    auto v = fence_span_square(row, col);
    test((v ? v->side : 0) == bestf);
  }
  for (int t = 0; t < 4000; ++t) {
    int u = g() % 64, v = g() % 64, w = g() % 64;
    if (u == v || u == w || v == w) {
      continue;
    }
    Cell r{u / 8, u % 8}, b{v / 8, v % 8}, q{w / 8, w % 8};
    auto legal = [](Cell s, Cell dst, Cell block, bool rook) {
      for (int x = -1; x <= 1; ++x) {
        for (int y = -1; y <= 1; ++y) {
          if ((!x && !y) || (rook != (x * y == 0))) {
            continue;
          }
          for (Cell p{s.r + x, s.c + y}; p.r >= 0 && p.r < 8 && p.c >= 0 && p.c < 8 && p != block;
               p = {p.r + x, p.c + y}) {
            if (p == dst) {
              return true;
            }
          }
        }
      }
      return false;
    };
    bool direct = legal(r, q, b, true) || legal(b, q, r, false);
    auto trace = rook_bishop_queen_capture(r, b, q);
    test(trace.size() == (direct ? 1u : 2u));
    for (auto move : trace) {
      test(legal(move.rook ? r : b, move.to, move.rook ? b : r, move.rook));
      (move.rook ? r : b) = move.to;
    }
    test(r == q || b == q);
  }
  std::cout << checks << " independent grid comparisons\n";
}
