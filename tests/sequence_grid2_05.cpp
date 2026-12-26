#include "../daily/algorithm/CubeNetFolding.hpp"
#include "../daily/algorithm/DragonCurveUnitSquares.hpp"
#include "../daily/algorithm/GrowingFishHunt.hpp"
#include "../daily/algorithm/ReflectingLakeHarvest.hpp"
#include "../daily/algorithm/ForcedOpeningTimesWalk.hpp"
#include "../daily/algorithm/MaxClearanceGridRoute.hpp"
#include "../daily/algorithm/MixedApartmentLights.hpp"
#include "../daily/algorithm/ColumnMajorStarPacking.hpp"
#include "../daily/algorithm/SeparatedLTrominoes.hpp"
#include "../daily/algorithm/ScoredThreeInRow.hpp"
#include <array>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int checks = 0;
void check(bool b) {
  ++checks;
  if (!b) {
    std::cerr << "failed check " << checks << '\n';
    std::abort();
  }
}
using Pt = std::pair<int, int>;
using Poly = std::set<Pt>;
constexpr std::array<int, 4> dy = {-1, 0, 1, 0}, dx = {0, 1, 0, -1};
Poly norm(const Poly &p) {
  int i = p.begin()->first, j = p.begin()->second;
  for (auto [r, c] : p) {
    j = std::min(j, c);
  }
  Poly q;
  for (auto [r, c] : p) {
    q.insert({r - i, c - j});
  }
  return q;
}
Poly free_key(Poly p) {
  Poly best = norm(p);
  for (int reflect = 0; reflect < 2; ++reflect) {
    for (int rot = 0; rot < 4; ++rot) {
      Poly q;
      for (auto [r, c] : p) {
        q.insert({c, -r});
      }
      p = norm(q);
      best = std::min(best, p);
    }
    Poly q;
    for (auto [r, c] : p) {
      q.insert({r, -c});
    }
    p = norm(q);
  }
  return best;
}
// Instead of propagating 3D orientations, match oriented corners to the
// vertices 0..7 of a literal cube, using each physical face exactly once.
bool face_matching(const Poly &p) {
  constexpr int faces[][4] = {{0, 4, 6, 2}, {1, 3, 7, 5}, {0, 1, 5, 4},
                              {2, 6, 7, 3}, {0, 2, 3, 1}, {4, 5, 7, 6}};
  std::vector<Pt> order{*p.begin()};
  for (std::size_t i = 0; i < order.size(); ++i) {
    for (int d = 0; d < 4; ++d) {
      Pt x = {order[i].first + dy[d], order[i].second + dx[d]};
      if (p.contains(x) && std::find(order.begin(), order.end(), x) == order.end()) {
        order.push_back(x);
      }
    }
  }
  std::array<std::array<int, 4>, 6> corners{};
  auto dfs = [&](auto &&self, int i, int used) -> bool {
    if (i == 6) {
      return true;
    }
    for (int f = 0; f < (i == 0 ? 1 : 6); ++f) {
      if (!(used >> f & 1)) {
        for (int s = 0; s < (i == 0 ? 1 : 4); ++s) {
          for (int k = 0; k < 4; ++k) {
            corners[i][k] = faces[f][(k + s) % 4];
          }
          bool ok = true;
          for (int d = 0; d < 4; ++d) {
            Pt q = {order[i].first + dy[d], order[i].second + dx[d]};
            auto it = std::find(order.begin(), order.begin() + i, q);
            if (it != order.begin() + i) {
              int j = static_cast<int>(it - order.begin());
              ok &= corners[i][d] == corners[j][(d + 3) % 4] &&
                    corners[i][(d + 1) % 4] == corners[j][(d + 2) % 4];
            }
          }
          if (ok && self(self, i + 1, used | (1 << f))) {
            return true;
          }
        }
      }
    }
    return false;
  };
  return dfs(dfs, 0, 0);
}
void cube() {
  std::set<Poly> shapes{{{0, 0}}};
  for (int size = 1; size < 6; ++size) {
    std::set<Poly> out;
    for (auto &p : shapes) {
      for (auto [r, c] : p) {
        for (int d = 0; d < 4; ++d) {
          Pt q{r + dy[d], c + dx[d]};
          if (p.contains(q)) {
            continue;
          }
          Poly t = p;
          t.insert(q);
          out.insert(norm(t));
        }
      }
    }
    shapes = std::move(out);
  }
  std::set<Poly> good, all;
  for (auto &p : shapes) {
    Bits g(6, std::string(6, '0'));
    for (auto [r, c] : p) {
      g[r][c] = '1';
    }
    bool answer = cube_net_folding(g);
    check(answer == face_matching(p));
    all.insert(free_key(p));
    if (answer) {
      good.insert(free_key(p));
    }
  }
  check(all.size() == 35 && good.size() == 11);
}
int reference_score(std::array<int, 9> &board, const std::array<std::int32_t, 9> &weights, int turn,
                    int played) {
  for (int s = -1; s <= 1; s += 2) {
    for (int j = 0; j < 3; ++j) {
      if ((board[3 * j] == s && board[3 * j + 1] == s && board[3 * j + 2] == s) ||
          (board[j] == s && board[j + 3] == s && board[j + 6] == s)) {
        return s;
      }
    }
    if (board[4] == s && ((board[0] == s && board[8] == s) || (board[2] == s && board[6] == s))) {
      return s;
    }
  }
  if (played == 9) {
    std::int64_t sum = 0;
    for (int j = 0; j < 9; ++j) {
      sum += std::int64_t(board[j]) * weights[j];
    }
    return (sum > 0) - (sum < 0);
  }
  int best = -2;
  for (int j = 0; j < 9; ++j) {
    if (!board[j]) {
      board[j] = turn;
      best = std::max(best, turn * reference_score(board, weights, -turn, played + 1));
      board[j] = 0;
      if (best == 1) {
        break;
      }
    }
  }
  return turn * best;
}
void ttt(std::mt19937 &rng) {
  for (int rep = 0; rep < 40; ++rep) {
    std::array<std::int32_t, 9> weights{};
    for (auto &v : weights) {
      v = static_cast<std::int32_t>(rng() % 201) - 100;
    }
    std::array<int, 9> board{};
    auto result = scored_three_in_row(weights);
    int best = -2;
    std::vector<Cell> first;
    for (int j = 0; j < 9; ++j) {
      board[j] = 1;
      int val = reference_score(board, weights, -1, 1);
      board[j] = 0;
      if (val > best) {
        best = val;
        first.clear();
      }
      if (val == best) {
        first.push_back({j / 3, j % 3});
      }
    }
    check(result.outcome == best && result.first == first);
  }
}
void apartments() {
  for (int w = 1; w <= 12; ++w) {
    for (int mask = 0; mask < (1 << w); ++mask) {
      for (int k = 0; k <= w / 4; ++k) {
        std::string row(w, '0');
        for (int i = 0; i < w; ++i) {
          if (mask >> i & 1) {
            row[i] = '1';
          }
        }
        int lo = 20, hi = -1;
        auto dfs = [&](auto &&self, int i, int left, int sum) -> void {
          if (i == w) {
            if (left == 0) {
              lo = std::min(lo, sum);
              hi = std::max(hi, sum);
            }
            return;
          }
          self(self, i + 1, left, sum + (row[i] == '1'));
          if (left && i + 1 < w) {
            self(self, i + 2, left - 1, sum + (row[i] == '1' || row[i + 1] == '1'));
          }
        };
        dfs(dfs, 0, k, 0);
        check(mixed_apartment_lights({row}, k) == std::pair{lo, hi});
      }
    }
  }
}
void trominoes() {
  int h = 3, w = 4;
  std::vector<std::pair<int, int>> tiles;
  for (int r = 0; r + 1 < h; ++r) {
    for (int c = 0; c + 1 < w; ++c) {
      for (int skip = 0; skip < 4; ++skip) {
        int tile = 0, halo = 0;
        for (int k = 0; k < 4; ++k) {
          if (k != skip) {
            int i = r + k / 2, j = c + k % 2;
            tile |= 1 << (i * w + j);
            for (int y = 0; y < h; ++y) {
              for (int x = 0; x < w; ++x) {
                if (std::max(abs(i - y), abs(j - x)) <= 1) {
                  halo |= 1 << (y * w + x);
                }
              }
            }
          }
        }
        tiles.push_back({tile, halo});
      }
    }
  }
  std::vector<bool> valid(1 << (h * w));
  auto visit = [&](auto &&self, int from, int used, int forbidden) -> void {
    valid[used] = true;
    for (int k = from; k < int(tiles.size()); ++k) {
      auto [m, halo] = tiles[k];
      if (!(m & forbidden)) {
        self(self, k + 1, used | m, forbidden | halo);
      }
    }
  };
  visit(visit, 0, 0, 0);
  for (int mask = 0; mask < (1 << (h * w)); ++mask) {
    Bits g(h, std::string(w, '0'));
    for (int j = 0; j < h * w; ++j) {
      if (mask >> j & 1) {
        g[j / w][j % w] = '1';
      }
    }
    auto out = separated_l_trominoes(g);
    check(out.has_value() == valid[mask]);
    if (out) {
      int seen = 0;
      for (auto tile : *out) {
        int code = 0;
        for (auto [r, c] : tile) {
          code |= 1 << (r * w + c);
        }
        check(std::any_of(tiles.begin(), tiles.end(), [&](auto t) { return t.first == code; }) &&
              !(seen & code));
        seen |= code;
      }
      check(seen == mask);
    }
  }
}
void random_boards(std::mt19937 &rng) {
  auto ri = [&](int k) { return static_cast<int>(rng() % k); };
  for (int rep = 0; rep < 1300; ++rep) {
    int h = 1 + ri(4), w = 1 + ri(4), n = h * w;
    auto neighbor = [&](int i, int j) { return abs(i / w - j / w) + abs(i % w - j % w) == 1; };
    Matrix a(h, std::vector<std::int32_t>(w)), open = a;
    Bits danger(h, std::string(w, '0')), g = danger;
    for (int v = 0; v < n; ++v) {
      a[v / w][v % w] = ri(5);
      open[v / w][v % w] = ri(12);
      g[v / w][v % w] = ri(2) ? '1' : '0';
      if (ri(4) == 0) {
        danger[v / w][v % w] = '1';
      }
    }
    int base = ri(n);
    danger[base / w][base % w] = '1';
    open[0][0] = 0;
    std::vector<int> now(n);
    now[0] = 1;
    std::optional<std::int64_t> earliest;
    for (int t = 0; t <= 30; ++t) {
      if (now[n - 1]) {
        earliest = t;
        break;
      }
      std::vector<int> next(n);
      for (int u = 0; u < n; ++u) {
        if (now[u]) {
          for (int v = 0; v < n; ++v) {
            if (neighbor(u, v) && open[v / w][v % w] <= t + 1) {
              next[v] = 1;
            }
          }
        }
      }
      now = std::move(next);
    }
    check(forced_opening_times_walk(open) == earliest);
    std::vector<int> distance(n, n);
    for (int v = 0; v < n; ++v) {
      for (int u = 0; u < n; ++u) {
        if (danger[u / w][u % w] == '1') {
          distance[v] = std::min(distance[v], abs(u / w - v / w) + abs(u % w - v % w));
        }
      }
    }
    auto route = max_clearance_grid_route(danger);
    int best = -1, length = 0;
    for (int d = 0; d <= distance[0]; ++d) {
      std::vector<int> dist(n, 999);
      dist[0] = 0;
      for (int it = 0; it < n; ++it) {
        for (int u = 0; u < n; ++u) {
          for (int v = 0; v < n; ++v) {
            if (neighbor(u, v) && distance[v] >= d) {
              dist[v] = std::min(dist[v], dist[u] + 1);
            }
          }
        }
      }
      if (dist.back() < 999) {
        best = d;
        length = dist.back();
      }
    }
    check(route.clearance == best && int(route.path.size()) == 1 + length &&
          route.path.front() == Cell{0, 0} && route.path.back() == Cell{h - 1, w - 1});
    int prev = -1;
    for (auto [r, c] : route.path) {
      int v = r * w + c;
      check(r >= 0 && r < h && c >= 0 && c < w && distance[v] >= best &&
            (prev < 0 || neighbor(v, prev)));
      prev = v;
    }
    std::vector<Cell> changes;
    for (int j = 0; j < 16; ++j) {
      int v = ri(n);
      changes.push_back({v / w, v % w});
    }
    auto holes = column_major_star_packing(g, changes);
    std::vector<int> expected;
    for (auto [r, c] : changes) {
      g[r][c] = g[r][c] == '1' ? '0' : '1';
      std::string flat;
      for (int x = 0; x < w; ++x) {
        for (int y = 0; y < h; ++y) {
          flat += g[y][x];
        }
      }
      auto packed = flat;
      std::sort(packed.rbegin(), packed.rend());
      int swaps = 0;
      for (int i = 0; i < n; ++i) {
        if (flat[i] == packed[i]) {
          continue;
        }
        int j = i + 1;
        while (j < n && (flat[j] == packed[j] || flat[j] != packed[i])) {
          ++j;
        }
        check(j < n);
        std::swap(flat[i], flat[j]);
        ++swaps;
      }
      expected.push_back(swaps);
    }
    check(holes == expected);
    int start = ri(n);
    a[start / w][start % w] = 0;
    auto hunt = growing_fish_hunt(a, {start / w, start % w});
    std::vector<Cell> meals;
    int size = 2, ate = 0;
    long long time = 0;
    for (;;) {
      Matrix dd(n, std::vector<std::int32_t>(n, 999));
      for (int u = 0; u < n; ++u) {
        dd[u][u] = 0;
        for (int v = 0; v < n; ++v) {
          if (neighbor(u, v) && a[u / w][u % w] <= size && a[v / w][v % w] <= size) {
            dd[u][v] = 1;
          }
        }
      }
      for (int p = 0; p < n; ++p) {
        for (int u = 0; u < n; ++u) {
          for (int v = 0; v < n; ++v) {
            dd[u][v] = std::min(dd[u][v], dd[u][p] + dd[p][v]);
          }
        }
      }
      std::pair<int, int> choice{999, -1};
      for (int v = 0; v < n; ++v) {
        if (a[v / w][v % w] > 0 && a[v / w][v % w] < size) {
          choice = std::min(choice, std::pair{dd[start][v], v});
        }
      }
      auto [dt, u] = choice;
      if (dt == 999) {
        break;
      }
      time += dt;
      start = u;
      meals.push_back({u / w, u % w});
      a[u / w][u % w] = 0;
      if (++ate == size) {
        ++size;
        ate = 0;
      }
    }
    check(hunt.size == size && hunt.time == time && hunt.meals == meals);
    std::vector<LakeFish> fish;
    for (int v = 0; v < n; ++v) {
      if (ri(3) == 0) {
        fish.push_back({{v / w, v % w}, ri(4), static_cast<unsigned>(ri(19)), v + 1});
      }
    }
    auto score = reflecting_lake_harvest(h, w, fish);
    int result = 0;
    for (int j = 0; j < w; ++j) {
      int hook = -1;
      for (int k = 0; k < int(fish.size()); ++k) {
        if (fish[k].position.c == j && (hook < 0 || fish[k].position.r < fish[hook].position.r)) {
          hook = k;
        }
      }
      if (hook >= 0) {
        result += fish[hook].size;
        fish.erase(fish.begin() + hook);
      }
      std::map<Pt, LakeFish> survivors;
      for (auto f : fish) {
        for (std::uint64_t s = 0; s < f.speed; ++s) {
          auto [r, c] = f.position;
          int d = f.direction;
          auto outside = [&](int q) {
            return r + dy[q] < 0 || r + dy[q] >= h || c + dx[q] < 0 || c + dx[q] >= w;
          };
          if (outside(d)) {
            d = (d + 2) % 4;
          }
          if (!outside(d)) {
            f.position = {r + dy[d], c + dx[d]};
          }
          f.direction = d;
        }
        Pt p{f.position.r, f.position.c};
        if (!survivors.contains(p) || survivors[p].size < f.size) {
          survivors[p] = f;
        }
      }
      fish.clear();
      for (auto [p, f] : survivors) {
        (void)p;
        fish.push_back(f);
      }
    }
    check(result == score);
    std::vector<DragonStroke> curves;
    Poly dots;
    for (int z = ri(5); z > 0; --z) {
      Cell s{ri(5) - 2, ri(5) - 2};
      int d = ri(4), steps = ri(5);
      curves.push_back({s, d, steps});
      Pt p0{s.r, s.c}, p1{s.r - dx[d], s.c - dy[d]}; // right, up, left, down
      std::vector<Pt> stroke{p0, p1};
      for (int step = 0; step < steps; ++step) {
        auto [y, x] = stroke.back();
        int len = static_cast<int>(stroke.size());
        for (int b = len - 2; b >= 0; --b) {
          auto [yr, xc] = stroke[b];
          stroke.push_back({y + xc - x, x - yr + y});
        }
      }
      dots.insert(stroke.begin(), stroke.end());
    }
    std::size_t sq = 0;
    for (int y = -16; y <= 16; ++y) {
      for (int x = -16; x <= 16; ++x) {
        if (dots.contains({y, x}) && dots.contains({y + 1, x}) && dots.contains({y, x + 1}) &&
            dots.contains({y + 1, x + 1})) {
          ++sq;
        }
      }
    }
    check(dragon_curve_unit_squares(curves) == sq);
  }
}
} // namespace
int main() {
  std::mt19937 rng(5153817);
  cube();
  ttt(rng);
  apartments();
  trominoes();
  random_boards(rng);
  std::cout << checks << " checks\n";
}
