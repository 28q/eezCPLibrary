#include "../daily/algorithm/VacantRectangleSizeInventory.hpp"
#include "../daily/algorithm/FenceClearRectangle.hpp"
#include "../daily/algorithm/BlockedRoomLampSight.hpp"
#include "../daily/algorithm/MonochromeGridCycle.hpp"
#include "../daily/algorithm/AdjacentSquareUnitEdits.hpp"
#include "../daily/algorithm/ScoredMarginCells.hpp"
#include "../daily/algorithm/ThawingSwanMeeting.hpp"
#include "../daily/algorithm/AirPurifierDustSteps.hpp"
#include "../daily/algorithm/LadderIdentityRepairs.hpp"
#include "../daily/algorithm/RotatingDiscErasure.hpp"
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
bool adjacent(int a, int b, int w) { return abs(a / w - b / w) + abs(a % w - b % w) == 1; }
void rects() {
  int h = 3, w = 4;
  for (int mask = 0; mask < (1 << (h * w)); ++mask) {
    Bits g(h, std::string(w, '0'));
    for (int i = 0; i < h * w; ++i) {
      if (mask >> i & 1) {
        g[i / w][i % w] = '1';
      }
    }
    auto sizes = vacant_rectangle_size_inventory(g);
    auto f = fence_clear_rectangle(g);
    std::vector<std::vector<std::int64_t>> brute(h, std::vector<std::int64_t>(w));
    int best = 0;
    bool chosen = false;
    for (int a = 0; a < h; ++a) {
      for (int b = a; b < h; ++b) {
        for (int c = 0; c < w; ++c) {
          for (int d = c; d < w; ++d) {
            bool all = true, rim = true;
            for (int i = a; i <= b; ++i) {
              for (int j = c; j <= d; ++j) {
                if (g[i][j] == '1') {
                  all = false;
                  if (i == a || i == b || j == c || j == d) {
                    rim = false;
                  }
                }
              }
            }
            if (all) {
              ++brute[b - a][d - c];
            }
            if (rim) {
              int area = (b - a + 1) * (d - c + 1);
              best = std::max(best, area);
              if (f && f->upper_left == Cell{a, c} && f->lower_right == Cell{b, d} &&
                  f->area == area) {
                chosen = true;
              }
            }
          }
        }
      }
    }
    ck(brute == sizes);
    ck(best == 0 ? !f : (f && chosen && f->area == best));
  }
}
void ladders() {
  int h = 3, w = 3;
  auto okrow = [&](int mask) {
    for (int y = 0; y < h; ++y) {
      int row = (mask >> (y * w)) & 7;
      if ((row << 1) & row) {
        return false;
      }
    }
    return true;
  };
  auto id = [&](int mask) {
    for (int c = 0; c <= w; ++c) {
      int pos = c;
      for (int r = 0; r < h; ++r) {
        int row = (mask >> (r * w)) & 7;
        if (pos > 0 && (row >> (pos - 1) & 1)) {
          --pos;
        } else if (pos < w && (row >> pos & 1)) {
          ++pos;
        }
      }
      if (c != pos) {
        return false;
      }
    }
    return true;
  };
  for (int m = 0; m < 512; ++m) {
    if (okrow(m)) {
      int best = 4;
      for (int full = m; full < 512; ++full) {
        if ((full & m) == m && okrow(full) && id(full)) {
          best = std::min(best, std::popcount(unsigned(full ^ m)));
        }
      }
      Bits g(h, std::string(w, '0'));
      for (int j = 0; j < h * w; ++j) {
        if (m >> j & 1) {
          g[j / w][j % w] = '1';
        }
      }
      for (int cap = 0; cap <= 3; ++cap) {
        auto ans = ladder_identity_repairs(g, cap);
        ck(bool(ans) == (best <= cap));
        if (ans) {
          int dest = m;
          for (auto [r, c] : *ans) {
            ck(!(dest >> (r * w + c) & 1));
            dest |= 1 << (r * w + c);
          }
          ck(int(ans->size()) == best && okrow(dest) && id(dest));
        }
      }
    }
  }
}
Bits shine(Bits a) {
  int h = int(a.size()), w = int(a[0].size());
  Bits on(h, std::string(w, '0'));
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      if (a[i][j] == 'L') {
        on[i][j] = '1';
        for (auto [dy, dx] :
             std::array<std::pair<int, int>, 4>{{{-1, 0}, {0, 1}, {1, 0}, {0, -1}}}) {
          for (int r = i + dy, c = j + dx; r >= 0 && r < h && c >= 0 && c < w && a[r][c] != '#';
               r += dy, c += dx) {
            on[r][c] = '1';
          }
        }
      }
    }
  }
  return on;
}
void test() {
  rects();
  ladders();
  std::mt19937 rng(20313);
  auto ri = [&](int k) { return static_cast<int>(rng() % k); };
  for (int rep = 0; rep < 850; ++rep) {
    int h = 1 + ri(3), w = 1 + ri(3), n = h * w;
    Bits a(h, std::string(w, '0')), room = a, tone = a;
    Matrix scores(h, std::vector<std::int32_t>(w)), delta = scores;
    for (int p = 0; p < n; ++p) {
      a[p / w][p % w] = "01"[ri(2)];
      room[p / w][p % w] = ".#L"[ri(3)];
      tone[p / w][p % w] = "abc"[ri(3)];
      scores[p / w][p % w] = ri(15) - 7;
      delta[p / w][p % w] = scores[p / w][p % w] + ri(5) - 2;
    }
    auto light = blocked_room_lamp_sight(room);
    auto base = shine(room);
    int best = -1;
    std::vector<Cell> cand;
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        if (room[i][j] == '.') {
          room[i][j] = 'L';
          auto v = shine(room);
          room[i][j] = '.';
          int gain = 0;
          for (int k = 0; k < n; ++k) {
            gain += v[k / w][k % w] == '1' && base[k / w][k % w] == '0';
          }
          if (gain > best) {
            cand.clear();
            best = gain;
          }
          if (gain == best) {
            cand.push_back({i, j});
          }
        }
      }
    }
    ck(light.lit == base && light.gain == std::max(0, best) &&
       (best == -1 ? !light.position
                   : (light.position &&
                      std::find(cand.begin(), cand.end(), *light.position) != cand.end())));
    auto loop = monochrome_grid_cycle(tone);
    bool has = false;
    auto path = [&](auto &&self, int first, int now, int visited, int len) -> void {
      if (has) {
        return;
      }
      for (int i = 0; i < n; ++i) {
        if (adjacent(i, now, w) && tone[i / w][i % w] == tone[first / w][first % w]) {
          if (i == first && len >= 4) {
            has = true;
            return;
          }
          if (!(visited >> i & 1)) {
            self(self, first, i, visited | (1 << i), len + 1);
          }
        }
      }
    };
    for (int i = 0; i < n; ++i) {
      path(path, i, i, 1 << i, 1);
    }
    ck(bool(loop) == has);
    if (loop) {
      ck(loop->size() >= 5 && loop->front() == loop->back());
      std::set<std::pair<int, int>> seen;
      for (std::size_t j = 1; j < loop->size(); ++j) {
        auto p = (*loop)[j - 1], q = (*loop)[j];
        ck(abs(p.r - q.r) + abs(p.c - q.c) == 1 && tone[p.r][p.c] == tone[q.r][q.c] &&
           seen.insert({p.r, p.c}).second);
      }
    }
    std::vector<int> rows(h), cols(w);
    for (int v = 0; v < n; ++v) {
      if (ri(3) == 0) {
        ++rows[v / w];
        ++cols[v % w];
      }
    }
    if (ri(3) == 0) {
      ++rows[ri(h)];
    }
    auto opt = scored_margin_cells(scores, a, rows, cols);
    std::optional<int> optimum;
    for (int m = 0; m < (1 << n); ++m) {
      std::vector<int> rr(h), cc(w);
      int sum = 0;
      bool allowed = true;
      for (int v = 0; v < n; ++v) {
        if (m >> v & 1) {
          ++rr[v / w];
          ++cc[v % w];
          sum += scores[v / w][v % w];
          allowed &= a[v / w][v % w] == '1';
        }
      }
      if (allowed && rr == rows && cc == cols && (!optimum || sum > *optimum)) {
        optimum = sum;
      }
    }
    ck(bool(opt) == bool(optimum));
    if (opt) {
      std::vector<int> rr(h), cc(w);
      int sum = 0;
      for (int v = 0; v < n; ++v) {
        if (opt->chosen[v / w][v % w] == '1') {
          ck(a[v / w][v % w] == '1');
          ++rr[v / w];
          ++cc[v % w];
          sum += scores[v / w][v % w];
        }
      }
      ck(rr == rows && cc == cols && sum == *optimum && opt->score == sum);
    }
    bool good = ri(2);
    Matrix input = scores;
    if (good) {
      delta = input;
      for (int z = 0; z < 4 && h >= 2 && w >= 2; ++z) {
        int i = ri(h - 1), j = ri(w - 1), val = ri(5) - 2;
        for (int y = 0; y <= 1; ++y) {
          for (int x = 0; x <= 1; ++x) {
            delta[i + y][j + x] += val;
          }
        }
      }
    }
    auto edit = adjacent_square_unit_edits(input, delta);
    auto brute = input;
    std::uint64_t cost = 0;
    for (int i = 0; i + 1 < h; ++i) {
      for (int j = 0; j + 1 < w; ++j) {
        int x = delta[i][j] - brute[i][j];
        cost += static_cast<unsigned>(std::abs(x));
        for (int r = i; r < i + 2; ++r) {
          for (int c = j; c < j + 2; ++c) {
            brute[r][c] += x;
          }
        }
      }
    }
    ck(bool(edit) == (brute == delta));
    if (edit) {
      ck(edit->steps == cost);
      for (int i = 0; i + 1 < h; ++i) {
        for (int j = 0; j + 1 < w; ++j) {
          for (int y = i; y <= i + 1; ++y) {
            for (int x = j; x <= j + 1; ++x) {
              input[y][x] += int(edit->coeff[i][j]);
            }
          }
        }
      }
      ck(input == delta);
    }
    int s = ri(n), t = ri(n);
    a[s / w][s % w] = a[t / w][t % w] = '0';
    int days = 0;
    auto swan = thawing_swan_meeting(a, {s / w, s % w}, {t / w, t % w});
    for (;; ++days) {
      std::vector<bool> seen(n);
      seen[s] = true;
      for (int it = 0; it < n; ++it) {
        for (int i = 0; i < n; ++i) {
          if (seen[i]) {
            for (int j = 0; j < n; ++j) {
              if (a[j / w][j % w] == '0' && adjacent(i, j, w)) {
                seen[j] = true;
              }
            }
          }
        }
      }
      if (seen[t]) {
        break;
      }
      auto old = a;
      for (int i = 0; i < n; ++i) {
        if (old[i / w][i % w] == '0') {
          for (int j = 0; j < n; ++j) {
            if (adjacent(i, j, w)) {
              a[j / w][j % w] = '0';
            }
          }
        }
      }
    }
    ck(days == swan);
    // Restore independent initial water via a second generated trial.
    for (int i = 0; i < n; ++i) {
      a[i / w][i % w] = ri(4) ? '1' : '0';
    }
    a[s / w][s % w] = a[t / w][t % w] = '0';
    auto actual = thawing_swan_meeting(a, {s / w, s % w}, {t / w, t % w});
    std::vector<int> melt(n, 999);
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        if (a[j / w][j % w] == '0') {
          melt[i] = std::min(melt[i], abs(i / w - j / w) + abs(i % w - j % w));
        }
      }
    }
    int earliest = -1;
    for (int d = 0; d < h + w; ++d) {
      std::vector<bool> seen(n);
      seen[s] = true;
      for (int iter = 0; iter < n; ++iter) {
        for (int i = 0; i < n; ++i) {
          if (seen[i]) {
            for (int j = 0; j < n; ++j) {
              if (adjacent(i, j, w) && melt[j] <= d) {
                seen[j] = true;
              }
            }
          }
        }
      }
      if (seen[t]) {
        earliest = d;
        break;
      }
    }
    ck(actual == earliest);
    (void)days;
  }
}
void simulations() {
  std::mt19937 rng(568123);
  auto ri = [&](int k) { return static_cast<int>(rng() % k); };
  for (int rep = 0; rep < 800; ++rep) {
    int h = 4 + ri(3), w = 2 + ri(4), n = h * w, f = 1 + ri(h - 3), ticks = ri(5);
    Matrix a(h, std::vector<int32_t>(w));
    for (auto &row : a) {
      for (auto &x : row) {
        x = ri(24);
      }
    }
    a[f][0] = a[f + 1][0] = 0;
    auto actual = air_purifier_dust_steps(a, f, ticks);
    auto cur = a;
    for (int turn = 0; turn < ticks; ++turn) {
      Matrix spread(h, std::vector<std::int32_t>(w));
      for (int i = 0; i < n; ++i) {
        if (cur[i / w][i % w]) {
          int share = cur[i / w][i % w] / 5, rest = cur[i / w][i % w];
          for (int j = 0; j < n; ++j) {
            if (adjacent(i, j, w) && j != f * w && j != (f + 1) * w) {
              spread[j / w][j % w] += share;
              rest -= share;
            }
          }
          spread[i / w][i % w] += rest;
        }
      }
      auto blown = spread;
      for (int half = 0; half < 2; ++half) {
        int hi = half ? h - 1 : 0, s = half ? f + 1 : f;
        for (int i = std::min(hi, s); i <= std::max(hi, s); ++i) {
          for (int j = 0; j < w; ++j) {
            if (i != s && i != hi && j != 0 && j != w - 1) {
              continue;
            }
            if (i == s && j == 0) {
              blown[i][j] = 0;
              continue;
            }
            int y = i, x = j;
            if (i == s) {
              --x;
            } else if (j == w - 1) {
              y += half ? -1 : 1;
            } else if (i == hi) {
              ++x;
            } else {
              y += half ? 1 : -1;
            }
            blown[i][j] = spread[y][x];
          }
        }
      }
      cur = std::move(blown);
    }
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        ck(cur[i][j] == actual[i][j]);
      }
    }
    h = 1 + ri(4);
    w = 1 + ri(5);
    n = h * w;
    Matrix board(h, std::vector<std::int32_t>(w));
    for (auto &row : board) {
      for (auto &x : row) {
        x = 1 + ri(6);
      }
    }
    std::vector<std::pair<int, std::int64_t>> ops;
    for (int i = ri(6); i > 0; --i) {
      ops.push_back({1 + ri(h + 1), ri(21) - 10});
    }
    auto ans = rotating_disc_erasure(board, ops);
    for (auto [period, spin] : ops) {
      auto moved = board;
      for (int i = 0; i < h; ++i) {
        if ((i + 1) % period == 0) {
          for (int j = 0; j < w; ++j) {
            moved[i][(j + spin + 11 * w) % w] = board[i][j];
          }
        }
      }
      auto fixed = moved;
      bool erased = false;
      for (int i = 0; i < n; ++i) {
        for (int j = 0; j < i; ++j) {
          bool beside =
              (i / w == j / w && (abs(i % w - j % w) == 1 || abs(i % w - j % w) == w - 1)) ||
              (i % w == j % w && abs(i / w - j / w) == 1);
          if (beside && moved[i / w][i % w] && moved[i / w][i % w] == moved[j / w][j % w]) {
            fixed[i / w][i % w] = 0;
            fixed[j / w][j % w] = 0;
            erased = true;
          }
        }
      }
      if (!erased) {
        int cnt = 0, sum = 0;
        for (auto &row : moved) {
          for (int x : row) {
            if (x) {
              ++cnt;
              sum += x;
            }
          }
        }
        if (cnt) {
          double avg = double(sum) / cnt;
          for (auto &row : fixed) {
            for (auto &x : row) {
              if (x) {
                x += (x < avg) - (x > avg);
              }
            }
          }
        }
      }
      board = std::move(fixed);
    }
    ck(ans == board);
  }
}
} // namespace
int main() {
  test();
  simulations();
  std::cout << checks << " checks\n";
}
