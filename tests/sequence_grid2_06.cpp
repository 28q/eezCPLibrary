#include "../daily/algorithm/DiagonalRectangleSuccessor.hpp"
#include "../daily/algorithm/SelectiveExitBarriers.hpp"
#include "../daily/algorithm/RetainKInlandLakes.hpp"
#include "../daily/algorithm/RowColumnOrPreimage.hpp"
#include "../daily/algorithm/PrefixEntryBallPushes.hpp"
#include "../daily/algorithm/ColumnMinimumRowAssignment.hpp"
#include "../daily/algorithm/RoomSwitchIllumination.hpp"
#include "../daily/algorithm/ClippedSpiralWalk.hpp"
#include "../daily/algorithm/ExteriorCheeseMelting.hpp"
#include "../daily/algorithm/OrbitingRainClouds.hpp"
#include "../daily/algorithm/SparseBlockedSquareEscape.hpp"
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int checks = 0;
void ck(bool ok) {
  ++checks;
  if (!ok) {
    std::cerr << "failed at check " << checks << '\n';
    std::abort();
  }
}
bool adjacent(int a, int b, int w) {
  return std::abs(a / w - b / w) + std::abs(a % w - b % w) == 1;
}
bool valid_maze(const Bits &g) {
  int h = int(g.size()), w = int(g[0].size()), n = h * w;
  std::vector<char> seen(n);
  seen.back() = g.back().back() != '#';
  for (int it = 0; it < n; ++it) {
    for (int j = 0; j < n; ++j) {
      if (g[j / w][j % w] != '#') {
        for (int i = 0; i < n; ++i) {
          if (seen[i] && adjacent(i, j, w)) {
            seen[j] = 1;
          }
        }
      }
    }
  }
  for (int v = 0; v < n; ++v) {
    if ((g[v / w][v % w] == 'B' && seen[v]) || (g[v / w][v % w] == 'G' && !seen[v])) {
      return false;
    }
  }
  return true;
}
void selective() {
  for (int state = 0; state < 4096; ++state) {
    int code = state;
    Bits g(2, std::string(3, '.'));
    std::vector<int> free;
    for (int i = 0; i < 6; ++i) {
      g[i / 3][i % 3] = ".#BG"[code % 4];
      code /= 4;
      if (g[i / 3][i % 3] == '.') {
        free.push_back(i);
      }
    }
    bool possible = false;
    for (int mask = 0; mask < (1 << int(free.size())); ++mask) {
      auto a = g;
      for (int j = 0; j < int(free.size()); ++j) {
        if (mask >> j & 1) {
          a[free[j] / 3][free[j] % 3] = '#';
        }
      }
      if (valid_maze(a)) {
        possible = true;
        break;
      }
    }
    auto out = selective_exit_barriers(g);
    ck(bool(out) == possible);
    if (out) {
      ck(valid_maze(*out));
      for (int v = 0; v < 6; ++v) {
        ck(g[v / 3][v % 3] == (*out)[v / 3][v % 3] ||
           (g[v / 3][v % 3] == '.' && (*out)[v / 3][v % 3] == '#'));
      }
    }
  }
}
void constructions() {
  constexpr int n = 9, side = 3;
  std::vector<int> largest(512, -1);
  std::vector<bool> reachable(512);
  reachable[0] = true;
  auto push = [&](int mask, bool row, int index) {
    for (int j = 0; j < 3; ++j) {
      int v = row ? 3 * index + j : 3 * j + index;
      if (!(mask >> v & 1)) {
        return mask | (1 << v);
      }
    }
    return mask;
  };
  for (int m = 0; m < 512; ++m) {
    int target = 0;
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        if ((m >> j & 1) && (j / side == i / side || j % side == i % side)) {
          target |= 1 << i;
        }
      }
    }
    if (largest[target] < 0) {
      largest[target] = 0;
    }
    largest[target] |= m;
    if (reachable[m]) {
      for (int r = 0; r < side; ++r) {
        for (bool row : {true, false}) {
          reachable[push(m, row, r)] = true;
        }
      }
    }
  }
  for (int m = 0; m < 512; ++m) {
    Bits g(3, std::string(3, '0'));
    for (int i = 0; i < n; ++i) {
      if (m >> i & 1) {
        g[i / 3][i % 3] = '1';
      }
    }
    auto pre = row_column_or_preimage(g);
    ck(bool(pre) == (largest[m] >= 0));
    if (pre) {
      int v = 0;
      for (int i = 0; i < n; ++i) {
        if ((*pre)[i / 3][i % 3] == '1') {
          v |= 1 << i;
        }
      }
      ck(v == largest[m]);
    }
    auto plan = prefix_entry_ball_pushes(g);
    ck(bool(plan) == reachable[m]);
    if (plan) {
      int v = 0;
      for (auto [row, i] : *plan) {
        ck(i >= 0 && i < 3);
        int next = push(v, row, i);
        ck(next != v);
        v = next;
      }
      ck(v == m);
    }
  }
}
void spirals() {
  for (int h = 1; h <= 8; ++h) {
    for (int w = 1; w <= 9; ++w) {
      for (int sr = 0; sr < h; ++sr) {
        for (int sc = 0; sc < w; ++sc) {
          std::vector<Cell> want{{sr, sc}};
          int r = sr, c = sc;
          constexpr int dr[] = {0, 1, 0, -1}, dc[] = {1, 0, -1, 0};
          for (int t = 0; int(want.size()) < h * w; ++t) {
            for (int k = 0; k < t / 2 + 1; ++k) {
              r += dr[t % 4];
              c += dc[t % 4];
              if (r >= 0 && r < h && c >= 0 && c < w) {
                want.push_back({r, c});
              }
            }
          }
          ck(clipped_spiral_walk(h, w, {sr, sc}) == want);
        }
      }
    }
  }
  auto huge = clipped_spiral_walk(1, 100000, {0, 0});
  ck(huge.size() == 100000 && huge.back().c == 99999);
}
std::vector<char> flood(const Bits &open, int s) {
  int h = int(open.size()), w = int(open[0].size()), n = h * w;
  std::vector<char> seen(n);
  if (open[s / w][s % w] != '1') {
    return seen;
  }
  seen[s] = true;
  for (int it = 0; it < n; ++it) {
    for (int i = 0; i < n; ++i) {
      if (seen[i]) {
        for (int j = 0; j < n; ++j) {
          if (open[j / w][j % w] == '1' && adjacent(i, j, w)) {
            seen[j] = true;
          }
        }
      }
    }
  }
  return seen;
}
void test() {
  selective();
  constructions();
  spirals();
  std::mt19937 rng(91484623);
  auto ri = [&](int n) { return static_cast<int>(rng() % n); };
  for (int rep = 0; rep < 850; ++rep) {
    int h = 1 + ri(4), w = 1 + ri(4), n = h * w;
    Bits coast(h, std::string(w, '*')), water(h, std::string(w, '0'));
    for (int i = 0; i < n; ++i) {
      if (ri(2)) {
        coast[i / w][i % w] = '.';
        water[i / w][i % w] = '1';
      }
    }
    std::vector<int> lakes;
    int left = 0;
    for (int i = 0; i < n; ++i) {
      if (water[i / w][i % w] == '1' && !(left >> i & 1)) {
        auto seen = flood(water, i);
        int mask = 0;
        bool touches = false;
        for (int j = 0; j < n; ++j) {
          if (seen[j]) {
            mask |= 1 << j;
            if (j / w == 0 || j / w == h - 1 || j % w == 0 || j % w == w - 1) {
              touches = true;
            }
          }
        }
        left |= mask;
        if (!touches) {
          lakes.push_back(mask);
        }
      }
    }
    for (int k = 0; k <= int(lakes.size()) + 1; ++k) {
      int best = 100;
      std::vector<int> acceptable;
      for (int mask = 0; mask < (1 << int(lakes.size())); ++mask) {
        if (int(lakes.size()) - std::popcount(unsigned(mask)) == k) {
          int fill = 0;
          for (int j = 0; j < int(lakes.size()); ++j) {
            if (mask >> j & 1) {
              fill |= lakes[j];
            }
          }
          int num = std::popcount(unsigned(fill));
          if (num < best) {
            best = num;
            acceptable.clear();
          }
          if (num == best) {
            acceptable.push_back(fill);
          }
        }
      }
      auto out = retain_k_inland_lakes(coast, k);
      ck(bool(out) == (best < 100));
      if (out) {
        int changed = 0;
        for (int i = 0; i < n; ++i) {
          if (out->board[i / w][i % w] != coast[i / w][i % w]) {
            changed |= 1 << i;
          }
        }
        ck(std::find(acceptable.begin(), acceptable.end(), changed) != acceptable.end() &&
           out->filled == best);
      }
    }
    std::vector<std::pair<Cell, Cell>> wires;
    int sn = ri(20);
    while (sn--) {
      int u = ri(n), v = ri(n);
      wires.push_back({{u / w, u % w}, {v / w, v % w}});
    }
    Bits lamps(h, std::string(w, '0'));
    lamps[0][0] = '1';
    for (int turn = 0; turn < n; ++turn) {
      auto can = flood(lamps, 0);
      for (auto [a, b] : wires) {
        if (can[a.r * w + a.c]) {
          lamps[b.r][b.c] = '1';
        }
      }
    }
    auto switched = room_switch_illumination(h, w, wires);
    ck(lamps == switched.lit);
    auto vis = flood(lamps, 0);
    for (int i = 0; i < n; ++i) {
      ck((switched.visited[i / w][i % w] == '1') == bool(vis[i]));
    }
    int l = 1 + ri(6);
    Bits blocks(l, std::string(l, '1'));
    std::vector<Cell> blocked;
    for (int i = 0; i < l * l; ++i) {
      if (ri(3) == 0) {
        blocks[i / l][i % l] = '0';
        blocked.push_back({i / l, i % l});
      }
    }
    int s = ri(l * l), t = ri(l * l);
    ck(sparse_blocked_square_escape(l, blocked, {s / l, s % l}, {t / l, t % l}) ==
       bool(flood(blocks, s)[t]));
    auto times = exterior_cheese_melting(water);
    auto g = water;
    Matrix expect(h, std::vector<std::int32_t>(w));
    int clock = 0;
    while (true) {
      ++clock;
      Bits air(h + 2, std::string(w + 2, '1'));
      for (int i = 0; i < n; ++i) {
        if (g[i / w][i % w] == '1') {
          air[1 + i / w][1 + i % w] = '0';
        }
      }
      auto reached = flood(air, 0);
      bool changed = false;
      for (int i = 0; i < n; ++i) {
        if (g[i / w][i % w] == '1') {
          int p = (1 + i / w) * (w + 2) + i % w + 1;
          int contact = reached[p + 1] + reached[p - 1] + reached[p + w + 2] + reached[p - w - 2];
          if (contact >= 2) {
            expect[i / w][i % w] = clock;
            g[i / w][i % w] = '0';
            changed = true;
          }
        }
      }
      if (!changed) {
        break;
      }
    }
    ck(times == expect);
    Matrix start(h, std::vector<int32_t>(w));
    std::vector<std::vector<std::int64_t>> quantity(h, std::vector<std::int64_t>(w));
    std::set<std::pair<int, int>> clouds;
    std::vector<Cell> initial;
    for (int i = 0; i < n; ++i) {
      quantity[i / w][i % w] = start[i / w][i % w] = ri(4);
      if (ri(3) == 0) {
        clouds.insert({i / w, i % w});
        initial.push_back({i / w, i % w});
      }
    }
    std::vector<std::pair<std::int64_t, std::int64_t>> moves;
    for (int j = ri(6); j > 0; --j) {
      moves.push_back({ri(15) - 7, ri(15) - 7});
    }
    auto cloud_result = orbiting_rain_clouds(start, initial, moves);
    for (auto [dy, dx] : moves) {
      std::set<std::pair<int, int>> landing;
      for (auto [r, c] : clouds) {
        int y = int((r + dy + 8 * h) % h), x = int((c + dx + 8 * w) % w);
        landing.insert({y, x});
        ++quantity[y][x];
      }
      auto rain = quantity;
      for (auto [r, c] : landing) {
        for (int i = 0; i < h; ++i) {
          for (int j = 0; j < w; ++j) {
            if (abs(r - i) == 1 && abs(c - j) == 1 && rain[i][j] > 0) {
              ++quantity[r][c];
            }
          }
        }
      }
      clouds.clear();
      for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
          if (!landing.contains({i, j}) && quantity[i][j] >= 2) {
            quantity[i][j] -= 2;
            clouds.insert({i, j});
          }
        }
      }
    }
    std::set<std::pair<int, int>> actual;
    for (auto [r, c] : cloud_result.clouds) {
      actual.insert({r, c});
    }
    ck(quantity == cloud_result.water && actual == clouds);
    int hh = 1 + ri(3), ww = 1 + ri(3);
    Matrix a(hh, std::vector<std::int32_t>(ww));
    for (auto &row : a) {
      for (auto &x : row) {
        x = ri(16) - 8;
      }
    }
    auto assigned = column_minimum_row_assignment(a);
    auto b = a;
    int optimum = 999;
    auto visit = [&](auto &&self, int r) -> void {
      if (r == hh) {
        int sum = 0;
        for (int j = 0; j < ww; ++j) {
          int low = 100;
          for (int i = 0; i < hh; ++i) {
            low = std::min(low, b[i][j]);
          }
          sum += low;
        }
        optimum = std::min(optimum, sum);
        return;
      }
      std::sort(b[r].begin(), b[r].end());
      do {
        self(self, r + 1);
      } while (std::next_permutation(b[r].begin(), b[r].end()));
    };
    visit(visit, 0);
    int sum = 0;
    for (int j = 0; j < ww; ++j) {
      int mn = 100;
      for (int i = 0; i < hh; ++i) {
        mn = std::min(mn, assigned.board[i][j]);
      }
      sum += mn;
    }
    ck(sum == optimum && assigned.minimum_sum == optimum);
    for (int i = 0; i < hh; ++i) {
      auto orig = a[i], res = assigned.board[i];
      std::sort(orig.begin(), orig.end());
      std::sort(res.begin(), res.end());
      ck(orig == res);
    }
  }
  ck(sparse_blocked_square_escape(std::numeric_limits<int>::max(), {{1, 0}, {1, 0}}, {0, 0},
                                  {2147483646, 2147483646}));
}
} // namespace
int main() {
  test();
  std::vector<std::pair<int, int>> order;
  for (int h = 1; h < 220; ++h) {
    for (int w = h + 1; w < 220; ++w) {
      order.emplace_back(h, w);
    }
  }
  std::sort(order.begin(), order.end(), [](auto a, auto b) {
    auto key = [](auto p) {
      auto [h, w] = p;
      return std::pair{h * h + w * w, h};
    };
    return key(a) < key(b);
  });
  for (std::size_t i = 0; i + 1 < order.size(); ++i) {
    auto [h, w] = order[i];
    if (w <= 140) {
      ck(diagonal_rectangle_successor(h, w) == order[i + 1]);
    }
  }

  std::cout << checks << " checks\n";
}
