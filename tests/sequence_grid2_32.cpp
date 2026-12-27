#include "../daily/algorithm/SquareSumBudgetWindow.hpp"
#include "../daily/algorithm/ValueTollFallingPath.hpp"
#include "../daily/algorithm/ComponentBoundaryRecolor.hpp"
#include "../daily/algorithm/ParallelDiagonalOrdering.hpp"
#include "../daily/algorithm/UniformRowsAfterColumnFlips.hpp"
#include "../daily/algorithm/SmoothPatchAverageFilter.hpp"
#include "../daily/algorithm/SharedLineStoneRemoval.hpp"
#include "../daily/algorithm/AisleFamilySeatPacking.hpp"
#include "../daily/algorithm/AnchoredXorOrderStatistic.hpp"
#include "../daily/algorithm/DynamicCornerSquareMultiset.hpp"
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int checks = 0;
void ck(bool b) {
  if (!b) {
    throw std::logic_error("case " + std::to_string(checks));
  }
  ++checks;
}
std::mt19937 rng(3216);
int rd(int n) { return rng() % n; }
void raster() {
  for (int it = 0; it < 1200; ++it) {
    int h = 1 + rd(6), w = 1 + rd(6);
    Matrix a(h, std::vector<int>(w));
    for (auto &row : a) {
      for (int &v : row) {
        v = rd(8);
      }
    }
    int K = rd(40) - 2, best = 0;
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        for (int z = 1; r + z <= h && c + z <= w; ++z) {
          int sum = 0;
          for (int i = r; i < r + z; ++i) {
            for (int j = c; j < c + z; ++j) {
              sum += a[i][j];
            }
          }
          if (sum <= K) {
            best = std::max(best, z);
          }
        }
      }
    }
    auto p = square_sum_budget_window(a, K);
    ck(best == p.size && bool(best) == bool(p.first));
    if (best) {
      auto [r, c] = *p.first;
      int sum = 0;
      for (int i = 0; i < best; ++i) {
        for (int j = 0; j < best; ++j) {
          sum += a[r + i][c + j];
        }
      }
      ck(sum <= K);
    }
    bool u = rd(2), l = rd(2);
    auto sorted = parallel_diagonal_ordering(a, l, u);
    auto slow = a;
    for (int t = 0; t < h * w; ++t) {
      for (int r = 1; r < h; ++r) {
        for (int c = 1; c < w; ++c) {
          auto &x = slow[r - 1][c - 1];
          auto &y = slow[r][c];
          if ((r >= c ? l : u) ? x < y : x > y) {
            std::swap(x, y);
          }
        }
      }
    }
    ck(slow == sorted);
    int threshold = rd(9);
    auto filtered = smooth_patch_average_filter(a, threshold);
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        int sum = 0, cnt = 0;
        for (int y = std::max(0, r - 2); y <= r && y + 2 < h; ++y) {
          for (int x = std::max(0, c - 2); x <= c && x + 2 < w; ++x) {
            int weight = 0;
            bool smooth = true;
            for (int u1 = 0; u1 < 9; ++u1) {
              weight += a[y + u1 / 3][x + u1 % 3];
              for (int v = 0; v < 9; ++v) {
                if (std::abs(u1 / 3 - v / 3) + std::abs(u1 % 3 - v % 3) == 1) {
                  smooth &=
                      std::abs(a[y + u1 / 3][x + u1 % 3] - a[y + v / 3][x + v % 3]) <= threshold;
                }
              }
            }
            if (smooth) {
              sum += weight / 9;
              ++cnt;
            }
          }
        }
        ck(filtered[r][c] == (cnt ? sum / cnt : a[r][c]));
      }
    }
    std::vector<std::vector<std::uint32_t>> v(h, std::vector<std::uint32_t>(w));
    for (auto &row : v) {
      for (auto &x : row) {
        x = rng();
      }
    }
    std::vector<std::uint32_t> values;
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        std::uint32_t x = 0;
        for (int y = 0; y <= r; ++y) {
          for (int z = 0; z <= c; ++z) {
            x ^= v[y][z];
          }
        }
        values.push_back(x);
      }
    }
    auto ranks = values;
    std::sort(ranks.begin(), ranks.end(), std::greater<>());
    int k = 1 + rd(h * w);
    auto out = anchored_xor_order_statistic(v, k);
    int id = std::find(values.begin(), values.end(), ranks[k - 1]) - values.begin();
    ck(out.first == ranks[k - 1] && out.second == Cell{id / w, id % w});
  }
}
void edits() {
  for (int it = 0; it < 2000; ++it) {
    int h = 1 + rd(6), w = 1 + rd(6);
    Matrix a(h, std::vector<int>(w));
    for (auto &row : a) {
      for (int &v : row) {
        v = rd(3);
      }
    }
    Cell s{rd(h), rd(w)};
    int color = rd(4);
    std::set<std::pair<int, int>> comp{{s.r, s.c}};
    for (int t = 0; t < h * w; ++t) {
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
          if (a[r][c] == a[s.r][s.c]) {
            for (int d = 0; d < 4; ++d) {
              if (comp.count({r + detail::dr[d], c + detail::dc[d]})) {
                comp.emplace(r, c);
              }
            }
          }
        }
      }
    }
    auto b = a;
    std::set<std::pair<int, int>> boundary;
    for (auto [r, c] : comp) {
      bool inside = true;
      for (int d = 0; d < 4; ++d) {
        inside &= bool(comp.count({r + detail::dr[d], c + detail::dc[d]}));
      }
      if (!inside) {
        b[r][c] = color;
        boundary.emplace(r, c);
      }
    }
    auto ans = component_boundary_recolor(a, s, color);
    std::set<std::pair<int, int>> got;
    for (auto p : ans.cells) {
      got.emplace(p.r, p.c);
    }
    ck(b == ans.colors && got == boundary && got.size() == ans.cells.size());
    Bits bits(h, std::string(w, '0'));
    for (auto &row : bits) {
      for (char &v : row) {
        v += rd(2);
      }
    }
    int best = 0;
    for (int m = 0; m < 1 << w; ++m) {
      int count = 0;
      for (auto &row : bits) {
        int ones = 0;
        for (int c = 0; c < w; ++c) {
          ones += (row[c] - '0') ^ (m >> c & 1);
        }
        count += (ones == 0 || ones == w);
      }
      best = std::max(best, count);
    }
    auto f = uniform_rows_after_column_flips(bits);
    ck(int(f.rows.size()) == best);
    std::vector<int> actual;
    for (int r = 0; r < h; ++r) {
      int equal = 0;
      for (int c = 0; c < w; ++c) {
        equal += bits[r][c] == f.flip[c];
      }
      if (equal == 0 || equal == w) {
        actual.push_back(r);
      }
    }
    ck(actual == f.rows);
  }
}
void small() {
  for (int it = 0; it < 600; ++it) {
    int h = 1 + rd(5), w = 1 + rd(4);
    Matrix a(h, std::vector<int>(w)), move(8, std::vector<int>(w));
    for (auto &row : a) {
      for (int &v : row) {
        v = rd(8);
      }
    }
    for (auto &row : move) {
      for (int &v : row) {
        v = rd(15);
      }
    }
    int lim = 1;
    for (int r = 0; r < h; ++r) {
      lim *= w;
    }
    int best = 10000;
    for (int code = 0; code < lim; ++code) {
      int x = code, score = 0, prev = -1;
      for (int r = 0; r < h; ++r) {
        int c = x % w;
        x /= w;
        score += a[r][c] + (r ? move[prev][c] : 0);
        prev = a[r][c];
      }
      best = std::min(best, score);
    }
    auto t = value_toll_falling_path(a, move);
    int score = 0;
    for (int r = 0; r < h; ++r) {
      int c = t->columns[r];
      score += a[r][c] + (r ? move[a[r - 1][t->columns[r - 1]]][c] : 0);
    }
    ck(t->cost == best && score == best);
  }
  for (int it = 0; it < 800; ++it) {
    int n = rd(9);
    std::vector<Cell> stone(n);
    for (auto &p : stone) {
      p = {rd(4), rd(4)};
    }
    std::vector<int> dp(1 << n, -1);
    dp[(1 << n) - 1] = 0;
    int best = 0;
    auto can = [&](int mask, int i) {
      for (int j = 0; j < n; ++j) {
        if (j != i && (mask >> j & 1) && (stone[i].r == stone[j].r || stone[i].c == stone[j].c)) {
          return true;
        }
      }
      return false;
    };
    for (int m = (1 << n) - 1; m >= 0; --m) {
      if (dp[m] >= 0) {
        best = std::max(best, dp[m]);
        for (int i = 0; i < n; ++i) {
          if ((m >> i & 1) && can(m, i)) {
            dp[m ^ (1 << i)] = dp[m] + 1;
          }
        }
      }
    }
    auto r = shared_line_stone_removal(stone);
    int mask = (1 << n) - 1;
    for (int i : r.erase) {
      ck((mask >> i & 1) && can(mask, i));
      mask ^= 1 << i;
    }
    int keep = 0;
    for (int j : r.keep) {
      keep |= 1 << j;
    }
    ck(int(r.erase.size()) == best && mask == keep);
  }
}
void packing() {
  for (unsigned m = 0; m < 1024; ++m) {
    std::vector<Cell> seats;
    for (int c = 0; c < 10; ++c) {
      if (m >> c & 1U) {
        seats.push_back({0, c});
      }
    }
    int best = 0, blocks[] = {1, 3, 5};
    for (int sub = 0; sub < 8; ++sub) {
      unsigned used = m;
      bool ok = true;
      for (int k = 0; k < 3; ++k) {
        if (sub >> k & 1) {
          for (int j = 0; j < 4; ++j) {
            unsigned flag = 1U << (blocks[k] + j);
            if (used & flag) {
              ok = false;
            }
            used |= flag;
          }
        }
      }
      if (ok) {
        best = std::max(best, std::popcount(unsigned(sub)));
      }
    }
    ck(aisle_family_seat_packing(1, seats) == best);
  }
  for (int it = 0; it < 300; ++it) {
    DynamicCornerSquareMultiset s;
    std::vector<Cell> all;
    for (int k = 0; k < 24; ++k) {
      Cell p{rd(6) - 2, rd(6) - 2};
      if (rd(4) == 0) {
        auto i = std::find(all.begin(), all.end(), p);
        ck(s.erase(p) == (i != all.end()));
        if (i != all.end()) {
          all.erase(i);
        }
      } else {
        s.add(p);
        all.push_back(p);
      }
      Cell q{rd(6) - 2, rd(6) - 2};
      int count = 0;
      for (auto a : all) {
        for (auto b : all) {
          for (auto c : all) {
            if (a.r != q.r || a.c == q.c || b.c != q.c || b.r == q.r ||
                std::abs(a.c - q.c) != std::abs(b.r - q.r)) {
              continue;
            }
            if (c.r == b.r && c.c == a.c) {
              ++count;
            }
          }
        }
      }
      ck(s.count(q) == count);
    }
  }
}
} // namespace
int main() {
  raster();
  edits();
  small();
  packing();
  std::cout << checks << " independent grid comparisons\n";
}
