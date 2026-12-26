#include "../daily/algorithm/FaceTurnCube.hpp"
#include "../daily/algorithm/ColoredStackBoard.hpp"
#include "../daily/algorithm/ParitySplitFireballs.hpp"
#include "../daily/algorithm/LampFacingCoverage.hpp"
#include "../daily/algorithm/SpiralMarbleCascades.hpp"
#include "../daily/algorithm/ComponentScoreDie.hpp"
#include "../daily/algorithm/MoatLayoutTable.hpp"
#include "../daily/algorithm/LargestMagicPatch.hpp"
#include "../daily/algorithm/MonopoleMagnetComponents.hpp"
#include "../daily/algorithm/ThreeBarrierFlood.hpp"
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int checks = 0;
void eq(bool ok) {
  ++checks;
  if (!ok) {
    throw std::runtime_error("failed check " + std::to_string(checks));
  }
}
std::mt19937 rng(908114);
int rnd(int n) { return static_cast<int>(rng() % n); }
constexpr int DY[] = {-1, 0, 1, 0}, DX[] = {0, 1, 0, -1};
int magic(const Matrix &a) {
  int h = a.size(), w = a[0].size(), mx = 0;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      for (int k = 1; r + k <= h && c + k <= w; ++k) {
        std::set<long long> s;
        long long p = 0, q = 0;
        for (int i = 0; i < k; ++i) {
          long long x = 0, y = 0;
          for (int j = 0; j < k; ++j) {
            x += a[r + i][c + j];
            y += a[r + j][c + i];
          }
          s.insert(x);
          s.insert(y);
          p += a[r + i][c + i];
          q += a[r + i][c + k - 1 - i];
        }
        s.insert(p);
        s.insert(q);
        if (s.size() == 1) {
          mx = std::max(mx, k);
        }
      }
    }
  }
  return mx;
}
int flood(Matrix a) {
  int h = a.size(), w = a[0].size();
  for (;;) {
    auto b = a;
    for (int y = 0; y < h; ++y) {
      for (int x = 0; x < w; ++x) {
        if (a[y][x] == 0) {
          for (int d = 0; d < 4; ++d) {
            int r = y + DY[d], c = x + DX[d];
            if (r >= 0 && c >= 0 && r < h && c < w && a[r][c] == 2) {
              b[y][x] = 2;
            }
          }
        }
      }
    }
    if (a == b) {
      break;
    }
    a = b;
  }
  int ret = 0;
  for (auto const &row : a) {
    ret += std::count(row.begin(), row.end(), 0);
  }
  return ret;
}
int lab(const Matrix &a) {
  int h = a.size(), w = a[0].size(), best = -1;
  for (int i = 0; i < h * w; ++i) {
    for (int j = 0; j < i; ++j) {
      for (int k = 0; k < j; ++k) {
        auto b = a;
        bool ok = true;
        for (int v : {i, j, k}) {
          if (b[v / w][v % w]) {
            ok = false;
          }
          b[v / w][v % w] = 1;
        }
        if (ok) {
          best = std::max(best, flood(b));
        }
      }
    }
  }
  return best;
}
std::optional<int> magnet(const Bits &g) {
  int h = g.size(), w = g[0].size();
  auto seg = [](auto v) {
    auto a = std::find(v.begin(), v.end(), '1');
    if (a == v.end()) {
      return 0;
    }
    auto z = std::find(a, v.end(), '0');
    return std::find(z, v.end(), '1') == v.end() ? 1 : 2;
  };
  bool x = false, y = false;
  for (auto row : g) {
    auto s = seg(row);
    if (s == 2) {
      return std::nullopt;
    }
    x |= !s;
  }
  for (int c = 0; c < w; ++c) {
    std::string col;
    for (auto row : g) {
      col += row[c];
    }
    auto s = seg(col);
    if (s == 2) {
      return std::nullopt;
    }
    y |= !s;
  }
  if (x != y) {
    return std::nullopt;
  }
  std::vector<int> label(h * w);
  for (int i = 0; i < h * w; ++i) {
    label[i] = i;
  }
  for (int v = 0; v < h * w; ++v) {
    if (g[v / w][v % w] == '0') {
      continue;
    }
    for (int u = v + 1; u < h * w; ++u) {
      if (g[u / w][u % w] == '1' && std::abs(v / w - u / w) + std::abs(v % w - u % w) == 1) {
        auto a = label[v], b = label[u];
        std::replace(label.begin(), label.end(), b, a);
      }
    }
  }
  std::set<int> seen;
  for (int i = 0; i < h * w; ++i) {
    if (g[i / w][i % w] == '1') {
      seen.insert(label[i]);
    }
  }
  return static_cast<int>(seen.size());
}
// Count boundary cycles on lattice vertices, not primal/complement cell flood filling.
bool moat_ok(unsigned m) {
  std::array<unsigned, 25> nbr{};
  auto edge = [&](int a, int b) {
    nbr[a] ^= 1u << b;
    nbr[b] ^= 1u << a;
  };
  for (int i = 0; i < 16; ++i) {
    if (m >> i & 1) {
      int p = i / 4 * 5 + i % 4;
      edge(p, p + 1);
      edge(p, p + 5);
      edge(p + 1, p + 6);
      edge(p + 5, p + 6);
    }
  }
  unsigned alive = 0;
  for (int i = 0; i < 25; ++i) {
    if (nbr[i]) {
      if (std::popcount(nbr[i]) != 2) {
        return false;
      }
      alive |= 1u << i;
    }
  }
  if (!alive) {
    return false;
  }
  int start = std::countr_zero(alive), v = start, old = -1;
  unsigned visited = 0;
  do {
    visited |= 1u << v;
    unsigned next = nbr[v];
    if (old >= 0) {
      next &= ~(1u << old);
    }
    old = v;
    v = std::countr_zero(next);
  } while (v != start);
  return alive == visited;
}
int lamps(const Matrix &a, const std::vector<int> &turns) {
  int h = a.size(), w = a[0].size(), ans = 0, which = 0;
  Matrix index = a;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[r][c] >= 1 && a[r][c] <= 5) {
        index[r][c] = which++;
      }
    }
  }
  std::array<std::set<int>, 6> rays{{{}, {0}, {0, 2}, {0, 1}, {0, 1, 2}, {0, 1, 2, 3}}};
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[r][c]) {
        continue;
      }
      bool lit = false;
      for (int d = 0; d < 4; ++d) {
        for (int y = r + DY[d], x = c + DX[d]; y >= 0 && x >= 0 && y < h && x < w && a[y][x] != 6;
             y += DY[d], x += DX[d]) {
          int t = a[y][x];
          if (t && rays[t].contains((d + 6 - turns[index[y][x]]) % 4)) {
            lit = true;
          }
        }
      }
      ans += !lit;
    }
  }
  return ans;
}
std::vector<ToroidBall> particles(int n, std::vector<ToroidBall> b, int k) {
  constexpr int ry[] = {-1, -1, 0, 1, 1, 1, 0, -1}, cx[] = {0, 1, 1, 1, 0, -1, -1, -1};
  while (k--) {
    for (auto &f : b) {
      for (int t = 0; t < f.speed; ++t) {
        f.at.r = (f.at.r + n + ry[f.direction]) % n;
        f.at.c = (f.at.c + n + cx[f.direction]) % n;
      }
    }
    std::vector<ToroidBall> z;
    for (int r = 0; r < n; ++r) {
      for (int c = 0; c < n; ++c) {
        std::vector<ToroidBall> g;
        for (auto f : b) {
          if (f.at == Cell{r, c}) {
            g.push_back(f);
          }
        }
        if (g.size() == 1) {
          z.push_back(g[0]);
        } else if (!g.empty()) {
          int mass = 0, s = 0;
          std::set<int> par;
          for (auto f : g) {
            mass += f.mass;
            s += f.speed;
            par.insert(f.direction % 2);
          }
          if (mass / 5) {
            for (int d = par.size() - 1; d < 8; d += 2) {
              z.push_back({{r, c}, mass / 5, s / static_cast<int>(g.size()), d});
            }
          }
        }
      }
    }
    b.swap(z);
  }
  return b;
}
std::optional<std::pair<int, int>> tower(const Matrix &a, std::vector<StackPawn> p, int R) {
  int h = a.size(), w = a[0].size(), n = p.size();
  std::vector<int> z(n, 0);
  for (int turn = 1; turn <= R; ++turn) {
    for (int k = 0; k < n; ++k) {
      auto at = p[k].at;
      Cell to;
      int d = p[k].direction;
      auto pos = [&](int t) { return Cell{at.r + DY[t], at.c + DX[t]}; };
      auto bad = [&](Cell x) {
        return x.r < 0 || x.c < 0 || x.r >= h || x.c >= w || a[x.r][x.c] == 2;
      };
      to = pos(d);
      if (bad(to)) {
        d = (d + 2) % 4;
        p[k].direction = d;
        to = pos(d);
      }
      if (bad(to)) {
        continue;
      }
      int top = 0, hi = z[k];
      for (int j = 0; j < n; ++j) {
        if (p[j].at == to) {
          top = std::max(top, z[j] + 1);
        }
        if (p[j].at == at) {
          hi = std::max(hi, z[j]);
        }
      }
      int base = z[k];
      for (int j = 0; j < n; ++j) {
        if (p[j].at == at && z[j] >= base) {
          p[j].at = to;
          z[j] = top + (a[to.r][to.c] == 1 ? hi - z[j] : z[j] - base);
        }
      }
      if (top + hi - base + 1 >= 4) {
        return std::pair{turn, k};
      }
    }
  }
  return std::nullopt;
}
DieComponentTour literal_die(const Matrix &a, int steps) {
  int h = a.size(), w = a[0].size();
  int t = 1, b = 6, e = 3, l = 4, f = 5, n = 2, r = 0, c = 0, d = 1;
  long long score = 0;
  while (steps--) {
    int y = r + DY[d], x = c + DX[d];
    if (y < 0 || y >= h || x < 0 || x >= w) {
      d = (d + 2) % 4;
    }
    r += DY[d];
    c += DX[d];
    auto A = t, B = b, E = e, L = l, F = f, N = n;
    if (d == 0) {
      t = F;
      b = N;
      n = A;
      f = B;
    }
    if (d == 1) {
      t = L;
      b = E;
      e = A;
      l = B;
    }
    if (d == 2) {
      t = N;
      b = F;
      n = B;
      f = A;
    }
    if (d == 3) {
      t = E;
      b = L;
      e = B;
      l = A;
    }
    std::set<std::pair<int, int>> vis{{r, c}};
    for (;;) {
      auto old = vis;
      for (auto [i, j] : old) {
        for (int dd = 0; dd < 4; ++dd) {
          int u = i + DY[dd], v = j + DX[dd];
          if (u >= 0 && u < h && v >= 0 && v < w && a[u][v] == a[r][c]) {
            vis.insert({u, v});
          }
        }
      }
      if (vis == old) {
        break;
      }
    }
    score += static_cast<long long>(vis.size()) * a[r][c];
    if (b > a[r][c]) {
      d = (d + 1) % 4;
    }
    if (b < a[r][c]) {
      d = (d + 3) % 4;
    }
  }
  return {score, {r, c}, d};
}
} // namespace
namespace {
MarbleCascade marble_ref(Matrix a, const std::vector<std::pair<int, int>> &spells) {
  int n = a.size(), m = n / 2;
  MarbleCascade out;
  std::vector<Cell> path;
  for (int radius = 1; radius <= m; ++radius) {
    int r = m - radius + 1, c = m - radius;
    for (; r < m + radius; ++r) {
      path.push_back({r, c});
    }
    for (; c < m + radius; ++c) {
      path.push_back({r, c});
    }
    for (; r > m - radius; --r) {
      path.push_back({r, c});
    }
    for (; c >= m - radius; --c) {
      path.push_back({r, c});
    }
  }
  for (auto [d, dist] : spells) {
    for (int t = 1; t <= dist; ++t) {
      a[m + t * DY[d]][m + t * DX[d]] = 0;
    }
    std::vector<int> line;
    for (auto [r, c] : path) {
      if (a[r][c]) {
        line.push_back(a[r][c]);
      }
    }
    for (;;) {
      std::vector<bool> remove(line.size());
      for (std::size_t i = 0; i + 3 < line.size(); ++i) {
        if (line[i] == line[i + 1] && line[i] == line[i + 2] && line[i] == line[i + 3]) {
          std::fill(remove.begin() + i, remove.begin() + i + 4, true);
        }
      }
      if (std::count(remove.begin(), remove.end(), true) == 0) {
        break;
      }
      for (int i = static_cast<int>(line.size()) - 1; i >= 0; --i) {
        if (remove[i]) {
          ++out.exploded[line[i]];
          line.erase(line.begin() + i);
        }
      }
    }
    std::vector<std::pair<int, int>> runs;
    for (int x : line) {
      if (runs.empty() || runs.back().second != x) {
        runs.emplace_back(0, x);
      }
      ++runs.back().first;
    }
    for (std::size_t i = 0; i < path.size(); ++i) {
      auto [r, c] = path[i];
      a[r][c] = (i / 2 < runs.size() ? (i % 2 ? runs[i / 2].second : runs[i / 2].first) : 0);
    }
  }
  out.board = std::move(a);
  return out;
}
} // namespace
int main() {
  MoatLayoutTable mt;
  std::vector<int> counts(65536);
  for (unsigned m = 1; m < 65536; ++m) {
    if (moat_ok(m)) {
      for (unsigned s = m;; s = (s - 1) & m) {
        ++counts[s];
        if (s == 0) {
          break;
        }
      }
    }
  }
  for (unsigned m = 0; m < 65536; ++m) {
    eq(mt.count(m) == counts[m]);
  }
  for (int h = 1; h <= 3; ++h) {
    for (int w = 1; w <= 4; ++w) {
      for (int m = 0; m < 1 << (h * w); ++m) {
        Bits g(h, std::string(w, '0'));
        for (int i = 0; i < h * w; ++i) {
          g[i / w][i % w] += ((m >> i) & 1);
        }
        eq(magnet(g) == monopole_magnet_components(g));
      }
    }
  }
  for (int it = 0; it < 1400; ++it) {
    int h = 1 + rnd(5), w = 1 + rnd(5);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &x : row) {
        x = rnd(7) - 3;
      }
    }
    auto t = largest_magic_patch(a);
    eq(t.side == magic(a));
    Matrix pick(t.side, std::vector<std::int32_t>(t.side));
    for (int r = 0; r < t.side; ++r) {
      for (int c = 0; c < t.side; ++c) {
        pick[r][c] = a[t.upper_left.r + r][t.upper_left.c + c];
      }
    }
    eq(t.side == magic(pick) &&
       std::accumulate(pick.front().begin(), pick.front().end(), std::int64_t(0)) == t.sum);
  }
  for (int it = 0; it < 380; ++it) {
    int h = 1 + rnd(3), w = 1 + rnd(4);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &x : row) {
        int q = rnd(6);
        x = q < 4 ? 0 : q - 3;
      }
    }
    auto s = three_barrier_flood(a);
    eq((s ? s->dry : -1) == lab(a));
    if (s) {
      for (auto p : s->walls) {
        eq(a[p.r][p.c] == 0);
        a[p.r][p.c] = 1;
      }
      eq(flood(a) == s->dry);
    }
  }
  for (int it = 0; it < 420; ++it) {
    int h = 1 + rnd(4), w = 1 + rnd(4), count = 0;
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &x : row) {
        int t = rnd(10);
        if (t < 3 && count < 4) {
          x = 1 + rnd(5);
          ++count;
        } else {
          x = t < 6 ? 6 : 0;
        }
      }
    }
    auto v = lamp_facing_coverage(a);
    int best = h * w;
    for (int mask = 0; mask < 1 << (2 * count); ++mask) {
      std::vector<int> ds(count);
      for (int j = 0; j < count; ++j) {
        ds[j] = mask >> (2 * j) & 3;
      }
      best = std::min(best, lamps(a, ds));
    }
    eq(v.unlit == best);
    eq(v.unlit == lamps(a, v.rotations));
  }
  for (int t = 0; t < 530; ++t) {
    int n = 1 + rnd(5), p = rnd(10), k = rnd(5);
    std::vector<ToroidBall> b;
    while (p--) {
      b.push_back({{rnd(n), rnd(n)}, 1 + rnd(20), rnd(12), rnd(8)});
    }
    eq(parity_split_fireballs(n, b, k) == particles(n, b, k));
  }
  for (int t = 0; t < 750; ++t) {
    int n = 2 + rnd(3), p = 1 + rnd(n * n), R = rnd(14);
    Matrix a(n, std::vector<std::int32_t>(n));
    for (auto &row : a) {
      for (auto &x : row) {
        x = rnd(3);
      }
    }
    std::vector<int> idx(n * n);
    std::iota(idx.begin(), idx.end(), 0);
    std::shuffle(idx.begin(), idx.end(), rng);
    std::vector<StackPawn> ps;
    for (int i = 0; i < p; ++i) {
      ps.push_back({{idx[i] / n, idx[i] % n}, rnd(4)});
    }
    eq(colored_stack_board(a, ps, R) == tower(a, ps, R));
  }
  for (int t = 0; t < 650; ++t) {
    int h = 2 + rnd(4), w = 2 + rnd(4), k = rnd(20);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &x : row) {
        x = 1 + rnd(6);
      }
    }
    auto x = component_score_die(a, k), y = literal_die(a, k);
    eq(x.at == y.at && x.score == y.score && x.direction == y.direction);
  }
  for (int t = 0; t < 650; ++t) {
    int n = 1 + 2 * rnd(4);
    Matrix a(n, std::vector<std::int32_t>(n));
    for (auto &row : a) {
      for (auto &x : row) {
        x = rnd(4);
      }
    }
    a[n / 2][n / 2] = 0;
    std::vector<std::pair<int, int>> q;
    for (int i = rnd(7); i; --i) {
      q.push_back({rnd(4), rnd(n / 2 + 1)});
    }
    auto x = spiral_marble_cascades(a, q), y = marble_ref(a, q);
    eq(x.board == y.board && x.exploded == y.exploded);
  }
  std::string faces = "UDFBLR";
  auto plain = face_turn_cube({});
  for (int t = 0; t < 460; ++t) {
    std::vector<std::string> moves;
    for (int i = rnd(20); i; --i) {
      moves.push_back(std::string{faces[rnd(6)], rnd(2) ? '+' : '-'});
    }
    auto g = face_turn_cube(moves);
    for (int i = 0; i < 6; ++i) {
      eq(g[faces[i]][1][1] == plain[faces[i]][1][1]);
    }
    auto c = faces[rnd(6)];
    std::string single{c, '+'};
    auto turn = moves;
    for (int i = 0; i < 4; ++i) {
      turn.push_back(single);
    }
    eq(face_turn_cube(turn) == g);
    for (int i = static_cast<int>(moves.size()) - 1; i >= 0; --i) {
      moves.push_back(std::string{moves[i][0], moves[i][1] == '+' ? '-' : '+'});
    }
    eq(face_turn_cube(moves) == plain);
  }
  std::cout << checks << " checks\n";
}
