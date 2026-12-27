#include "../daily/algorithm/LatticeCentroidTriples.hpp"
#include "../daily/algorithm/TrapPotionExitEnergy.hpp"
#include "../daily/algorithm/MutableLandComponentCounts.hpp"
#include "../daily/algorithm/DiamondSymmetryPadding.hpp"
#include "../daily/algorithm/WindowMaximumRaster.hpp"
#include "../daily/algorithm/BijectiveTorusBelts.hpp"
#include "../daily/algorithm/RevisitCaptureExpectation.hpp"
#include "../daily/algorithm/NonqueenHamiltonJumps.hpp"
#include "../daily/algorithm/ChessCapturePairs.hpp"
#include "../daily/algorithm/NoCrowdedTriplesSeating.hpp"
#include <cmath>
#include <tuple>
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
std::mt19937 rng(31123);
int rd(int n) { return rng() % n; }
void sums() {
  for (int it = 0; it < 2000; ++it) {
    int n = rd(16);
    std::vector<Cell> p(n);
    for (auto &q : p) {
      q = {rd(19) - 9, rd(19) - 9};
    }
    int count = 0;
    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j < n; ++j) {
        for (int k = j + 1; k < n; ++k) {
          count += ((p[i].r + p[j].r + p[k].r) % 3 == 0 && (p[i].c + p[j].c + p[k].c) % 3 == 0);
        }
      }
    }
    ck(lattice_centroid_triples(p) == count);
  }
  for (int it = 0; it < 700; ++it) {
    int h = 1 + rd(8), w = 1 + rd(8), H = 1 + rd(h), W = 1 + rd(w);
    Matrix a(h, std::vector<int>(w));
    for (auto &r : a) {
      for (int &v : r) {
        v = rd(100) - 50;
      }
    }
    auto z = window_maximum_raster(a, H, W);
    std::int64_t sum = 0;
    for (int r = 0; r + H <= h; ++r) {
      for (int c = 0; c + W <= w; ++c) {
        int top = INT32_MIN;
        for (int y = r; y < r + H; ++y) {
          for (int x = c; x < c + W; ++x) {
            top = std::max(top, a[y][x]);
          }
        }
        sum += top;
        ck(z.values[r][c] == top);
      }
    }
    ck(z.sum == sum);
  }
}
void reach() {
  for (int it = 0; it < 2000; ++it) {
    int h = 2 + rd(2), w = 2, n = h * w;
    Matrix a(h, std::vector<int>(w));
    for (int i = 1; i < n - 1; ++i) {
      int z = rd(5);
      a[i / w][i % w] = z == 0 ? -100000 : z == 1 ? -1 - rd(5) : rd(5);
    }
    int E = rd(9);
    std::queue<std::pair<int, unsigned>> q;
    q.emplace(0, 1);
    std::set<std::pair<int, unsigned>> vis{{0, 1}};
    std::int64_t best = -1;
    while (!q.empty()) {
      auto [i, seen] = q.front();
      q.pop();
      int e = E;
      for (int j = 0; j < n; ++j) {
        if (seen >> j & 1U) {
          e += a[j / w][j % w];
        }
      }
      if (i == n - 1) {
        best = std::max<std::int64_t>(best, e);
      }
      for (int j = 0; j < n; ++j) {
        if (std::abs(i / w - j / w) + std::abs(i % w - j % w) == 1 && a[j / w][j % w] != -100000 &&
            ((seen >> j & 1U) || e + a[j / w][j % w] >= 0)) {
          unsigned mask = seen | (1U << j);
          if (vis.emplace(j, mask).second) {
            q.emplace(j, mask);
          }
        }
      }
    }
    ck(trap_potion_exit_energy(a, E, {0, 0}, {h - 1, w - 1}).value_or(-1) == best);
  }
  for (int it = 0; it < 600; ++it) {
    int h = 1 + rd(7), w = 1 + rd(7), Q = rd(35);
    Bits a(h, std::string(w, '0'));
    for (auto &r : a) {
      for (char &x : r) {
        x += rd(2);
      }
    }
    auto b = a;
    std::vector<LandWrite> updates;
    std::vector<int> manual;
    for (int t = 0; t <= Q; ++t) {
      if (t) {
        Cell p{rd(h), rd(w)};
        bool set = rd(2);
        updates.push_back({p, set});
        b[p.r][p.c] = set ? '1' : '0';
      }
      auto c = b;
      int count = 0;
      for (int i = 0; i < h * w; ++i) {
        if (c[i / w][i % w] == '1') {
          ++count;
          std::vector<int> stack{i};
          c[i / w][i % w] = '0';
          while (!stack.empty()) {
            auto j = stack.back();
            stack.pop_back();
            for (int d = 0; d < 4; ++d) {
              int r = j / w + detail::dr[d], x = j % w + detail::dc[d];
              if (r >= 0 && x >= 0 && r < h && x < w && c[r][x] == '1') {
                c[r][x] = '0';
                stack.push_back(r * w + x);
              }
            }
          }
        }
      }
      manual.push_back(count);
    }
    ck(mutable_land_component_counts(a, updates) == manual);
  }
}
void orientation() {
  for (int it = 0; it < 1200; ++it) {
    int h = 1 + rd(3), w = 1 + rd(3), n = h * w;
    Bits a(h, std::string(w, ' '));
    std::vector<std::array<int, 2>> land(n);
    for (int i = 0; i < n; ++i) {
      int dir = rd(4);
      a[i / w][i % w] = "-|/\\"[dir];
      int y[] = {0, 1, -1, 1}, x[] = {1, 0, 1, 1};
      for (int k = 0; k < 2; ++k) {
        int sign = k ? 1 : -1;
        land[i][k] = ((i / w + sign * y[dir] + h) % h) * w + (i % w + sign * x[dir] + w) % w;
      }
    }
    unsigned count = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
      int seen = 0;
      for (int i = 0; i < n; ++i) {
        seen |= 1 << land[i][mask >> i & 1];
      }
      count += seen == (1 << n) - 1;
    }
    unsigned mod = 1 + rd(1000);
    ck(bijective_torus_belts(a, mod) == count % mod);
  }
  for (int it = 0; it < 400; ++it) {
    int k = 1 + rd(5), n = 2 * k - 1, m = k - 1;
    Matrix rows(n);
    std::vector<std::tuple<int, int, int>> p;
    for (int r = 0; r < n; ++r) {
      for (int j = 0; j < k - std::abs(r - m); ++j) {
        rows[r].push_back(rd(5));
        p.emplace_back(r, std::abs(r - m) + 2 * j, rows[r].back());
      }
    }
    int best = 100;
    for (int y = -1; y <= n; ++y) {
      for (int x = -1; x <= n; ++x) {
        std::map<std::pair<int, int>, int> orb;
        bool good = true;
        int size = 1;
        for (auto [r, c, z] : p) {
          size = std::max(size, std::abs(r - y) + std::abs(c - x) + 1);
          auto [i, new_] = orb.emplace(std::pair{std::abs(r - y), std::abs(c - x)}, z);
          if (!new_ && i->second != z) {
            good = false;
          }
        }
        if (good) {
          best = std::min(best, size);
        }
      }
    }
    auto ans = diamond_symmetry_padding(rows);
    ck(ans.added == best * best - k * k);
  }
}
void games() {
  for (int it = 0; it < 400; ++it) {
    int h = 2 + rd(2), w = 2 + rd(2), n = h * w, S = rd(7);
    Cell s{rd(h), rd(w)};
    std::vector<std::vector<long double>> p(h, std::vector<long double>(w));
    for (auto &r : p) {
      for (auto &v : r) {
        v = rd(6) / 5.L;
      }
    }
    std::vector<int> freq(n);
    long double best = -1;
    auto f = [&](auto &&self, int i, int t) -> void {
      if (t == S) {
        long double e = 0;
        for (int j = 0; j < n; ++j) {
          e += 1 - std::pow(1 - p[j / w][j % w], freq[j]);
        }
        best = std::max(best, e);
        return;
      }
      for (int j = 0; j < n; ++j) {
        if (std::abs(j / w - i / w) + std::abs(j % w - i % w) == 1) {
          ++freq[j];
          self(self, j, t + 1);
          --freq[j];
        }
      }
    };
    f(f, s.r * w + s.c, 0);
    auto a = revisit_capture_expectation(p, s, S);
    ck(a && std::abs(a->expected - best) < 1e-12L && int(a->path.size()) == S);
    for (char c : a->path) {
      int d = std::string("NESW").find(c);
      s.r += detail::dr[d];
      s.c += detail::dc[d];
      ck(s.r >= 0 && s.c >= 0 && s.r < h && s.c < w);
      ++freq[s.r * w + s.c];
    }
    long double v = 0;
    for (int j = 0; j < n; ++j) {
      v += 1 - std::pow(1 - p[j / w][j % w], freq[j]);
    }
    ck(std::abs(v - best) < 1e-12L);
  }
  for (int h = 1; h <= 20; ++h) {
    for (int w = 1; w <= 20; ++w) {
      int lo = std::min(h, w), hi = std::max(h, w);
      auto p = nonqueen_hamilton_jumps(h, w);
      bool possible = hi == 1 || !(lo == 1 || (lo == 2 && hi <= 4) || (lo == 3 && hi == 3));
      ck(bool(p) == possible);
      if (!p) {
        continue;
      }
      std::set<std::pair<int, int>> seen;
      for (std::size_t j = 0; j < p->size(); ++j) {
        auto q = (*p)[j];
        ck(q.r >= 0 && q.c >= 0 && q.r < h && q.c < w && seen.emplace(q.r, q.c).second);
        if (j) {
          int dy = q.r - (*p)[j - 1].r, dx = q.c - (*p)[j - 1].c;
          ck(dy && dx && std::abs(dx) != std::abs(dy));
        }
      }
      ck(int(p->size()) == h * w);
    }
  }
  for (int it = 0; it < 600; ++it) {
    Bits a(8, std::string(8, '.'));
    for (auto &r : a) {
      for (char &x : r) {
        if (rd(4) == 0) {
          x = std::string("KQRBNP")[rd(6)];
        }
      }
    }
    std::set<std::pair<int, int>> exp;
    for (int i = 0; i < 64; ++i) {
      char u = a[i / 8][i % 8];
      for (int y = -2; y <= 2; ++y) {
        for (int x = -2; x <= 2; ++x) {
          if (!y && !x) {
            continue;
          }
          bool long_ = (u == 'Q' || u == 'B' || u == 'R'),
               unit = std::max(std::abs(y), std::abs(x)) == 1;
          bool ok = (u == 'N' && std::abs(y * x) == 2) ||
                    (u == 'P' && y == 1 && std::abs(x) == 1) || (u == 'K' && unit) ||
                    (long_ && unit && (u == 'Q' || (u == 'B' ? (x && y) : (!x || !y))));
          if (!ok) {
            continue;
          }
          for (int r = i / 8 + y, c = i % 8 + x; r >= 0 && r < 8 && c >= 0 && c < 8;
               r += y, c += x) {
            if (a[r][c] != '.') {
              exp.emplace(i, r * 8 + c);
              break;
            }
            if (!long_) {
              break;
            }
          }
        }
      }
    }
    auto v = chess_capture_pairs(a);
    std::set<std::pair<int, int>> got;
    for (auto [p, q] : v) {
      got.emplace(p.r * 8 + p.c, q.r * 8 + q.c);
    }
    ck(exp == got && got.size() == v.size());
  }
}
void seating() {
  for (int h = 1; h <= 5; ++h) {
    for (int w = 1; w <= 12; ++w) {
      int M = 1 << h, neg = -999;
      std::vector<int> dp(M * M, neg);
      dp[0] = 0;
      for (int c = 0; c < w; ++c) {
        auto next = std::vector<int>(M * M, neg);
        for (int a = 0; a < M; ++a) {
          for (int b = 0; b < M; ++b) {
            if (dp[a * M + b] >= 0) {
              for (int x = 0; x < M; ++x) {
                if (!(a & b & x) && !(x & (x << 1) & (x << 2))) {
                  next[b * M + x] =
                      std::max(next[b * M + x], dp[a * M + b] + std::popcount(unsigned(x)));
                }
              }
            }
          }
        }
        dp = std::move(next);
      }
      auto p = no_crowded_seating_layout(h, w);
      int count = 0;
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
          if (p[r][c] == '1') {
            ++count;
            ck(!(r >= 2 && p[r - 1][c] == '1' && p[r - 2][c] == '1') &&
               !(c >= 2 && p[r][c - 1] == '1' && p[r][c - 2] == '1'));
          }
        }
      }
      ck(count == *std::max_element(dp.begin(), dp.end()) &&
         count == no_crowded_seating_capacity(h, w));
    }
  }
}
} // namespace
int main() {
  sums();
  reach();
  orientation();
  games();
  seating();
  std::cout << checks << " independent grid comparisons\n";
}
