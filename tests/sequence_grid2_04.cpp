#include "../daily/algorithm/FiniteLifeGeneration.hpp"
#include "../daily/algorithm/RotateSettlingBox.hpp"
#include "../daily/algorithm/CopyingBoardDie.hpp"
#include "../daily/algorithm/LeftTurningFloorCleaner.hpp"
#include "../daily/algorithm/RunwayRampLines.hpp"
#include "../daily/algorithm/GrowingAppleSnake.hpp"
#include "../daily/algorithm/FrequencySortedBoardSteps.hpp"
#include "../daily/algorithm/OpposedChuteBallExits.hpp"
#include "../daily/algorithm/SlashFenceRegions.hpp"
#include "../daily/algorithm/LegalHexPosition.hpp"
#include <array>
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
constexpr std::array<int, 4> dy = {-1, 0, 1, 0}, dx = {0, 1, 0, -1};
bool ramp(const std::vector<int32_t> &a, int l) {
  int n = static_cast<int>(a.size());
  std::vector<bool> used(n);
  for (int i = 1; i < n; ++i) {
    if (a[i - 1] != a[i]) {
      std::int64_t d = std::int64_t(a[i]) - a[i - 1];
      if (d != 1 && d != -1) {
        return false;
      }
      for (int k = 0; k < l; ++k) {
        int j = d > 0 ? i - 1 - k : i + k;
        if (j < 0 || j >= n || a[j] != std::min(a[i], a[i - 1]) || used[j]) {
          return false;
        }
        used[j] = true;
      }
    }
  }
  return true;
}
Matrix transpose(const Matrix &a) {
  if (a.empty() || a[0].empty()) {
    return {};
  }
  Matrix b(a[0].size(), std::vector<std::int32_t>(a.size()));
  for (std::size_t i = 0; i < a.size(); ++i) {
    for (std::size_t j = 0; j < a[0].size(); ++j) {
      b[j][i] = a[i][j];
    }
  }
  return b;
}
Matrix freq(Matrix in) {
  if (in.empty() || in[0].empty()) {
    return {};
  }
  bool rotate = in.size() < in[0].size();
  if (rotate) {
    in = transpose(in);
  }
  Matrix out;
  std::size_t w = 0;
  for (auto &row : in) {
    std::set<std::int32_t> remain(row.begin(), row.end());
    remain.erase(0);
    std::vector<std::int32_t> s;
    while (!remain.empty() && s.size() < 100) {
      auto pick = remain.begin();
      for (auto it = remain.begin(); it != remain.end(); ++it) {
        if (std::count(row.begin(), row.end(), *it) < std::count(row.begin(), row.end(), *pick)) {
          pick = it;
        }
      }
      s.push_back(*pick);
      s.push_back(static_cast<std::int32_t>(std::count(row.begin(), row.end(), *pick)));
      remain.erase(pick);
    }
    w = std::max(w, s.size());
    out.push_back(s);
  }
  for (auto &row : out) {
    row.resize(w, 0);
  }
  if (w == 0) {
    return {};
  }
  return rotate ? transpose(out) : out;
}
int raster(const Bits &a) {
  int h = static_cast<int>(a.size()), w = static_cast<int>(a[0].size());
  Bits b(3 * h, std::string(3 * w, '.'));
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[r][c] != ' ') {
        for (int k = 0; k < 3; ++k) {
          b[3 * r + k][3 * c + (a[r][c] == '/' ? 2 - k : k)] = '#';
        }
      }
    }
  }
  int count = 0;
  for (int r = 0; r < 3 * h; ++r) {
    for (int c = 0; c < 3 * w; ++c) {
      if (b[r][c] == '.') {
        ++count;
        std::vector<Cell> stack = {{r, c}};
        b[r][c] = '#';
        while (!stack.empty()) {
          auto p = stack.back();
          stack.pop_back();
          for (int d = 0; d < 4; ++d) {
            int i = p.r + dy[d], j = p.c + dx[d];
            if (i >= 0 && i < 3 * h && j >= 0 && j < 3 * w && b[i][j] == '.') {
              b[i][j] = '#';
              stack.push_back({i, j});
            }
          }
        }
      }
    }
  }
  return count;
}
// Forward play over the entire game tree. Stop as soon as a side connects.
void hex_history(int n) {
  int cells = n * n, total = 1;
  for (int i = 0; i < cells; ++i) {
    total *= 3;
  }
  std::vector<HexPosition> legal(total, HexPosition::invalid);
  auto encode = [&](const Bits &g) {
    int x = 0;
    for (auto &row : g) {
      for (char s : row) {
        x = 3 * x + (s == 'X' ? 1 : s == 'O' ? 2 : 0);
      }
    }
    return x;
  };
  auto edge = [&](int i, int j) {
    int r = i / n - j / n, c = i % n - j % n;
    return std::max({std::abs(r), std::abs(c), std::abs(r + c)}) == 1;
  };
  Bits g(n, std::string(n, '.'));
  auto visit = [&](auto &&self, char to_move) -> void {
    int id = encode(g);
    if (legal[id] != HexPosition::invalid) {
      return;
    }
    char side = to_move == 'X' ? 'O' : 'X';
    int mask = 0;
    for (int i = 0; i < cells; ++i) {
      if (g[i / n][i % n] == side && (side == 'X' ? i / n == 0 : i % n == 0)) {
        mask |= 1 << i;
      }
    }
    for (int t = 0; t < cells; ++t) {
      for (int i = 0; i < cells; ++i) {
        if (mask >> i & 1) {
          for (int j = 0; j < cells; ++j) {
            if (g[j / n][j % n] == side && edge(i, j)) {
              mask |= 1 << j;
            }
          }
        }
      }
    }
    for (int j = 0; j < cells; ++j) {
      if ((mask >> j & 1) && (side == 'X' ? j / n == n - 1 : j % n == n - 1)) {
        legal[id] = side == 'X' ? HexPosition::x_wins : HexPosition::o_wins;
        return;
      }
    }
    legal[id] = HexPosition::ongoing;
    for (int j = 0; j < cells; ++j) {
      if (g[j / n][j % n] == '.') {
        g[j / n][j % n] = to_move;
        self(self, side);
        g[j / n][j % n] = '.';
      }
    }
  };
  visit(visit, 'X');
  for (int id = 0; id < total; ++id) {
    int x = id;
    for (int j = cells - 1; j >= 0; --j) {
      g[j / n][j % n] = ".XO"[x % 3];
      x /= 3;
    }
    ck(legal_hex_position(g) == legal[id]);
  }
}
void test() {
  std::mt19937 rng(284062);
  auto ri = [&](int x) { return static_cast<int>(rng() % x); };
  for (int rep = 0; rep < 1600; ++rep) {
    int h = 1 + ri(4), w = 1 + ri(4);
    auto inside = [&](int i, int j) { return i >= 0 && i < h && j >= 0 && j < w; };
    Bits g(h, std::string(w, '0')), box = g, sl = g, floor = g, apples = g;
    Matrix heights(h, std::vector<std::int32_t>(w)), slopes = heights;
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        g[i][j] = "01"[ri(2)];
        box[i][j] = ".*#"[ri(3)];
        sl[i][j] = " /\\"[ri(3)];
        floor[i][j] = ri(3) ? '.' : '#';
        apples[i][j] = ri(3) ? '.' : 'a';
        heights[i][j] = ri(4);
        slopes[i][j] = ri(2) ? 1 : -1;
      }
    }
    Bits life = g;
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        int count = 0;
        for (int r = 0; r < h; ++r) {
          for (int c = 0; c < w; ++c) {
            if ((r != i || c != j) && std::max(std::abs(r - i), std::abs(c - j)) == 1 &&
                g[r][c] == '1') {
              ++count;
            }
          }
        }
        life[i][j] = count == 3 || (count == 2 && g[i][j] == '1') ? '1' : '0';
      }
    }
    ck(finite_life_generation(g) == life);
    Bits fall(w, std::string(h, '.'));
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        fall[j][h - 1 - i] = box[i][j];
      }
    }
    for (int t = 0; t < w; ++t) {
      for (int i = w - 1; i > 0; --i) {
        for (int j = 0; j < h; ++j) {
          if (fall[i][j] == '.' && fall[i - 1][j] == '#') {
            std::swap(fall[i][j], fall[i - 1][j]);
          }
        }
      }
    }
    ck(rotate_settling_box(box) == fall);
    ck(slash_fence_regions(sl) == raster(sl));
    int l = 1 + ri(5);
    auto ramp_answer = runway_ramp_lines(heights, l);
    std::pair<std::vector<int>, std::vector<int>> refs;
    for (int i = 0; i < h; ++i) {
      if (ramp(heights[i], l)) {
        refs.first.push_back(i);
      }
    }
    auto tr = transpose(heights);
    for (int j = 0; j < w; ++j) {
      if (ramp(tr[j], l)) {
        refs.second.push_back(j);
      }
    }
    ck(ramp_answer == refs);
    auto exits = opposed_chute_ball_exits(slopes);
    for (int start = 0; start < w; ++start) {
      int c = start;
      for (int r = 0; r < h; ++r) {
        int d = slopes[r][c];
        c += d;
        if (c < 0 || c >= w || slopes[r][c] != d) {
          c = -1;
          break;
        }
      }
      ck(exits[start] == c);
    }
    Cell start{ri(h), ri(w)};
    floor[start.r][start.c] = '.';
    int d = ri(4);
    auto cleaned = left_turning_floor_cleaner(floor, start, d);
    auto p = start;
    int count = 0, turns = 0;
    for (;;) {
      if (floor[p.r][p.c] == '.') {
        floor[p.r][p.c] = 'o';
        ++count;
      }
      if (turns < 4) {
        d = (d + 3) % 4;
        int i = p.r + dy[d], j = p.c + dx[d];
        ++turns;
        if (inside(i, j) && floor[i][j] == '.') {
          p = {i, j};
          turns = 0;
        }
      } else {
        int i = p.r - dy[d], j = p.c - dx[d];
        if (!inside(i, j) || floor[i][j] == '#') {
          break;
        }
        p = {i, j};
        turns = 0;
      }
    }
    ck(cleaned.board == floor && cleaned.cleaned == count && cleaned.position == p &&
       cleaned.direction == d);
    std::array<std::int32_t, 6> init = {10, 11, 12, 13, 14, 15};
    std::string commands;
    for (int i = 0; i < 20; ++i) {
      commands += "URDL"[ri(4)];
    }
    auto die = copying_board_die(heights, start, commands, init);
    Matrix board = heights;
    p = start;
    std::array<std::array<int, 3>, 6> normal = {
        {{0, 0, 1}, {0, 0, -1}, {0, -1, 0}, {0, 1, 0}, {-1, 0, 0}, {1, 0, 0}}};
    const auto slots = normal;
    std::vector<std::int32_t> top;
    for (char ch : commands) {
      int dir = static_cast<int>(std::string("URDL").find(ch));
      int i = p.r + dy[dir], j = p.c + dx[dir];
      if (!inside(i, j)) {
        continue;
      }
      p = {i, j};
      for (auto &xyz : normal) {
        auto [x, y, z] = xyz;
        switch (ch) {
        case 'R':
          xyz = {z, y, -x};
          break;
        case 'L':
          xyz = {-z, y, x};
          break;
        case 'U':
          xyz = {x, -z, y};
          break;
        default:
          xyz = {x, z, -y};
        }
      }
      for (int v = 0; v < 6; ++v) {
        if (normal[v][2] == 1) {
          top.push_back(init[v]);
        }
        if (normal[v][2] == -1) {
          if (board[i][j]) {
            init[v] = board[i][j];
            board[i][j] = 0;
          } else {
            board[i][j] = init[v];
          }
        }
      }
    }
    ck(die.tops == top && die.position == p && die.board == board);
    for (int v = 0; v < 6; ++v) {
      int q = static_cast<int>(std::find(slots.begin(), slots.end(), normal[v]) - slots.begin());
      ck(die.faces[q] == init[v]);
    }
    apples[0][0] = '.';
    std::vector<std::pair<std::int64_t, char>> plan;
    for (int t = 1; t < 16; ++t) {
      if (ri(2)) {
        plan.push_back({t, ri(2) ? 'L' : 'R'});
      }
    }
    auto crash = growing_apple_snake(apples, plan);
    std::vector<Cell> body = {{0, 0}};
    int tick = 1, dir = 1;
    for (;; ++tick) {
      auto q = body.front();
      q.r += dy[dir];
      q.c += dx[dir];
      if (!inside(q.r, q.c) || std::find(body.begin(), body.end(), q) != body.end()) {
        break;
      }
      if (apples[q.r][q.c] == '.') {
        body.pop_back();
      } else {
        apples[q.r][q.c] = '.';
      }
      body.insert(body.begin(), q);
      for (auto [t, turn] : plan) {
        if (t == tick) {
          dir = (dir + (turn == 'R' ? 1 : 3)) % 4;
        }
      }
    }
    ck(crash == tick);
    Cell goal{ri(5), ri(5)};
    int wanted = ri(6), bound = ri(5);
    std::optional<int> answer;
    auto cur = heights;
    for (int t = 0; t <= bound; ++t) {
      if (goal.r < static_cast<int>(cur.size()) && goal.c < static_cast<int>(cur[goal.r].size()) &&
          cur[goal.r][goal.c] == wanted) {
        answer = t;
        break;
      }
      cur = freq(cur);
    }
    ck(frequency_sorted_board_steps(heights, goal, wanted, bound) == answer);
  }
  for (int n = 1; n <= 3; ++n) {
    hex_history(n);
  }
}
} // namespace
int main() {
  test();
  std::cout << checks << " checks\n";
}
