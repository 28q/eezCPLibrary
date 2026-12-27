#include "../daily/algorithm/TimedIntersectionCorners.hpp"
#include "../daily/algorithm/RecedingCavePaddling.hpp"
#include "../daily/algorithm/TwoByTwoPatternTiling.hpp"
#include "../daily/algorithm/OneClickMineLayout.hpp"
#include "../daily/algorithm/IncreasingSpiralShortcuts.hpp"
#include "../daily/algorithm/RoundedDiskRasterGap.hpp"
#include "../daily/algorithm/ExactExitArrowDesign.hpp"
#include "../daily/algorithm/ShortestMazeLoot.hpp"
#include "../daily/algorithm/WeightedWordSubgridDensity.hpp"
#include "../daily/algorithm/StackedFilledTriangles.hpp"
#include <iostream>
#include <cmath>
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
std::mt19937 rng(30123);
int rd(int n) { return rng() % n; }
void timing() {
  for (int it = 0; it < 800; ++it) {
    int h = 1 + rd(3), w = 1 + rd(3), H = 2 * h, W = 2 * w;
    std::vector<std::vector<CornerSignal>> g(h, std::vector<CornerSignal>(w));
    for (auto &row : g) {
      for (auto &s : row) {
        s = {1 + rd(6), 1 + rd(6), rd(20) - 10};
      }
    }
    std::vector<std::vector<bool>> reach(150, std::vector<bool>(H * W));
    reach[0][(H - 1) * W] = true;
    int ans = -1;
    for (int t = 0; t < 147 && ans < 0; ++t) {
      if (reach[t][W - 1]) {
        ans = t;
        break;
      }
      for (int i = 0; i < H * W; ++i) {
        if (reach[t][i]) {
          reach[t + 1][i] = true;
          int r = i / W, c = i % W;
          for (int d = 0; d < 4; ++d) {
            int y = r + detail::dr[d], x = c + detail::dc[d];
            if (y < 0 || x < 0 || y >= H || x >= W) {
              continue;
            }
            int j = y * W + x;
            if (y / 2 != r / 2 || x / 2 != c / 2) {
              reach[t + 2][j] = true;
              continue;
            }
            auto z = g[r / 2][c / 2];
            int start = z.phase;
            while (start > t) {
              start -= z.north_south + z.east_west;
            }
            while (start + z.north_south + z.east_west <= t) {
              start += z.north_south + z.east_west;
            }
            bool ns = t < start + z.north_south;
            if (ns == (y != r)) {
              reach[t + 1][j] = true;
            }
          }
        }
      }
    }
    ck(ans == timed_intersection_corners(g));
  }
  for (int it = 0; it < 250; ++it) {
    int h = 1 + rd(3), w = 1 + rd(3), n = h * w, water = rd(91);
    Matrix f(h, std::vector<int>(w)), ceil = f;
    for (int i = 0; i < n; ++i) {
      f[i / w][i % w] = rd(81);
      ceil[i / w][i % w] = f[i / w][i % w] + 50 + rd(101);
    }
    ceil[0][0] = std::max(ceil[0][0], water + 50);
    std::vector<std::vector<bool>> reach(1100, std::vector<bool>(n));
    reach[0][0] = true;
    auto legal = [&](int i, int j, int level) {
      return ceil[i / w][i % w] - f[j / w][j % w] >= 50 &&
             ceil[j / w][j % w] - f[i / w][i % w] >= 50 &&
             ceil[j / w][j % w] - f[j / w][j % w] >= 50 && ceil[j / w][j % w] - level >= 50;
    };
    auto neighbors = [&](int i, auto fn) {
      for (int j = 0; j < n; ++j) {
        if (std::abs(i / w - j / w) + std::abs(i % w - j % w) == 1) {
          fn(j);
        }
      }
    };
    for (int step = 0; step < n; ++step) {
      for (int i = 0; i < n; ++i) {
        if (reach[0][i]) {
          neighbors(i, [&](int j) {
            if (legal(i, j, water)) {
              reach[0][j] = true;
            }
          });
        }
      }
    }
    int ans = -1;
    for (int t = 0; t < 990; ++t) {
      if (reach[t][n - 1]) {
        ans = t;
        break;
      }
      for (int i = 0; i < n; ++i) {
        if (reach[t][i]) {
          reach[t + 1][i] = true;
          neighbors(i, [&](int j) {
            int level = std::max(0, water - t);
            if (legal(i, j, level)) {
              reach[t + (level - f[i / w][i % w] >= 20 ? 10 : 100)][j] = true;
            }
          });
        }
      }
    }
    auto got = receding_cave_paddling(water, ceil, f);
    ck(got.value_or(-1) == ans);
  }
}
bool click_grid(const Bits &a, int i) {
  int h = a.size(), w = a[0].size(), n = h * w;
  unsigned long long seen = 0;
  std::vector<int> q{i};
  seen |= 1ULL << i;
  for (std::size_t t = 0; t < q.size(); ++t) {
    int x = q[t];
    std::vector<int> near;
    bool zero = true;
    for (int j = 0; j < n; ++j) {
      if (std::max(std::abs(j / w - x / w), std::abs(j % w - x % w)) <= 1) {
        near.push_back(j);
        if (a[j / w][j % w] == '*') {
          zero = false;
        }
      }
    }
    if (zero) {
      for (int j : near) {
        if (!(seen >> j & 1ULL)) {
          seen |= 1ULL << j;
          q.push_back(j);
        }
      }
    }
  }
  for (int j = 0; j < n; ++j) {
    if ((a[j / w][j % w] == '*') == bool(seen >> j & 1ULL)) {
      return false;
    }
  }
  return true;
}
void constructive() {
  for (int h = 1; h <= 4; ++h) {
    for (int w = 1; w <= 4; ++w) {
      int n = h * w;
      std::vector<bool> mine(n), tile(1U << n);
      tile[0] = true;
      for (int r = 0; r + 1 < h; ++r) {
        for (int c = 0; c + 1 < w; ++c) {
          int mask = (3 | (3 << w)) << (r * w + c);
          for (int u = (1 << n) - 1; u >= 0; --u) {
            if (tile[u] && !(u & mask)) {
              tile[u | mask] = true;
            }
          }
        }
      }
      for (int m = 0; m < (1 << n); ++m) {
        Bits b(h, std::string(w, '0')), mmap(h, std::string(w, '.'));
        for (int i = 0; i < n; ++i) {
          if ((m >> i) & 1) {
            b[i / w][i % w] = '1';
            mmap[i / w][i % w] = '*';
          }
        }
        auto t = two_by_two_pattern_tiling(b);
        ck(bool(t) == tile[m]);
        if (t) {
          int used = 0;
          for (auto [r, c] : *t) {
            int f = (3 | (3 << w)) << (r * w + c);
            ck(!(used & f));
            used |= f;
          }
          ck(used == m);
        }
        int num = std::popcount(unsigned(m));
        if (num < n && !mine[num]) {
          for (int i = 0; i < n; ++i) {
            if (!(m >> i & 1) && click_grid(mmap, i)) {
              mine[num] = true;
              break;
            }
          }
        }
      }
      for (int m = 0; m < n; ++m) {
        auto p = one_click_mine_layout(h, w, m);
        ck(bool(p) == mine[m]);
        if (p) {
          int cnt = 0;
          for (auto &r : *p) {
            cnt += std::count(r.begin(), r.end(), '*');
          }
          ck(cnt == m && click_grid(*p, 0));
        }
      }
    }
  }
  for (int h = 1; h <= 6; ++h) {
    for (int w = 1; w <= 7; ++w) {
      for (int k = 0; k <= h * w; ++k) {
        auto a = exact_exit_arrow_design(h, w, k);
        if (!a) {
          ck(h * w - k == 1);
          continue;
        }
        int escapes = 0;
        for (int i = 0; i < h * w; ++i) {
          int r = i / w, c = i % w;
          for (int j = 0; j <= h * w && r >= 0 && c >= 0 && r < h && c < w; ++j) {
            auto d = std::string("NESW").find((*a)[r][c]);
            ck(d < 4);
            r += detail::dr[d];
            c += detail::dc[d];
          }
          escapes += r < 0 || c < 0 || r >= h || c >= w;
        }
        ck(escapes == k);
      }
    }
  }
}
void spirals() {
  for (int n = 1; n <= 15; n += 2) {
    int N = n * n;
    Matrix a(n, std::vector<int>(n, -1));
    std::vector<Cell> coord(N + 1);
    int y = 0, x = 0, d = 1;
    for (int i = 1; i <= N; ++i) {
      coord[i] = {y, x};
      a[y][x] = i;
      int r = y + detail::dr[d], c = x + detail::dc[d];
      if (r < 0 || c < 0 || r >= n || c >= n || a[r][c] != -1) {
        d = (d + 1) % 4;
      }
      y += detail::dr[d];
      x += detail::dc[d];
    }
    std::vector<std::vector<bool>> dp(N + 1, std::vector<bool>(N + 1));
    dp[1][0] = true;
    for (int i = 1; i <= N; ++i) {
      for (int k = 0; k < N; ++k) {
        if (dp[i][k]) {
          for (int dir = 0; dir < 4; ++dir) {
            int r = coord[i].r + detail::dr[dir], c = coord[i].c + detail::dc[dir];
            if (r >= 0 && c >= 0 && r < n && c < n && a[r][c] > i) {
              dp[a[r][c]][k + 1] = true;
            }
          }
        }
      }
    }
    for (int k = 0; k <= N; ++k) {
      auto ans = increasing_spiral_shortcuts(n, k);
      ck(bool(ans) == dp[N][k]);
      if (ans) {
        int prev = 0, dist = N - 1;
        for (auto [u, v] : *ans) {
          ck(u >= prev && v > u &&
             std::abs(coord[u].r - coord[v].r) + std::abs(coord[u].c - coord[v].c) == 1);
          dist -= v - u - 1;
          prev = v;
        }
        ck(dist == k);
      }
    }
  }
  for (int R = 0; R <= 90; ++R) {
    std::set<std::pair<int, int>> wrong;
    for (int r = 0; r <= R; ++r) {
      for (int x = -r; x <= r; ++x) {
        int y = std::lround(std::sqrt(r * r - x * x));
        wrong.emplace(x, y);
        wrong.emplace(x, -y);
        wrong.emplace(y, x);
        wrong.emplace(-y, x);
      }
    }
    int diff = 0;
    for (int i = -R; i <= R; ++i) {
      for (int j = -R; j <= R; ++j) {
        diff += bool(wrong.count({i, j})) != (std::lround(std::hypot(i, j)) <= R);
      }
    }
    ck(rounded_disk_raster_gap(R) == diff);
  }
}
void loads() {
  for (int it = 0; it < 700; ++it) {
    int h = 1 + rd(3), w = 1 + rd(3), n = h * w, s = rd(n), g = rd(n);
    Matrix a(h, std::vector<int>(w));
    for (auto &r : a) {
      for (int &v : r) {
        v = rd(7) - 1;
      }
    }
    a[s / w][s % w] = rd(5);
    a[g / w][g % w] = rd(5);
    int mind = 100, best = -1;
    auto f = [&](auto &&self, int i, int used, int val, int d) -> void {
      if (i == g) {
        if (d < mind) {
          mind = d;
          best = val;
        } else if (d == mind) {
          best = std::max(best, val);
        }
        return;
      }
      if (d >= mind) {
        return;
      }
      for (int j = 0; j < n; ++j) {
        if (!(used >> j & 1) && a[j / w][j % w] >= 0 &&
            std::abs(j / w - i / w) + std::abs(j % w - i % w) == 1) {
          self(self, j, used | 1 << j, val + a[j / w][j % w], d + 1);
        }
      }
    };
    f(f, s, 1 << s, a[s / w][s % w], 0);
    auto v = shortest_maze_loot(a, {s / w, s % w}, {g / w, g % w});
    ck(bool(v) == (mind != 100));
    if (v) {
      std::int64_t sum = 0;
      for (auto p : v->path) {
        sum += a[p.r][p.c];
      }
      ck(v->steps == mind && v->reward == best && sum == best && int(v->path.size()) == mind + 1);
    }
  }
  for (int it = 0; it < 500; ++it) {
    int h = 1 + rd(4), w = 1 + rd(4);
    Bits a(h, std::string(w, 'A'));
    for (auto &r : a) {
      for (char &x : r) {
        x += rd(3);
      }
    }
    std::set<std::string> dict;
    for (int i = 0; i < 5; ++i) {
      std::string s(1 + rd(3), 'A');
      for (char &x : s) {
        x += rd(3);
      }
      if (rd(2)) {
        dict.insert(s);
      }
    }
    std::int64_t num = -1, den = 1, count = 0;
    for (int r = 0; r < h; ++r) {
      for (int y = r; y < h; ++y) {
        for (int c = 0; c < w; ++c) {
          for (int v = c; v < w; ++v) {
            int score = 0;
            for (auto &word : dict) {
              for (int yy = r; yy <= y; ++yy) {
                for (int xx = c; xx <= v; ++xx) {
                  for (int dir = 0; dir < 4; ++dir) {
                    bool ok = true;
                    for (int j = 0; j < int(word.size()); ++j) {
                      int i = yy + j * detail::dr[dir], k = xx + j * detail::dc[dir];
                      if (i < r || i > y || k < c || k > v || a[i][k] != word[j]) {
                        ok = false;
                        break;
                      }
                    }
                    if (ok) {
                      score += word.size();
                    }
                  }
                }
              }
            }
            int d = y - r + v - c + 2;
            if (score * den > num * d) {
              num = score;
              den = d;
              count = 1;
            } else if (score * den == num * d) {
              ++count;
            }
          }
        }
      }
    }
    auto p = weighted_word_subgrid_density(a, {dict.begin(), dict.end()});
    ck(p.count == count && p.numerator * den == p.denominator * num &&
       std::gcd(p.numerator, p.denominator) == 1);
  }
  for (int it = 0; it < 1000; ++it) {
    int h = 1 + rd(7), w = 1 + rd(6);
    Bits a(h, std::string(w, '0'));
    for (auto &r : a) {
      for (char &x : r) {
        x += rd(3) != 0;
      }
    }
    int k = 1 + rd(h), best = 0;
    auto f = [&](auto &&self, int r, int c, int left, int score) -> void {
      for (int d = 1; r + d <= h && c - d + 1 >= 0 && c + d <= w; ++d) {
        bool ok = true;
        for (int x = c - d + 1; x < c + d; ++x) {
          ok &= a[r + d - 1][x] == '1';
        }
        if (!ok) {
          break;
        }
        if (left == 1) {
          best = std::max(best, score + d * d);
        } else {
          for (int x = c - d + 1; x < c + d; ++x) {
            self(self, r + d, x, left - 1, score + d * d);
          }
        }
      }
    };
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        f(f, r, c, k, 0);
      }
    }
    ck(stacked_filled_triangles(a, k) == best);
  }
}
} // namespace
int main() {
  timing();
  constructive();
  spirals();
  loads();
  std::cout << checks << " independent grid comparisons\n";
}
