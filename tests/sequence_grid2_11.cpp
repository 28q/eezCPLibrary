#include "../daily/algorithm/ClosedGridWalkCosts.hpp"
#include "../daily/algorithm/CornerCoasterTour.hpp"
#include "../daily/algorithm/DigitJumpBoard.hpp"
#include "../daily/algorithm/FirstFitNotebookStickers.hpp"
#include "../daily/algorithm/NumberedChessTour.hpp"
#include "../daily/algorithm/PostmanAltitudeBand.hpp"
#include "../daily/algorithm/TracedFenceGates.hpp"
#include "../daily/algorithm/TwoBreedPasture.hpp"
#include "../daily/algorithm/DualCoastDrainage.hpp"
#include "../daily/algorithm/KnightSurvivalProbability.hpp"
#include <array>
#include <cmath>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int ct = 0;
void ck(bool ok) {
  ++ct;
  if (!ok) {
    throw std::runtime_error("check " + std::to_string(ct));
  }
}
std::mt19937 rg(143748);
int pick(int m) { return rg() % m; }
constexpr int dy[] = {-1, 0, 1, 0}, dx[] = {0, 1, 0, -1};
long long coaster_best(const Matrix &a, int v, unsigned seen) {
  int h = a.size(), w = a[0].size();
  if (v == h * w - 1) {
    return a.back().back();
  }
  long long best = -1000000;
  for (int d = 0; d < 4; ++d) {
    int r = v / w + dy[d], c = v % w + dx[d], u = r * w + c;
    if (r >= 0 && r < h && c >= 0 && c < w && !(seen >> u & 1u)) {
      best = std::max(best, coaster_best(a, u, seen | 1u << u));
    }
  }
  return best + a[v / w][v % w];
}
long long replay(const Matrix &a, const CornerCoaster &t) {
  int r = 0, c = 0, h = a.size(), w = a[0].size();
  std::set<std::pair<int, int>> seen{{0, 0}};
  long long sum = a[0][0];
  for (char ch : t.moves) {
    auto d = std::string("URDL").find(ch);
    ck(d < 4);
    r += dy[d];
    c += dx[d];
    ck(r >= 0 && c >= 0 && r < h && c < w && seen.emplace(r, c).second);
    sum += a[r][c];
  }
  ck(r == h - 1 && c == w - 1);
  if (t.skipped) {
    ck(!seen.contains({t.skipped->r, t.skipped->c}));
  }
  return sum;
}
std::optional<int> digits(const Bits &g, Cell s) {
  int h = g.size(), w = g[0].size();
  if (g[s.r][s.c] == 'H') {
    return 0;
  }
  std::vector<char> active(h * w);
  bool inf = false;
  auto f = [&](auto &&self, int v) -> int {
    if (active[v]) {
      inf = true;
      return 0;
    }
    if (inf) {
      return 0;
    }
    active[v] = 1;
    int mx = 0;
    for (int d = 0; d < 4; ++d) {
      int r = v / w + dy[d] * (g[v / w][v % w] - '0'), c = v % w + dx[d] * (g[v / w][v % w] - '0');
      if (r >= 0 && r < h && c >= 0 && c < w && g[r][c] != 'H') {
        mx = std::max(mx, self(self, r * w + c));
      }
    }
    active[v] = 0;
    return mx + 1;
  };
  auto ans = f(f, s.r * w + s.c);
  if (inf) {
    return std::nullopt;
  }
  return ans;
}
Bits stickers(int h, int w, const std::vector<Bits> &items) {
  Bits out(h, std::string(w, '0'));
  for (auto g : items) {
    int a = g.size(), b = g[0].size();
    bool used = false;
    for (int k = 0; k < 4 && !used; ++k) {
      int H = k % 2 ? b : a, W = k % 2 ? a : b;
      for (int i = 0; i <= h - H && !used; ++i) {
        for (int j = 0; j <= w - W && !used; ++j) {
          Bits trial = out;
          bool ok = true;
          for (int y = 0; y < a; ++y) {
            for (int x = 0; x < b; ++x) {
              if (g[y][x] == '1') {
                std::array<Cell, 4> p{
                    {{y, x}, {x, a - 1 - y}, {a - 1 - y, b - 1 - x}, {b - 1 - x, y}}};
                auto t = p[k];
                if (out[i + t.r][j + t.c] == '1') {
                  ok = false;
                }
                trial[i + t.r][j + t.c] = '1';
              }
            }
          }
          if (ok) {
            used = true;
            out.swap(trial);
          }
        }
      }
    }
  }
  return out;
}
// Unit-time layered BFS for lexicographic second objective, including next needed label in every
// state.
std::pair<int, int> chess(const Matrix &a) {
  int n = a.size(), s = n * n, start = 0;
  for (int i = 0; i < s; ++i) {
    if (a[i / n][i % n] == 1) {
      start = i;
    }
  }
  if (s == 1) {
    return {0, 0};
  }
  const int inf = 100000;
  int states = (s + 1) * s * 3;
  std::vector<int> cur(states, inf), earliest(states, inf);
  auto id = [&](int k, int p, int t) { return (k * s + p) * 3 + t; };
  for (int t = 0; t < 3; ++t) {
    cur[id(1, start, t)] = 0;
  }
  for (int round = 0; round < states; ++round) {
    int best = inf;
    std::vector<int> next(states, inf);
    for (int x = 0; x < states; ++x) {
      if (cur[x] == inf) {
        continue;
      }
      int k = x / 3 / s, p = x / 3 % s, t = x % 3;
      if (k == s) {
        best = std::min(best, cur[x]);
        continue;
      }
      earliest[x] = round;
      for (int u = 0; u < s; ++u) {
        int dr = std::abs(u / n - p / n), dc = std::abs(u % n - p % n);
        bool legal = (t == 0 ? (dr * dr + dc * dc == 5) : t == 1 ? dr == dc : dr * dc == 0);
        if (u != p && legal) {
          int j = id(k + (a[u / n][u % n] == k + 1), u, t);
          if (earliest[j] > round) {
            next[j] = std::min(next[j], cur[x]);
          }
        }
      }
      for (int z = 0; z < 3; ++z) {
        int j = id(k, p, z);
        if (z != t && earliest[j] > round) {
          next[j] = std::min(next[j], cur[x] + 1);
        }
      }
    }
    if (best < inf) {
      return {round, best};
    }
    cur.swap(next);
  }
  throw std::logic_error("no tour");
}
std::vector<int> floodband(const Matrix &a, int lo, int hi, int s) {
  int h = a.size(), w = a[0].size();
  std::vector<int> on(h * w);
  if (a[s / w][s % w] < lo || a[s / w][s % w] > hi) {
    return on;
  }
  on[s] = 1;
  for (;;) {
    auto next = on;
    for (int i = 0; i < h * w; ++i) {
      if (!on[i]) {
        continue;
      }
      for (int j = 0; j < h * w; ++j) {
        if (std::abs(i / w - j / w) <= 1 && std::abs(i % w - j % w) <= 1 && a[j / w][j % w] >= lo &&
            a[j / w][j % w] <= hi) {
          next[j] = 1;
        }
      }
    }
    if (next == on) {
      return on;
    }
    on = next;
  }
}
int gate_count(std::string path) {
  int n = 4 * path.size() + 5, r = n / 2, c = r;
  Bits blocked(n, std::string(n, '0'));
  blocked[r][c] = '1';
  for (char ch : path) {
    int d = std::string("NESW").find(ch);
    for (int j = 0; j < 2; ++j) {
      r += dy[d];
      c += dx[d];
      blocked[r][c] = '1';
    }
  }
  int components = 0;
  for (int s = 0; s < n * n; ++s) {
    if (blocked[s / n][s % n] == '1') {
      continue;
    }
    ++components;
    std::vector<int> q{s};
    blocked[s / n][s % n] = '1';
    for (std::size_t i = 0; i < q.size(); ++i) {
      for (int d = 0; d < 4; ++d) {
        int y = q[i] / n + dy[d], x = q[i] % n + dx[d];
        if (y >= 0 && x >= 0 && y < n && x < n && blocked[y][x] == '0') {
          blocked[y][x] = '1';
          q.push_back(y * n + x);
        }
      }
    }
  }
  return components - 1;
}
PastureRegions past(const Matrix &a) {
  int h = a.size(), w = a[0].size();
  std::set<int> labels;
  for (auto row : a) {
    for (int v : row) {
      labels.insert(v);
    }
  }
  PastureRegions ans{};
  for (int x : labels) {
    for (int y : labels) {
      if (y < x) {
        continue;
      }
      std::vector<bool> vis(h * w);
      for (int p = 0; p < h * w; ++p) {
        if (vis[p] || (a[p / w][p % w] != x && a[p / w][p % w] != y)) {
          continue;
        }
        std::vector<int> q{p};
        bool xs = false, ys = false;
        vis[p] = true;
        for (std::size_t i = 0; i < q.size(); ++i) {
          int v = q[i], color = a[v / w][v % w];
          xs |= color == x;
          ys |= color == y;
          for (int d = 0; d < 4; ++d) {
            int r = v / w + dy[d], c = v % w + dx[d];
            if (r >= 0 && r < h && c >= 0 && c < w && !vis[r * w + c] &&
                (a[r][c] == x || a[r][c] == y)) {
              vis[r * w + c] = true;
              q.push_back(r * w + c);
            }
          }
        }
        if (xs && ys) {
          auto &z = x == y ? ans.one : ans.two;
          z = std::max(z, (int)q.size());
        }
      }
    }
  }
  return ans;
}
} // namespace
int main() {
  for (int z = 0; z < 800; ++z) {
    int h = 1 + pick(4), w = 1 + pick(4), k = pick(9);
    Matrix right(h, std::vector<std::int32_t>(w - 1)), down(h - 1, std::vector<std::int32_t>(w));
    for (auto g : {&right, &down}) {
      for (auto &row : *g) {
        for (auto &v : row) {
          v = pick(10);
        }
      }
    }
    auto got = closed_grid_walk_costs(h, w, right, down, k);
    int inf = 100000;
    for (int s = 0; s < h * w; ++s) {
      std::vector<int> dist(h * w, inf);
      dist[s] = 0;
      for (int t = 0; t < k; ++t) {
        std::vector<int> next(h * w, inf);
        for (int v = 0; v < h * w; ++v) {
          for (int d = 0; d < 4; ++d) {
            int r = v / w + dy[d], c = v % w + dx[d];
            if (r >= 0 && r < h && c >= 0 && c < w) {
              int cost = d % 2 ? right[r][std::min(c, v % w)] : down[std::min(r, v / w)][c];
              next[r * w + c] = std::min(next[r * w + c], dist[v] + cost);
            }
          }
        }
        dist.swap(next);
      }
      ck(got[s / w][s % w] == (dist[s] == inf ? -1 : dist[s]));
    }
  }
  for (int t = 0; t < 480; ++t) {
    int h = 1 + pick(5), w = 1 + pick(5);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &v : row) {
        v = 1 + pick(10);
      }
    }
    auto v = corner_coaster_tour(a);
    ck(replay(a, v) == v.score);
    if (h * w <= 16) {
      ck(v.score == coaster_best(a, 0, 1));
    }
  }
  for (int s = 0; s < 729; ++s) {
    Bits g(2, std::string(3, 'H'));
    int code = s;
    for (auto &row : g) {
      for (auto &ch : row) {
        ch = std::string("H12")[code % 3];
        code /= 3;
      }
    }
    for (int i = 0; i < 6; ++i) {
      ck(digit_jump_board(g, {i / 3, i % 3}) == digits(g, {i / 3, i % 3}));
    }
  }
  for (int it = 0; it < 570; ++it) {
    int h = 1 + pick(5), w = 1 + pick(5);
    std::vector<Bits> arr;
    for (int k = pick(7); k; --k) {
      int r = 1 + pick(3), c = 1 + pick(4);
      Bits b(r, std::string(c, '0'));
      for (auto &row : b) {
        for (auto &ch : row) {
          ch += pick(2);
        }
      }
      b[pick(r)][pick(c)] = '1';
      arr.push_back(b);
    }
    ck(stickers(h, w, arr) == first_fit_notebook_stickers(h, w, arr).board);
  }
  for (int i = 0; i < 100; ++i) {
    int n = 1 + pick(3);
    std::vector<int> line(n * n);
    std::iota(line.begin(), line.end(), 1);
    std::shuffle(line.begin(), line.end(), rg);
    Matrix a(n, std::vector<std::int32_t>(n));
    for (int v = 0; v < n * n; ++v) {
      a[v / n][v % n] = line[v];
    }
    ck(chess(a) == numbered_chess_tour(a));
  }
  for (int i = 0; i < 380; ++i) {
    int h = 1 + pick(4), w = 1 + pick(4), s = pick(h * w);
    Cell st{s / w, s % w};
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &v : row) {
        v = pick(7) - 3;
      }
    }
    std::vector<Cell> homes;
    for (int j = pick(6); j; --j) {
      homes.push_back({pick(h), pick(w)});
    }
    auto got = postman_altitude_band(a, st, homes);
    int best = 7;
    for (int l = -3; l <= a[st.r][st.c]; ++l) {
      for (int u = a[st.r][st.c]; u <= 3; ++u) {
        auto reach = floodband(a, l, u, s);
        bool ok = true;
        for (auto p : homes) {
          ok &= reach[p.r * w + p.c] != 0;
        }
        if (ok) {
          best = std::min(best, u - l);
        }
      }
    }
    ck(best == got.width);
    auto reach = floodband(a, got.low, got.high, s);
    ck(reach[s]);
    for (auto p : homes) {
      ck(reach[p.r * w + p.c]);
    }
    auto one = past(a), two = two_breed_pasture(a);
    ck(one.one == two.one && one.two == two.two);
    auto co = dual_coast_drainage(a);
    std::vector<Cell> direct;
    for (int id = 0; id < h * w; ++id) {
      std::vector<int> q{id};
      std::set<int> vis{id};
      bool X = false, Y = false;
      for (std::size_t t = 0; t < q.size(); ++t) {
        int r = q[t] / w, c = q[t] % w;
        X |= !r || !c;
        Y |= r == h - 1 || c == w - 1;
        for (int d = 0; d < 4; ++d) {
          int y = r + dy[d], x = c + dx[d];
          if (y >= 0 && x >= 0 && y < h && x < w && a[y][x] <= a[r][c] &&
              vis.insert(y * w + x).second) {
            q.push_back(y * w + x);
          }
        }
      }
      if (X && Y) {
        direct.push_back({id / w, id % w});
      }
    }
    ck(direct == co);
  }
  for (int i = 0; i < 320; ++i) {
    std::string p;
    for (int k = pick(15); k; --k) {
      p += std::string("NESW")[pick(4)];
    }
    ck(traced_fence_gates(p) == static_cast<std::size_t>(gate_count(p)));
  }
  for (int h = 1; h <= 4; ++h) {
    for (int w = 1; w <= 5; ++w) {
      for (int i = 0; i < h * w; ++i) {
        for (int k = 0; k <= 4; ++k) {
          auto count = [&](auto &&self, int r, int c, int n) -> int {
            if (r < 0 || r >= h || c < 0 || c >= w) {
              return 0;
            }
            if (!n) {
              return 1;
            }
            int res = 0;
            for (int y = -2; y <= 2; ++y) {
              for (int x = -2; x <= 2; ++x) {
                if (std::abs(y) * std::abs(x) == 2) {
                  res += self(self, r + y, c + x, n - 1);
                }
              }
            }
            return res;
          };
          ck(knight_survival_probability(h, w, {i / w, i % w}, k) ==
             std::ldexp(static_cast<long double>(count(count, i / w, i % w, k)), -3 * k));
        }
      }
    }
  }
  std::cout << ct << " checks\n";
}
