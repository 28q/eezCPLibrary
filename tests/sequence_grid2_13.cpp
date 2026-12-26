#include "../daily/algorithm/PeriodicInkRectangle.hpp"
#include "../daily/algorithm/CandyCrossTotals.hpp"
#include "../daily/algorithm/SparseThreeWindowHistogram.hpp"
#include "../daily/algorithm/MainStreetGridFare.hpp"
#include "../daily/algorithm/MitmGridXorPaths.hpp"
#include "../daily/algorithm/SmallTatamiCount.hpp"
#include "../daily/algorithm/ClearDiamondCenters.hpp"
#include "../daily/algorithm/AllIncreasingGridWalks.hpp"
#include "../daily/algorithm/LadderRowConfigurations.hpp"
#include "../daily/algorithm/RookStoneCut.hpp"
#include <array>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int checks = 0;
void ck(bool b) {
  ++checks;
  if (!b) {
    throw std::runtime_error("check " + std::to_string(checks));
  }
}
std::mt19937 gen(1527349);
int rnd(int m) { return gen() % m; }
constexpr int dy[] = {-1, 0, 1, 0}, dx[] = {0, 1, 0, -1};
int fare(int period, int fee, int x, int y, int tx, int ty) {
  constexpr int len = 21;
  int n = len * len;
  std::vector<int> dist(n, 999999);
  using E = std::pair<int, int>;
  std::priority_queue<E, std::vector<E>, std::greater<E>> pq;
  dist[y * len + x] = 0;
  pq.emplace(0, y * len + x);
  while (!pq.empty()) {
    auto [d, v] = pq.top();
    pq.pop();
    if (d != dist[v]) {
      continue;
    }
    if (v == ty * len + tx) {
      return d;
    }
    for (int k = 0; k < 4; ++k) {
      int r = v / len + dy[k], c = v % len + dx[k];
      if (r < 0 || r >= len || c < 0 || c >= len) {
        continue;
      }
      int cost = (dy[k] ? c % period : r % period) ? fee : 1, u = r * len + c;
      if (dist[u] > d + cost) {
        dist[u] = d + cost;
        pq.emplace(d + cost, u);
      }
    }
  }
  throw std::logic_error("grid disconnected");
}
std::uint64_t tatami(int h, int w, int cnt) {
  std::vector<unsigned> e;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      int i = r * w + c;
      if (c + 1 < w) {
        e.push_back(3u << i);
      }
      if (r + 1 < h) {
        e.push_back((1u << i) | (1u << (i + w)));
      }
    }
  }
  auto f = [&](auto &&self, int at, unsigned used, int left) -> std::uint64_t {
    if (!left) {
      return 1;
    }
    if ((int)e.size() - at < left) {
      return 0;
    }
    std::uint64_t v = 0;
    for (int j = at; j < (int)e.size(); ++j) {
      if (!(used & e[j])) {
        v += self(self, j + 1, used | e[j], left - 1);
      }
    }
    return v;
  };
  return f(f, 0, 0, cnt);
}
bool reachable(const Bits &g) {
  int h = g.size(), w = g[0].size();
  std::vector<int> q;
  std::set<int> vis;
  for (int i = 0; i < h * w; ++i) {
    if (g[i / w][i % w] == 'S') {
      q.push_back(i);
      vis.insert(i);
    }
  }
  for (std::size_t t = 0; t < q.size(); ++t) {
    int p = q[t];
    if (g[p / w][p % w] == 'T') {
      return true;
    }
    for (int i = 0; i < h * w; ++i) {
      if ((p / w == i / w || p % w == i % w) && g[i / w][i % w] != '.' && vis.insert(i).second) {
        q.push_back(i);
      }
    }
  }
  return false;
}
std::optional<int> mincut(const Bits &g) {
  int h = g.size(), w = g[0].size();
  std::vector<int> ordinary;
  for (int i = 0; i < h * w; ++i) {
    if (g[i / w][i % w] == 'o') {
      ordinary.push_back(i);
    }
  }
  std::optional<int> best;
  for (unsigned m = 0; m < (1u << ordinary.size()); ++m) {
    int z = std::popcount(m);
    if (best && *best <= z) {
      continue;
    }
    Bits b = g;
    for (int i = 0; i < (int)ordinary.size(); ++i) {
      if (m >> i & 1) {
        b[ordinary[i] / w][ordinary[i] % w] = '.';
      }
    }
    if (!reachable(b)) {
      best = z;
    }
  }
  return best;
}
} // namespace
int main() {
  for (int it = 0; it < 600; ++it) {
    int h = 1 + rnd(5), w = 1 + rnd(5);
    Bits g(h, std::string(w, '0'));
    std::vector<Cell> marks;
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        if (rnd(3) == 0) {
          g[r][c] = '1';
          marks.push_back({r, c});
        }
      }
    }
    PeriodicInkRectangle p(g);
    for (int k = 0; k < 9; ++k) {
      int a = rnd(15), b = rnd(15), u = a + rnd(15), v = b + rnd(15), sum = 0;
      for (int i = a; i < u; ++i) {
        for (int j = b; j < v; ++j) {
          sum += g[i % h][j % w] == '1';
        }
      }
      ck(p.count(a, b, u, v) == sum);
    }
    std::vector<int> freq(h + w + 1);
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        int hit = 0;
        for (auto m : marks) {
          hit += i == m.r || j == m.c;
        }
        ++freq[hit];
      }
    }
    for (int k = 0; k <= h + w; ++k) {
      ck(candy_cross_totals(h, w, marks, k) == freq[k]);
    }
    std::array<std::int64_t, 10> occ{};
    for (int i = 0; i + 2 < h; ++i) {
      for (int j = 0; j + 2 < w; ++j) {
        int hit = 0;
        for (auto m : marks) {
          hit += m.r >= i && m.c >= j && m.r < i + 3 && m.c < j + 3;
        }
        ++occ[hit];
      }
    }
    ck(occ == sparse_three_window_histogram(h, w, marks));
    for (int d = 0; d < 4; ++d) {
      std::vector<Cell> cells;
      for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
          bool ok = true;
          for (int r = i - d; r <= i + d; ++r) {
            for (int c = j - d; c <= j + d; ++c) {
              if (std::abs(r - i) + std::abs(c - j) <= d &&
                  (r < 0 || r >= h || c < 0 || c >= w || g[r][c] == '0')) {
                ok = false;
              }
            }
          }
          if (ok) {
            cells.push_back({i, j});
          }
        }
      }
      ck(clear_diamond_centers(g, d) == cells);
    }
  }
  for (int t = 0; t < 1800; ++t) {
    int b = 1 + rnd(7), k = 1 + rnd(9), x = rnd(11), y = rnd(11), u = rnd(11), v = rnd(11);
    ck(main_street_grid_fare(b, k, x, y, u, v) == fare(b, k, x, y, u, v));
  }
  for (int it = 0; it < 500; ++it) {
    int h = 1 + rnd(5), w = 1 + rnd(5);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &c : row) {
        c = rnd(10) - 4;
      }
    }
    std::map<std::uint32_t, std::uint64_t> xs;
    std::string moves(h - 1, 'D');
    moves += std::string(w - 1, 'R');
    do {
      int r = 0, c = 0;
      auto x = static_cast<std::uint32_t>(a[r][c]);
      for (char d : moves) {
        r += d == 'D';
        c += d == 'R';
        x ^= static_cast<std::uint32_t>(a[r][c]);
      }
      ++xs[x];
    } while (std::next_permutation(moves.begin(), moves.end()));
    for (auto [k, n] : xs) {
      ck(mitm_grid_xor_paths(a, k) == n);
    }
    ck(mitm_grid_xor_paths(a, 0x77659811u) == 0);
    std::vector<std::uint64_t> end(h * w);
    auto inc = [&](auto &&self, int p) -> void {
      ++end[p];
      for (int d = 0; d < 4; ++d) {
        int y = p / w + dy[d], x = p % w + dx[d];
        if (y >= 0 && x >= 0 && y < h && x < w && a[y][x] > a[p / w][p % w]) {
          self(self, y * w + x);
        }
      }
    };
    for (int i = 0; i < h * w; ++i) {
      inc(inc, i);
    }
    for (unsigned mod : {1u, 13u, 2000u, 4294967295u}) {
      auto z = all_increasing_grid_walks(a, mod);
      std::uint64_t sum = 0;
      for (int i = 0; i < h * w; ++i) {
        ck(z.ending[i / w][i % w] == end[i] % mod);
        sum += end[i];
      }
      ck(z.total == sum % mod);
    }
  }
  for (int h = 1; h <= 4; ++h) {
    for (int w = 1; w <= 4; ++w) {
      for (int a = 0; a <= h * w / 2; ++a) {
        ck(small_tatami_count(h, w, a, h * w - 2 * a) == tatami(h, w, a));
      }
      ck(small_tatami_count(h, w, 10, 0) == 0);
    }
  }
  for (int h = 0; h <= 4; ++h) {
    for (int w = 1; w <= 5; ++w) {
      for (int start = 0; start < w; ++start) {
        std::vector<unsigned> freq(w);
        auto rec = [&](auto &&self, int row, int pos) -> void {
          if (row == h) {
            ++freq[pos];
            return;
          }
          for (int m = 0; m < 1 << (w - 1); ++m) {
            if (m & (m << 1)) {
              continue;
            }
            int p = pos;
            for (int j = 0; j < w - 1; ++j) {
              if (m >> j & 1) {
                if (j == pos) {
                  p = pos + 1;
                }
                if (j + 1 == pos) {
                  p = pos - 1;
                }
              }
            }
            self(self, row + 1, p);
          }
        };
        rec(rec, 0, start);
        for (auto mod : {1u, 13u, 1000000007u}) {
          auto v = freq;
          for (auto &u : v) {
            u %= mod;
          }
          ck(ladder_row_configurations(h, w, start, mod) == v);
        }
      }
    }
  }
  for (int t = 0; t < 450; ++t) {
    int h = 2 + rnd(2), w = 2 + rnd(2);
    Bits g(h, std::string(w, '.'));
    for (auto &row : g) {
      for (auto &c : row) {
        c = rnd(2) ? '.' : 'o';
      }
    }
    int a = rnd(h * w), b = rnd(h * w - 1);
    b += b >= a;
    g[a / w][a % w] = 'S';
    g[b / w][b % w] = 'T';
    auto x = mincut(g);
    auto got = rook_stone_cut(g);
    ck(x.has_value() == got.has_value());
    if (got) {
      ck((int)got->size() == *x);
      for (auto p : *got) {
        ck(g[p.r][p.c] == 'o');
        g[p.r][p.c] = '.';
      }
      ck(!reachable(g));
    }
  }
  std::cout << checks << " checks\n";
}
