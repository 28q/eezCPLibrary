#include "../daily/algorithm/SplitterMirrorIllumination.hpp"
#include "../daily/algorithm/RunBoundedHeatRoute.hpp"
#include "../daily/algorithm/StackedBrickSupports.hpp"
#include "../daily/algorithm/ArrowSlopeHikingTrail.hpp"
#include "../daily/algorithm/CollinearResonanceMarks.hpp"
#include "../daily/algorithm/WarehouseBoxChainReplay.hpp"
#include "../daily/algorithm/TurningCostMazeCorridor.hpp"
#include "../daily/algorithm/OneTunnelSavingHistogram.hpp"
#include "../daily/algorithm/NestedDirectionKeypadCosts.hpp"
#include "../daily/algorithm/ComplementaryPinProfiles.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::board;
using P = std::pair<int, int>;
int checks;
void test(bool v) {
  assert(v);
  ++checks;
}
int main() {
  std::mt19937 gen(370027);
  for (int q = 0; q < 450; ++q) {
    int h = 1 + gen() % 4, w = 1 + gen() % 4, n = h * w;
    std::vector<std::string> a(h, std::string(w, '.'));
    for (auto &s : a) {
      for (auto &c : s) {
        c = "./\\|-"[gen() % 5];
      }
    }
    int src = gen() % n, dir = gen() % 4;
    auto z = splitter_mirror_illumination(a, {src / w, src % w}, dir);
    Matrix b(h, std::vector<int>(w));
    b[src / w][src % w] = 1 << dir;
    for (;;) {
      auto prev = b;
      for (int i = 0; i < n; ++i) {
        for (int d = 0; d < 4; ++d) {
          if ((prev[i / w][i % w] >> d) & 1) {
            std::array<std::array<int, 4>, 5> masks{
                {{{1, 2, 4, 8}}, {{2, 1, 8, 4}}, {{8, 4, 2, 1}}, {{1, 5, 4, 5}}, {{10, 2, 10, 8}}}};
            int k = std::string("./\\|-").find(a[i / w][i % w]);
            for (int j = 0; j < 4; ++j) {
              if (masks[k][d] >> j & 1) {
                int r = i / w + detail::dr[j], c = i % w + detail::dc[j];
                if (r >= 0 && r < h && c >= 0 && c < w) {
                  b[r][c] |= 1 << j;
                }
              }
            }
          }
        }
      }
      if (b == prev) {
        break;
      }
    }
    int hit = 0;
    for (auto &r : b) {
      for (auto v : r) {
        hit += v > 0;
      }
    }
    test(z.directions == b && z.count == hit);
  }
  for (int q = 0; q < 360; ++q) {
    int h = 1 + gen() % 4, w = 1 + gen() % 4, n = h * w, S = gen() % n, T = gen() % n,
        hi = 1 + gen() % 4, lo = 1 + gen() % hi;
    Matrix a(h, std::vector<int>(w));
    for (auto &r : a) {
      for (auto &v : r) {
        v = gen() % 8;
      }
    }
    constexpr int inf = 1000000;
    std::vector<int> d(n * 4 * (hi + 1), inf);
    auto ix = [&](int v, int k, int l) { return (v * 4 + k) * (hi + 1) + l; };
    for (int k = 0; k < 4; ++k) {
      int r = S / w + detail::dr[k], c = S % w + detail::dc[k];
      if (r >= 0 && r < h && c >= 0 && c < w) {
        d[ix(r * w + c, k, 1)] = a[r][c];
      }
    }
    for (;;) {
      bool ch = false;
      for (int v = 0; v < n; ++v) {
        for (int k = 0; k < 4; ++k) {
          for (int l = 1; l <= hi; ++l) {
            int cost = d[ix(v, k, l)];
            if (cost == inf) {
              continue;
            }
            for (int j = 0; j < 4; ++j) {
              if ((j + 2) % 4 == k || (k != j && l < lo) || (k == j && l == hi)) {
                continue;
              }
              int r = v / w + detail::dr[j], c = v % w + detail::dc[j];
              if (r < 0 || r >= h || c < 0 || c >= w) {
                continue;
              }
              auto &x = d[ix(r * w + c, j, k == j ? l + 1 : 1)];
              if (cost + a[r][c] < x) {
                x = cost + a[r][c];
                ch = true;
              }
            }
          }
        }
      }
      if (!ch) {
        break;
      }
    }
    int best = S == T ? 0 : inf;
    for (int k = 0; k < 4; ++k) {
      for (int l = lo; l <= hi; ++l) {
        best = std::min(best, d[ix(T, k, l)]);
      }
    }
    auto z = run_bounded_heat_route(a, {S / w, S % w}, {T / w, T % w}, lo, hi);
    test(best == inf ? !z : z == best);
  }
  for (int it = 0; it < 460; ++it) {
    using B = std::array<int, 6>;
    int n = 1 + gen() % 8;
    std::vector<B> b;
    for (int i = 0; i < n; ++i) {
      int x = gen() % 4, y = gen() % 4, axis = gen() % 3, len = gen() % 3;
      B v{x, y, 1 + 4 * i, x, y, 1 + 4 * i};
      v[axis + 3] += len;
      b.push_back(v);
    }
    std::shuffle(b.begin(), b.end(), gen);
    auto settle = [&](std::vector<B> v, int missing) {
      std::map<std::array<int, 3>, int> occ;
      auto fill = [&](int i, bool plus) {
        auto a = v[i];
        for (int x = a[0]; x <= a[3]; ++x) {
          for (int y = a[1]; y <= a[4]; ++y) {
            for (int z = a[2]; z <= a[5]; ++z) {
              std::array<int, 3> p{x, y, z};
              if (plus) {
                occ[p] = i;
              } else {
                occ.erase(p);
              }
            }
          }
        }
      };
      for (int i = 0; i < n; ++i) {
        if (i != missing) {
          fill(i, true);
        }
      }
      for (;;) {
        bool changed = false;
        for (int i = 0; i < n; ++i) {
          if (i != missing) {
            auto a = v[i];
            if (a[2] == 1) {
              continue;
            }
            bool free = true;
            for (int x = a[0]; x <= a[3]; ++x) {
              for (int y = a[1]; y <= a[4]; ++y) {
                if (occ.count({x, y, a[2] - 1})) {
                  free = false;
                }
              }
            }
            if (free) {
              fill(i, false);
              --v[i][2];
              --v[i][5];
              fill(i, true);
              changed = true;
            }
          }
        }
        if (!changed) {
          break;
        }
      }
      return v;
    };
    auto final = settle(b, -1);
    auto z = stacked_brick_supports(b);
    std::vector<int> safe;
    for (int i = 0; i < n; ++i) {
      test(z.bottom[i] == final[i][2] && z.top[i] == final[i][5]);
      if (settle(final, i) == final) {
        safe.push_back(i);
      }
    }
    test(safe == z.safe);
  }
  for (int q = 0; q < 600; ++q) {
    int h = 1 + gen() % 3, w = 1 + gen() % 4, n = h * w;
    std::vector<std::string> a(h, std::string(w, '.'));
    for (auto &r : a) {
      for (auto &v : r) {
        v = "...#^>v<"[gen() % 8];
      }
    }
    int s = gen() % n, t = gen() % n;
    a[s / w][s % w] = a[t / w][t % w] = '.';
    auto dfs = [&](auto &&self, int v, unsigned mask) -> int {
      if (v == t) {
        return 0;
      }
      int best = -1;
      for (int d = 0; d < 4; ++d) {
        char ch = a[v / w][v % w];
        if (ch != '.' && ch != "^>v<"[d]) {
          continue;
        }
        int r = v / w + detail::dr[d], c = v % w + detail::dc[d];
        if (r < 0 || c < 0 || r >= h || c >= w || a[r][c] == '#') {
          continue;
        }
        int u = r * w + c;
        if (mask >> u & 1) {
          continue;
        }
        int rest = self(self, u, mask | 1U << u);
        if (rest >= 0) {
          best = std::max(best, rest + 1);
        }
      }
      return best;
    };
    int best = dfs(dfs, s, 1U << s);
    auto z = arrow_slope_hiking_trail(a, {s / w, s % w}, {t / w, t % w});
    test(best < 0 ? !z : z == best);
    for (auto &r : a) {
      for (auto &v : r) {
        v = ".AAB012"[gen() % 7];
      }
    }
    auto m = collinear_resonance_marks(a);
    int count = 0;
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        bool expect = false;
        for (int i = 0; i < n; ++i) {
          for (int j = 0; j < n; ++j) {
            if (i != j && a[i / w][i % w] != '.' && a[i / w][i % w] == a[j / w][j % w]) {
              int y = r - i / w, x = c - i % w, Y = i / w - j / w, X = i % w - j % w;
              if (x * Y == y * X && x * x + y * y == X * X + Y * Y && x * X + y * Y > 0) {
                expect = true;
              }
            }
          }
        }
        test((m.cells[r][c] == '1') == expect);
        count += expect;
      }
    }
    test(m.count == count);
  }
  for (int q = 0; q < 450; ++q) {
    int h = 2 + gen() % 4, w = 2 + gen() % 4;
    std::vector<std::string> a(h, std::string(w, '.'));
    for (auto &r : a) {
      for (auto &v : r) {
        v = "..#OO"[gen() % 5];
      }
    }
    int i = gen() % (h * w);
    Cell p{i / w, i % w};
    a[p.r][p.c] = '@';
    auto b = a;
    std::string cmd;
    std::size_t cnt = 0;
    for (int t = 0; t < 35; ++t) {
      int d = gen() % 4;
      cmd += "^>v<"[d];
      int r = p.r, c = p.c;
      std::vector<Cell> to;
      for (;;) {
        r += detail::dr[d];
        c += detail::dc[d];
        if (r < 0 || r >= h || c < 0 || c >= w || b[r][c] == '#') {
          to.clear();
          break;
        }
        to.push_back({r, c});
        if (b[r][c] == '.') {
          break;
        }
      }
      if (!to.empty()) {
        cnt += to.size() > 1;
        b[p.r][p.c] = '.';
        p = to.front();
        b[p.r][p.c] = '@';
        for (std::size_t j = 1; j < to.size(); ++j) {
          b[to[j].r][to[j].c] = 'O';
        }
      }
    }
    auto z = warehouse_box_chain_replay(a, cmd);
    test(z.board == b && z.actor == p && z.pushes == cnt);
  }
  for (int q = 0; q < 230; ++q) {
    int h = 1 + gen() % 3, w = 1 + gen() % 3, n = h * w, S = gen() % n, T = gen() % n,
        hd = gen() % 4, turn = 1 + gen() % 7, step = 1 + gen() % 4;
    std::vector<std::string> a(h, std::string(w, '.'));
    for (auto &r : a) {
      for (char &v : r) {
        if (gen() % 4 == 0) {
          v = '#';
        }
      }
    }
    a[S / w][S % w] = a[T / w][T % w] = '.';
    constexpr int inf = 100000;
    std::vector<std::vector<int>> d(4 * n, std::vector<int>(4 * n, inf)),
        g(n, std::vector<int>(n, inf));
    for (int i = 0; i < n; ++i) {
      if (a[i / w][i % w] == '.') {
        g[i][i] = 0;
        for (int k = 0; k < 4; ++k) {
          int s = 4 * i + k;
          d[s][s] = 0;
          d[s][4 * i + (k + 1) % 4] = d[s][4 * i + (k + 3) % 4] = turn;
          int r = i / w + detail::dr[k], c = i % w + detail::dc[k];
          if (r >= 0 && r < h && c >= 0 && c < w && a[r][c] == '.') {
            d[s][4 * (r * w + c) + k] = step;
            g[i][r * w + c] = 1;
          }
        }
      }
    }
    auto fw = [](auto &g) {
      int m = g.size();
      for (int k = 0; k < m; ++k) {
        for (int i = 0; i < m; ++i) {
          for (int j = 0; j < m; ++j) {
            g[i][j] = std::min(g[i][j], g[i][k] + g[k][j]);
          }
        }
      }
    };
    fw(g);
    fw(d);
    int best = *std::min_element(d[4 * S + hd].begin() + 4 * T, d[4 * S + hd].begin() + 4 * T + 4);
    auto z = turning_cost_maze_corridor(a, {S / w, S % w}, {T / w, T % w}, hd, turn, step);
    test(best == inf ? !z : z && z->cost == best);
    if (z) {
      for (int i = 0; i < n; ++i) {
        bool used = false;
        for (int j = 0; j < 4; ++j) {
          for (int k = 0; k < 4; ++k) {
            used |= d[4 * S + hd][4 * i + j] + d[4 * i + j][4 * T + k] == best;
          }
        }
        test((z->cells[i / w][i % w] == '1') == used);
      }
    }
    int K = gen() % 6;
    auto u = one_tunnel_saving_histogram(a, {S / w, S % w}, {T / w, T % w}, K);
    test(bool(u) == (g[S][T] < inf));
    if (u) {
      std::map<int, std::uint64_t> hist;
      for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
          int length = std::abs(i / w - j / w) + std::abs(i % w - j % w);
          int save = g[S][T] - (g[S][i] + length + g[j][T]);
          if (length <= K && save > 0) {
            ++hist[save];
          }
        }
      }
      test(u->counts == hist && u->ordinary == g[S][T]);
    }
  }
  auto manual = [](int layers, const std::string &code) {
    std::array<std::array<char, 12>, 2> boards{
        {{{'7', '8', '9', '4', '5', '6', '1', '2', '3', ' ', '0', 'A'}},
         {{' ', '^', 'A', '<', 'v', '>', ' ', ' ', ' ', ' ', ' ', ' '}}}};
    std::vector<int> start(layers, 2);
    start.push_back(11);
    start.push_back(0);
    std::queue<std::pair<std::vector<int>, int>> q;
    q.emplace(start, 0);
    std::set<std::vector<int>> seen{start};
    while (!q.empty()) {
      auto [s, cost] = q.front();
      q.pop();
      if (s.back() == int(code.size())) {
        return cost;
      }
      for (char input : std::string("^>v<A")) {
        auto next = s;
        char glyph = input;
        bool valid = true;
        for (int i = 0; i <= layers; ++i) {
          auto &b = boards[i != layers];
          if (glyph == 'A') {
            glyph = b[next[i]];
            if (i == layers) {
              if (glyph == code[s.back()]) {
                ++next.back();
              } else {
                valid = false;
              }
            }
          } else {
            int d = std::string("^>v<").find(glyph), r = next[i] / 3 + detail::dr[d],
                c = next[i] % 3 + detail::dc[d];
            if (r < 0 || c < 0 || r >= 4 || c >= 3 || b[3 * r + c] == ' ') {
              valid = false;
            } else {
              next[i] = 3 * r + c;
            }
            break;
          }
        }
        if (valid && seen.insert(next).second) {
          q.emplace(next, cost + 1);
        }
      }
    }
    return -1;
  };
  for (int L = 0; L <= 3; ++L) {
    NestedDirectionKeypadCosts p(L);
    for (int j = 0; j < (L == 3 ? 4 : 25); ++j) {
      std::string known;
      for (int i = 0; i < j % 4; ++i) {
        known += std::string("0123456789A")[gen() % 11];
      }
      test(p.presses(known) == unsigned(manual(L, known)));
    }
  }
  for (int q = 0; q < 390; ++q) {
    int h = 2 + gen() % 6, w = 1 + gen() % 5, n = gen() % 12;
    std::vector<Bits> v;
    std::vector<bool> type;
    for (int i = 0; i < n; ++i) {
      Bits b(h, std::string(w, '0'));
      bool top = gen() % 2;
      type.push_back(top);
      for (int c = 0; c < w; ++c) {
        int height = gen() % (h - 1);
        for (int j = 0; j <= height; ++j) {
          b[top ? j : h - 1 - j][c] = '1';
        }
      }
      v.push_back(b);
    }
    auto z = complementary_pin_profiles(v);
    std::uint64_t total = 0;
    std::vector<std::size_t> degree(n);
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < i; ++j) {
        if (type[i] != type[j]) {
          bool fit = true;
          for (int r = 0; r < h; ++r) {
            for (int c = 0; c < w; ++c) {
              fit &= v[i][r][c] != '1' || v[j][r][c] != '1';
            }
          }
          if (fit) {
            ++total;
            ++degree[i];
            ++degree[j];
          }
        }
      }
    }
    test(z.total == total && z.degree == degree);
  }
  std::cout << checks << " independent grid comparisons\n";
}
