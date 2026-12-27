#include "../daily/algorithm/IrregularKeypadStroke.hpp"
#include "../daily/algorithm/PixelPanelCommands.hpp"
#include "../daily/algorithm/TurningTubeLetterTrace.hpp"
#include "../daily/algorithm/DihedralPatchEnlargement.hpp"
#include "../daily/algorithm/FiniteManhattanTerritories.hpp"
#include "../daily/algorithm/ReadingOrderRailCollision.hpp"
#include "../daily/algorithm/AsteroidSightStations.hpp"
#include "../daily/algorithm/CascadingFlashRaster.hpp"
#include "../daily/algorithm/CrowdingSeatEquilibrium.hpp"
#include "../daily/algorithm/TwoPhaseTorusTraffic.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace eez::daily::board;
int checks = 0;
void test(bool b) {
  assert(b);
  ++checks;
}
int main() {
  std::mt19937 g(351122);
  for (int t = 0; t < 550; ++t) {
    int h = 1 + g() % 5, w = 1 + g() % 4;
    std::vector<std::string> a(h, std::string(w, ' '));
    Cell p{int(g() % h), int(g() % w)};
    for (auto &r : a) {
      for (auto &c : r) {
        c = g() % 4 == 0 ? ' ' : char('a' + g() % 10);
      }
    }
    a[p.r][p.c] = 'A';
    std::vector<std::string> lines;
    for (int i = 0; i < 5; ++i) {
      std::string s;
      for (int j = g() % 12; j--;) {
        s += "URDL"[g() % 4];
      }
      lines.push_back(s);
    }
    auto q = irregular_keypad_stroke(a, p, lines);
    for (int i = 0; i < 5; ++i) {
      for (char c : lines[i]) {
        int r = p.r + (c == 'D') - (c == 'U'), x = p.c + (c == 'R') - (c == 'L');
        if (r >= 0 && r < h && x >= 0 && x < w && a[r][x] != ' ') {
          p = {r, x};
        }
      }
      test(q.ends[i] == p && q.keys[i] == a[p.r][p.c]);
    }
    PixelPanelCommands panel(h, w);
    Bits exp(h, std::string(w, '0'));
    for (int j = 0; j < 22; ++j) {
      int op = g() % 3;
      if (!op) {
        int R = g() % (h + 1), C = g() % (w + 1);
        panel.light(R, C);
        for (int i = 0; i < R; ++i) {
          for (int x = 0; x < C; ++x) {
            exp[i][x] = '1';
          }
        }
      } else if (op == 1) {
        int r = g() % h, n = g() % 27;
        panel.row_right(r, n);
        while (n--) {
          char c = exp[r].back();
          exp[r].pop_back();
          exp[r].insert(exp[r].begin(), c);
        }
      } else {
        int c = g() % w, n = g() % 28;
        panel.column_down(c, n);
        while (n--) {
          char v = exp.back()[c];
          for (int i = h - 1; i > 0; --i) {
            exp[i][c] = exp[i - 1][c];
          }
          exp[0][c] = v;
        }
      }
      int count = 0;
      for (auto &r : exp) {
        count += std::count(r.begin(), r.end(), '1');
      }
      test(exp == panel.pixels() && count == panel.lit());
    }
  }
  for (int h = 2; h < 20; ++h) {
    for (int w = 2; w < 16; ++w) {
      for (int left = 0; left < 2; ++left) {
        std::vector<std::string> b(h, std::string(w, ' '));
        int c = left ? w - 1 : 0;
        std::string letters;
        for (int i = 0; i < h - 1; ++i) {
          b[i][c] = char('A' + i % 26);
          letters += b[i][c];
        }
        b[h - 1][c] = '+';
        for (int j = 1; j < w; ++j) {
          int x = left ? c - j : c + j;
          b[h - 1][x] = char('A' + (j + 4) % 26);
          letters += b[h - 1][x];
        }
        auto p = turning_tube_letter_trace(b);
        test(p && p->letters == letters && p->cells == h + w - 1);
      }
    }
  }
  test(!turning_tube_letter_trace({" | ", "-+-"}));
  test(!turning_tube_letter_trace({" | ", " + "}));
  auto rotate = [](Bits a) {
    int n = a.size();
    auto b = a;
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        b[j][n - i - 1] = a[i][j];
      }
    }
    return b;
  };
  for (int n : {2, 3}) {
    for (int mask = 0; mask < (1 << (n * n)); ++mask) {
      Bits tile(n, std::string(n, '0')), output(n + 1, std::string(n + 1, '0'));
      for (int i = 0; i < n * n; ++i) {
        if (mask >> i & 1) {
          tile[i / n][i % n] = '1';
        }
      }
      for (auto &r : output) {
        for (auto &c : r) {
          c = char('0' + g() % 2);
        }
      }
      std::vector<std::pair<Bits, Bits>> rule{{tile, output}};
      for (int flip = 0; flip < 2; ++flip) {
        for (int t = 0; t < 4; ++t) {
          test(dihedral_patch_enlargement(tile, rule, 1) == output);
          tile = rotate(tile);
        }
        std::reverse(tile.begin(), tile.end());
      }
    }
  }
  test(!dihedral_patch_enlargement({"01", "00"}, {}, 1));
  for (int mask = 1; mask < 512; ++mask) {
    std::vector<Cell> ps;
    for (int i = 0; i < 9; ++i) {
      if (mask >> i & 1) {
        ps.push_back({i / 3, i % 3});
      }
    }
    auto v = finite_manhattan_territories(ps);
    std::vector<int> inside(ps.size());
    std::vector<bool> unbound(ps.size());
    for (int y = -5; y <= 7; ++y) {
      for (int x = -5; x <= 7; ++x) {
        int best = 100, w = -1;
        bool tie = false;
        for (int i = 0; i < int(ps.size()); ++i) {
          int d = std::abs(ps[i].r - y) + std::abs(ps[i].c - x);
          if (d < best) {
            best = d;
            w = i;
            tie = false;
          } else if (d == best) {
            tie = true;
          }
        }
        if (!tie) {
          ++inside[w];
          if (y < 0 || x < 0 || y > 2 || x > 2) {
            unbound[w] = true;
          }
        }
      }
    }
    auto z = asteroid_sight_stations(ps);
    std::vector<int> visible(ps.size());
    for (int i = 0; i < int(ps.size()); ++i) {
      test(unbound[i] ? !v[i] : v[i] == unsigned(inside[i]));
      for (int j = 0; j < int(ps.size()); ++j) {
        if (i != j) {
          int x = ps[j].c - ps[i].c, y = ps[j].r - ps[i].r;
          bool clear = true;
          for (int k = 0; k < int(ps.size()); ++k) {
            if (k != i && k != j) {
              int dx = ps[k].c - ps[i].c, dy = ps[k].r - ps[i].r;
              if (dx * y == dy * x && dx * x + dy * y > 0 && dx * x + dy * y < x * x + y * y) {
                clear = false;
              }
            }
          }
          visible[i] += clear;
        }
      }
    }
    std::vector<int> win;
    for (int i = 0; i < int(ps.size()); ++i) {
      if (visible[i] == *std::max_element(visible.begin(), visible.end())) {
        win.push_back(i);
      }
    }
    test(z.visible == visible && z.best == win);
  }
  for (int q = 0; q < 800; ++q) {
    int h = 3 + g() % 5, w = 3 + g() % 5;
    std::vector<Cell> ring;
    for (int c = 0; c < w; ++c) {
      ring.push_back({0, c});
    }
    for (int r = 1; r < h; ++r) {
      ring.push_back({r, w - 1});
    }
    for (int c = w - 2; c >= 0; --c) {
      ring.push_back({h - 1, c});
    }
    for (int r = h - 2; r > 0; --r) {
      ring.push_back({r, 0});
    }
    int n = ring.size();
    std::vector<std::string> a(h, std::string(w, ' '));
    std::vector<int> flat;
    for (int i = 0; i < n; ++i) {
      auto p = ring[i];
      bool edgeRow = !p.r || p.r == h - 1, edgeCol = !p.c || p.c == w - 1;
      if (edgeCol && edgeRow) {
        a[p.r][p.c] = ((p.r == 0) == (p.c == 0)) ? '/' : '\\';
      } else {
        flat.push_back(i);
        a[p.r][p.c] = edgeRow ? '-' : '|';
      }
    }
    std::shuffle(flat.begin(), flat.end(), g);
    std::array<int, 2> idx{flat[0], flat[1]}, s{g() % 2 ? 1 : -1, g() % 2 ? 1 : -1};
    for (int i = 0; i < 2; ++i) {
      auto p = ring[idx[i]], next = ring[(idx[i] + s[i] + n) % n];
      a[p.r][p.c] = next.r > p.r ? 'v' : next.r < p.r ? '^' : next.c > p.c ? '>' : '<';
    }
    int limit = g() % (2 * n + 1);
    auto hit = reading_order_rail_collision(a, limit);
    int tick = -1;
    Cell x{};
    for (int t = 1; t <= limit && tick < 0; ++t) {
      auto p = ring[idx[0]], z = ring[idx[1]];
      int f = std::pair(p.r, p.c) < std::pair(z.r, z.c) ? 0 : 1;
      for (int i : {f, 1 - f}) {
        idx[i] = (idx[i] + s[i] + n) % n;
        if (idx[i] == idx[1 - i]) {
          tick = t;
          x = ring[idx[i]];
          break;
        }
      }
    }
    test(bool(hit) == (tick >= 0));
    if (hit) {
      test(hit->tick == unsigned(tick) && hit->at == x);
    }
  }
  for (int q = 0; q < 480; ++q) {
    int h = 1 + g() % 4, w = 1 + g() % 5, T = g() % 10;
    Matrix a(h, std::vector<int>(w));
    for (auto &r : a) {
      for (auto &v : r) {
        v = g() % 10;
      }
    }
    auto z = cascading_flash_raster(a, T);
    int tot = 0;
    std::optional<int> sync;
    for (int it = 1; it <= T; ++it) {
      for (auto &r : a) {
        for (auto &v : r) {
          ++v;
        }
      }
      std::set<std::pair<int, int>> done;
      for (;;) {
        std::vector<Cell> next;
        for (int r = 0; r < h; ++r) {
          for (int c = 0; c < w; ++c) {
            if (a[r][c] > 9 && !done.count({r, c})) {
              next.push_back({r, c});
            }
          }
        }
        if (next.empty()) {
          break;
        }
        for (auto p : next) {
          done.emplace(p.r, p.c);
          for (int r = 0; r < h; ++r) {
            for (int c = 0; c < w; ++c) {
              if (std::max(std::abs(r - p.r), std::abs(c - p.c)) == 1) {
                ++a[r][c];
              }
            }
          }
        }
      }
      tot += done.size();
      for (auto [y, x] : done) {
        a[y][x] = 0;
      }
      if (int(done.size()) == h * w && !sync) {
        sync = it;
      }
    }
    test(z.energy == a && z.total == unsigned(tot) && z.first_sync == sync);
    std::vector<std::string> seats(h, std::string(w, '.'));
    std::set<std::pair<int, int>> filled;
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        seats[r][c] = ".L#"[g() % 3];
        if (seats[r][c] == '#') {
          filled.emplace(r, c);
        }
      }
    }
    auto b = crowding_seat_equilibrium(seats, T);
    int steps = 0;
    bool stable = false;
    while (true) {
      auto next = filled;
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
          if (seats[r][c] != '.') {
            int near = 0;
            for (auto [y, x] : filled) {
              near += std::max(std::abs(r - y), std::abs(c - x)) == 1;
            }
            if (!near) {
              next.emplace(r, c);
            } else if (near >= 4) {
              next.erase({r, c});
            }
          }
        }
      }
      if (next == filled) {
        stable = true;
        break;
      }
      if (steps == T) {
        break;
      }
      filled.swap(next);
      ++steps;
    }
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        if (seats[r][c] != '.') {
          seats[r][c] = filled.count({r, c}) ? '#' : 'L';
        }
      }
    }
    test(b.stable == stable && b.rounds == steps && b.board == seats &&
         b.occupied == int(filled.size()));
  }
  for (int h = 1; h <= 2; ++h) {
    for (int w = 1; w <= 3; ++w) {
      int states = 1;
      for (int i = 0; i < h * w; ++i) {
        states *= 3;
      }
      for (int s = 0; s < states; ++s) {
        std::vector<std::string> a(h, std::string(w, '.'));
        std::set<int> east, south;
        int m = s;
        for (int i = 0; i < h * w; ++i) {
          a[i / w][i % w] = ".>v"[m % 3];
          if (m % 3 == 1) {
            east.insert(i);
          } else if (m % 3 == 2) {
            south.insert(i);
          }
          m /= 3;
        }
        int lim = s % 9;
        auto z = two_phase_torus_traffic(a, lim);
        std::optional<int> fixed;
        for (int t = 1; t <= lim; ++t) {
          bool moved = false;
          for (int d = 0; d < 2; ++d) {
            auto &own = d ? south : east;
            std::set<int> next;
            for (int x : own) {
              int y = d ? (x / w + 1) % h * w + x % w : x / w * w + (x % w + 1) % w;
              bool go = !east.count(y) && !south.count(y);
              next.insert(go ? y : x);
              moved |= go;
            }
            own.swap(next);
          }
          if (!moved) {
            fixed = t;
            break;
          }
        }
        for (int i = 0; i < h * w; ++i) {
          a[i / w][i % w] = east.count(i) ? '>' : south.count(i) ? 'v' : '.';
        }
        test(z.board == a && z.stationary_tick == fixed);
      }
    }
  }
  std::cout << checks << " independent grid checks\n";
}
