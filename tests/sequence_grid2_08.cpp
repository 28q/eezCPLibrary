#include "../daily/algorithm/TranslatedMaskOverlap.hpp"
#include "../daily/algorithm/ArrowBeltFates.hpp"
#include "../daily/algorithm/GardenBoundarySections.hpp"
#include "../daily/algorithm/CornerProductTrailingZeros.hpp"
#include "../daily/algorithm/StayOrStepRewardTour.hpp"
#include "../daily/algorithm/MountableMirrorRoute.hpp"
#include "../daily/algorithm/CappedStraightStrokeRoute.hpp"
#include "../daily/algorithm/IcebergSplitYear.hpp"
#include "../daily/algorithm/BrokenMineralCave.hpp"
#include "../daily/algorithm/IceBlockFirestorm.hpp"
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int checks = 0;
void ck(bool ok) {
  ++checks;
  if (!ok) {
    std::cerr << "failed check " << checks << '\n';
    std::abort();
  }
}
constexpr int dr[] = {-1, 0, 1, 0}, dc[] = {0, 1, 0, -1};
bool near(int u, int v, int w) { return abs(u / w - v / w) + abs(u % w - v % w) == 1; }
void patterns() {
  std::mt19937 rng(362936);
  auto ri = [&](int k) { return static_cast<int>(rng() % k); };
  for (int rep = 0; rep < 950; ++rep) {
    int h = 1 + ri(4), w = 1 + ri(4), n = h * w;
    auto inside = [&](int r, int c) { return r >= 0 && r < h && c >= 0 && c < w; };
    Bits a(h, std::string(w, '0')), belt = a, garden = a, b(1 + ri(4), std::string(1 + ri(4), '0'));
    Matrix val(h, std::vector<std::int32_t>(w)), gain = val;
    for (int u = 0; u < n; ++u) {
      a[u / w][u % w] = "01"[ri(2)];
      belt[u / w][u % w] = "URDL"[ri(4)];
      garden[u / w][u % w] = "ABC"[ri(3)];
      val[u / w][u % w] = 1 + ri(125);
      gain[u / w][u % w] = ri(21) - 10;
    }
    for (auto &row : b) {
      for (auto &c : row) {
        c = "01"[ri(2)];
      }
    }
    auto mv = translated_mask_overlap(a, b);
    int best = 0;
    Cell v{0, 0};
    for (int r = -h; r <= int(b.size()); ++r) {
      for (int c = -w; c <= int(b[0].size()); ++c) {
        int hits = 0;
        for (int i = 0; i < h; ++i) {
          for (int j = 0; j < w; ++j) {
            if (a[i][j] == '1' && r + i >= 0 && r + i < int(b.size()) && c + j >= 0 &&
                c + j < int(b[0].size()) && b[r + i][c + j] == '1') {
              ++hits;
            }
          }
        }
        if (hits > best) {
          best = hits;
          v = {r, c};
        }
      }
    }
    ck(mv.overlap == best && mv.translation == v);
    auto fates = arrow_belt_fates(belt);
    for (int u = 0; u < n; ++u) {
      std::vector<int> seen(n, -1);
      int cur = u, time = 0;
      Cell anchor{};
      int period, distance;
      for (;;) {
        int r = cur / w, c = cur % w;
        if (seen[cur] >= 0) {
          anchor = {r, c};
          distance = seen[cur];
          period = time - distance;
          break;
        }
        seen[cur] = time;
        int d = int(std::string_view("URDL").find(belt[r][c]));
        int i = r + dr[d], j = c + dc[d];
        if (!inside(i, j)) {
          anchor = {r, c};
          distance = time;
          period = 0;
          break;
        }
        ++time;
        cur = i * w + j;
      }
      auto x = fates[u / w][u % w];
      ck(x.anchor == anchor && x.distance == distance && x.period == period);
    }
    auto gardens = garden_boundary_sections(garden);
    std::vector<bool> claimed(n);
    int index = 0;
    for (int u = 0; u < n; ++u) {
      if (!claimed[u]) {
        char c = garden[u / w][u % w];
        std::set<int> cells{u};
        for (int it = 0; it < n; ++it) {
          for (int j = 0; j < n; ++j) {
            if (garden[j / w][j % w] == c) {
              for (int k = 0; k < n; ++k) {
                if (cells.contains(k) && near(j, k, w)) {
                  cells.insert(j);
                }
              }
            }
          }
        }
        std::set<std::tuple<int, int, int>> edges;
        for (int p : cells) {
          claimed[p] = true;
          int i = p / w, j = p % w;
          for (int d = 0; d < 4; ++d) {
            int r = i + dr[d], y = j + dc[d];
            if (!inside(r, y) || !cells.contains(r * w + y)) {
              edges.insert({i, j, d});
            }
          }
        }
        int sides = 0;
        for (auto [i, j, d] : edges) {
          auto previous = d % 2 ? std::tuple{i - 1, j, d} : std::tuple{i, j - 1, d};
          sides += !edges.contains(previous);
        }
        ck(index < int(gardens.size()));
        auto x = gardens[index++];
        ck(x.first == Cell{u / w, u % w} && x.label == c && x.area == int(cells.size()) &&
           x.perimeter == int(edges.size()) && x.sides == sides);
      }
    }
    ck(index == int(gardens.size()));
    auto route = corner_product_trailing_zeros(val);
    auto zeros = [&](Cell a1, Cell bend, Cell b1) {
      int two = 0, five = 0;
      auto add = [&](int y, int x) {
        int k = val[y][x];
        while (k % 2 == 0) {
          ++two;
          k /= 2;
        }
        while (k % 5 == 0) {
          ++five;
          k /= 5;
        }
      };
      for (int c = std::min(a1.c, bend.c); c <= std::max(a1.c, bend.c); ++c) {
        add(bend.r, c);
      }
      for (int r = std::min(b1.r, bend.r); r <= std::max(b1.r, bend.r); ++r) {
        if (r != bend.r) {
          add(r, bend.c);
        }
      }
      return std::min(two, five);
    };
    int maximum = 0;
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        for (int y = 0; y < h; ++y) {
          for (int x = 0; x < w; ++x) {
            maximum = std::max(maximum, zeros({i, x}, {i, j}, {y, j}));
          }
        }
      }
    }
    ck(route.zeros == maximum && route.start.r == route.corner.r &&
       route.finish.c == route.corner.c &&
       zeros(route.start, route.corner, route.finish) == maximum);
    int start = ri(n), steps = ri(25);
    std::vector<int> values(n, -9999);
    values[start] = 0;
    for (int t = 0; t < steps; ++t) {
      std::vector<int> next(n, -9999);
      for (int i = 0; i < n; ++i) {
        if (values[i] > -9999) {
          for (int j = 0; j < n; ++j) {
            if (i == j || near(i, j, w)) {
              next[j] = std::max(next[j], values[i] + gain[j / w][j % w]);
            }
          }
        }
      }
      values = std::move(next);
    }
    ck(stay_or_step_reward_tour(gain, {start / w, start % w}, steps) ==
       *std::max_element(values.begin(), values.end()));
    int s = ri(n), t = ri(n), k = 1 + ri(5);
    Bits maze(h, std::string(w, '.'));
    for (auto &row : maze) {
      for (char &x : row) {
        x = "#..!"[ri(4)];
      }
    }
    maze[s / w][s % w] = maze[t / w][t % w] = '.';
    Cell ss{s / w, s % w}, tt{t / w, t % w};
    auto reflect = mountable_mirror_route(maze, ss, tt);
    const int inf = 9999;
    std::vector<int> dist(4 * n, inf);
    for (int d = 0; d < 4; ++d) {
      dist[4 * s + d] = 0;
    }
    for (int iter = 0; iter < 4 * n; ++iter) {
      for (int i = 0; i < n; ++i) {
        for (int d = 0; d < 4; ++d) {
          if (dist[4 * i + d] < inf) {
            for (int nd = 0; nd < 4; ++nd) {
              if (nd != d && (maze[i / w][i % w] != '!' || nd == (d + 2) % 4)) {
                continue;
              }
              int r = i / w + dr[nd], c = i % w + dc[nd];
              if (!inside(r, c) || maze[r][c] == '#') {
                continue;
              }
              int &di = dist[4 * (r * w + c) + nd];
              di = std::min(di, dist[4 * i + d] + (nd != d));
            }
          }
        }
      }
    }
    int minmir = *std::min_element(dist.begin() + 4 * t, dist.begin() + 4 * t + 4);
    ck(bool(reflect) == (minmir < inf));
    auto straight = [&](Cell from, Cell to) {
      if (from.r != to.r && from.c != to.c) {
        return false;
      }
      int y = (to.r > from.r) - (to.r < from.r), x = (to.c > from.c) - (to.c < from.c);
      while (from != to) {
        from.r += y;
        from.c += x;
        if (maze[from.r][from.c] == '#') {
          return false;
        }
      }
      return true;
    };
    if (reflect) {
      ck(int(reflect->size()) == minmir);
      Cell p = ss;
      for (Cell m : *reflect) {
        ck(maze[m.r][m.c] == '!' && straight(p, m));
        p = m;
      }
      ck(straight(p, tt));
    }
    for (auto &row : maze) {
      for (char &x : row) {
        if (x == '!') {
          x = '.';
        }
      }
    }
    auto stops = capped_straight_stroke_route(maze, ss, tt, k);
    std::vector<int> bestdist(n, inf);
    bestdist[s] = 0;
    std::queue<int> tasks;
    tasks.push(s);
    while (!tasks.empty()) {
      int i = tasks.front();
      tasks.pop();
      for (int d = 0; d < 4; ++d) {
        for (int l = 1; l <= k; ++l) {
          int r = i / w + dr[d] * l, c = i % w + dc[d] * l;
          if (!inside(r, c) || maze[r][c] == '#') {
            break;
          }
          int j = r * w + c;
          if (bestdist[j] == inf) {
            bestdist[j] = bestdist[i] + 1;
            tasks.push(j);
          }
        }
      }
    }
    ck(bool(stops) == (bestdist[t] < inf));
    if (stops) {
      ck(int(stops->size()) == bestdist[t] + 1 && stops->front() == ss && stops->back() == tt);
      for (std::size_t i = 1; i < stops->size(); ++i) {
        auto [y, x] = (*stops)[i];
        auto p = (*stops)[i - 1];
        ck((abs(y - p.r) + abs(x - p.c) <= k) && straight(p, {y, x}));
      }
    }
  }
}
void simulations() {
  std::mt19937 rng(251399);
  auto ri = [&](int k) { return static_cast<int>(rng() % k); };
  for (int rep = 0; rep < 900; ++rep) {
    int h = 1 + ri(5), w = 1 + ri(5), n = h * w;
    Matrix ice(h, std::vector<std::int32_t>(w));
    for (auto &row : ice) {
      for (auto &x : row) {
        x = ri(4) ? ri(11) : 0;
      }
    }
    auto actual = iceberg_split_year(ice);
    std::optional<std::int64_t> expected;
    for (int t = 0;; ++t) {
      std::vector<bool> seen(n);
      int comps = 0;
      for (int i = 0; i < n; ++i) {
        if (ice[i / w][i % w] && !seen[i]) {
          std::vector<int> group{i};
          ++comps;
          seen[i] = true;
          while (!group.empty()) {
            int u = group.back();
            group.pop_back();
            for (int j = 0; j < n; ++j) {
              if (ice[j / w][j % w] && !seen[j] && near(u, j, w)) {
                seen[j] = true;
                group.push_back(j);
              }
            }
          }
        }
      }
      if (!comps) {
        break;
      }
      if (comps > 1) {
        expected = t;
        break;
      }
      Matrix next = ice;
      for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
          if (ice[i][j]) {
            int water = 4;
            for (int p = 0; p < n; ++p) {
              if (ice[p / w][p % w] && near(p, i * w + j, w)) {
                --water;
              }
            }
            next[i][j] = std::max(0, ice[i][j] - water);
          }
        }
      }
      ice = std::move(next);
    }
    ck(actual == expected);
    Bits cave(h, std::string(w, '0'));
    for (int j = 0; j < w; ++j) {
      int height = ri(h + 1);
      for (int i = h - height; i < h; ++i) {
        cave[i][j] = '1';
      }
    }
    std::vector<int> shot;
    for (int i = ri(8); i > 0; --i) {
      shot.push_back(ri(h));
    }
    Bits board = cave;
    bool left = true, valid = true;
    for (int y : shot) {
      int x = -1;
      for (int t = 0; t < w; ++t) {
        int j = left ? t : w - 1 - t;
        if (board[y][j] == '1') {
          x = j;
          break;
        }
      }
      left = !left;
      if (x < 0) {
        continue;
      }
      board[y][x] = '0';
      std::vector<bool> seen(n);
      std::vector<std::vector<int>> floating;
      for (int u = 0; u < n; ++u) {
        if (board[u / w][u % w] == '1' && !seen[u]) {
          std::vector<int> group{u};
          seen[u] = true;
          bool floor = false;
          for (std::size_t k = 0; k < group.size(); ++k) {
            int v = group[k];
            floor |= v / w == h - 1;
            for (int j = 0; j < n; ++j) {
              if (!seen[j] && near(v, j, w) && board[j / w][j % w] == '1') {
                seen[j] = true;
                group.push_back(j);
              }
            }
          }
          if (!floor) {
            floating.push_back(group);
          }
        }
      }
      if (floating.size() > 1) {
        valid = false;
        break;
      }
      if (floating.empty()) {
        continue;
      }
      auto cells = floating[0];
      for (auto v : cells) {
        board[v / w][v % w] = '0';
      }
      for (;;) {
        bool free = true;
        for (auto u : cells) {
          if (u / w + 1 >= h || board[u / w + 1][u % w] == '1') {
            free = false;
          }
        }
        if (!free) {
          break;
        }
        for (int &u : cells) {
          u += w;
        }
      }
      for (auto v : cells) {
        board[v / w][v % w] = '1';
      }
    }
    bool rejected = false;
    try {
      auto result = broken_mineral_cave(cave, shot);
      ck(valid && board == result);
    } catch (const std::invalid_argument &) {
      rejected = true;
    }
    ck(rejected != valid);
    int power = ri(4), side = 1 << power;
    Matrix initial(side, std::vector<std::int32_t>(side));
    for (auto &row : initial) {
      for (auto &x : row) {
        x = ri(5);
      }
    }
    std::vector<int> sequence;
    for (int i = ri(5); i > 0; --i) {
      sequence.push_back(ri(power + 1));
    }
    auto form = ice_block_firestorm(initial, sequence);
    auto brute = initial;
    for (int lev : sequence) {
      int b = 1 << lev;
      for (int r = 0; r < side; r += b) {
        for (int c = 0; c < side; c += b) {
          for (int i = 0; i < b; ++i) {
            for (int j = i + 1; j < b; ++j) {
              std::swap(brute[r + i][c + j], brute[r + j][c + i]);
            }
          }
          for (int i = 0; i < b; ++i) {
            std::reverse(brute[r + i].begin() + c, brute[r + i].begin() + c + b);
          }
        }
      }
      auto old = brute;
      for (int i = 0; i < side; ++i) {
        for (int j = 0; j < side; ++j) {
          if (old[i][j] > 0) {
            int count = 0;
            for (int v = 0; v < side * side; ++v) {
              if (near(v, i * side + j, side) && old[v / side][v % side] > 0) {
                ++count;
              }
            }
            if (count < 3) {
              --brute[i][j];
            }
          }
        }
      }
    }
    std::int64_t sum = 0;
    for (auto &row : brute) {
      for (int x : row) {
        sum += x;
      }
    }
    ck(form.board == brute && form.total == sum);
    int largest = 0;
    std::vector<bool> marked(side * side);
    for (int i = 0; i < side * side; ++i) {
      if (!marked[i] && brute[i / side][i % side]) {
        std::vector<int> cells{i};
        marked[i] = true;
        for (std::size_t j = 0; j < cells.size(); ++j) {
          for (int k = 0; k < side * side; ++k) {
            if (!marked[k] && brute[k / side][k % side] && near(k, cells[j], side)) {
              marked[k] = true;
              cells.push_back(k);
            }
          }
        }
        largest = std::max(largest, int(cells.size()));
      }
    }
    ck(form.largest == largest);
  }
  ck(iceberg_split_year({{2147483647, 200000000, 2147483647}}) == 100000000);
}
} // namespace
int main() {
  patterns();
  simulations();
  std::cout << checks << " checks\n";
}
