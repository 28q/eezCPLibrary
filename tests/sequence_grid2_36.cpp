#include "../daily/algorithm/AxisStrokeOverlapCount.hpp"
#include "../daily/algorithm/TransparentDotFolds.hpp"
#include "../daily/algorithm/InfiniteNeighborhoodImage.hpp"
#include "../daily/algorithm/ForestEdgeSightProfile.hpp"
#include "../daily/algorithm/LatticeRopeTrace.hpp"
#include "../daily/algorithm/RockShelfSandFill.hpp"
#include "../daily/algorithm/RotatingPreferenceCrowd.hpp"
#include "../daily/algorithm/PeriodicBlizzardCrossing.hpp"
#include "../daily/algorithm/SchematicNumberContacts.hpp"
#include "../daily/algorithm/EmptyBandGalaxyDistances.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace eez::daily::board;
using P = std::pair<int, int>;
using L = std::pair<std::int64_t, std::int64_t>;
int ck = 0;
void test(bool b) {
  assert(b);
  ++ck;
}
int main() {
  std::mt19937 g(365998);
  for (int t = 0; t < 4000; ++t) {
    int n = g() % 15;
    std::vector<std::array<int, 4>> s;
    std::map<P, int> coverage;
    for (int i = 0; i < n; ++i) {
      int x = int(g() % 11) - 5, y = int(g() % 11) - 5, X = x, Y = y;
      if (g() % 2) {
        X = int(g() % 11) - 5;
      } else {
        Y = int(g() % 11) - 5;
      }
      s.push_back({x, y, X, Y});
      for (int r = std::min(y, Y); r <= std::max(y, Y); ++r) {
        for (int c = std::min(x, X); c <= std::max(x, X); ++c) {
          ++coverage[{r, c}];
        }
      }
    }
    int twice = 0;
    for (auto &v : coverage) {
      twice += v.second >= 2;
    }
    test(axis_stroke_overlap_count(s) == twice);
  }
  test(axis_stroke_overlap_count({{INT32_MIN, 0, INT32_MAX, 0}, {INT32_MAX, 0, INT32_MIN, 0}}) ==
       4294967296LL);
  for (int t = 0; t < 600; ++t) {
    std::vector<Cell> p;
    std::vector<L> v;
    for (int i = g() % 20; i--;) {
      Cell c{int(g() % 15) - 7, int(g() % 15) - 7};
      p.push_back(c);
      v.emplace_back(c.r, c.c);
    }
    std::vector<std::pair<char, int>> f;
    std::vector<std::size_t> n;
    for (int i = g() % 8; i--;) {
      char d = g() % 2 ? 'x' : 'y';
      int k = int(g() % 11) - 5;
      f.emplace_back(d, k);
      for (auto &[r, c] : v) {
        auto &x = d == 'x' ? c : r;
        if (x > k) {
          x = k - (x - k);
        }
      }
      std::set<L> u(v.begin(), v.end());
      n.push_back(u.size());
    }
    auto z = transparent_dot_folds(p, f);
    std::set<L> needed(v.begin(), v.end());
    test(z.counts == n && std::vector<L>(needed.begin(), needed.end()) == z.dots);
  }
  for (int k = 0; k < 130; ++k) {
    std::string tbl(512, '0');
    for (auto &c : tbl) {
      c = char('0' + g() % 2);
    }
    bool initial = g() % 2;
    int t = g() % 4;
    std::vector<Cell> points;
    for (int r = -1; r <= 1; ++r) {
      for (int c = -1; c <= 1; ++c) {
        if (g() % 2) {
          points.push_back({r, c});
        }
      }
    }
    std::map<P, bool> cells;
    bool bg = initial;
    for (auto p : points) {
      cells[{p.r, p.c}] = !bg;
    }
    for (int s = 0; s < t; ++s) {
      auto get = [&](int r, int c) {
        auto it = cells.find({r, c});
        return it == cells.end() ? bg : it->second;
      };
      std::map<P, bool> next;
      for (int r = -6; r <= 6; ++r) {
        for (int c = -6; c <= 6; ++c) {
          int idx = 0;
          for (int y = -1; y <= 1; ++y) {
            for (int x = -1; x <= 1; ++x) {
              idx = (idx << 1) | int(get(r + y, c + x));
            }
          }
          next[{r, c}] = tbl[idx] == '1';
        }
      }
      bg = tbl[bg ? 511 : 0] == '1';
      cells.swap(next);
    }
    std::set<L> exc;
    for (auto &[p, v] : cells) {
      if (v != bg) {
        exc.insert(p);
      }
    }
    auto z = infinite_neighborhood_image(initial, points, tbl, t);
    test(z.background == bg && exc == z.exceptions);
  }
  for (int t = 0; t < 650; ++t) {
    int h = 1 + g() % 7, w = 1 + g() % 7;
    Matrix a(h, std::vector<int>(w));
    for (auto &r : a) {
      for (auto &v : r) {
        v = int(g() % 6) - 3;
      }
    }
    auto z = forest_edge_sight_profile(a);
    int cnt = 0;
    std::uint64_t best = 0;
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        bool any = false;
        std::uint64_t score = 1;
        for (int d = 0; d < 4; ++d) {
          int y = r, x = c, dist = 0;
          bool ray = true;
          for (;;) {
            y += detail::dr[d];
            x += detail::dc[d];
            if (y < 0 || x < 0 || y >= h || x >= w) {
              break;
            }
            ++dist;
            if (a[y][x] >= a[r][c]) {
              ray = false;
              break;
            }
          }
          any |= ray;
          score *= dist;
        }
        cnt += any;
        best = std::max(best, score);
        test(z.score[r][c] == score);
      }
    }
    test(z.visible == cnt && z.max_score == best);
  }
  for (int q = 0; q < 350; ++q) {
    int n = 1 + g() % 8;
    std::vector<Cell> rope(n, Cell{0, 0});
    std::set<P> tail{{0, 0}};
    std::vector<std::pair<char, int>> cmd;
    for (int j = g() % 10; j--;) {
      int d = g() % 4, m = g() % 9;
      cmd.emplace_back("URDL"[d], m);
      for (int t = 0; t < m; ++t) {
        rope[0].r += detail::dr[d];
        rope[0].c += detail::dc[d];
        for (int i = 1; i < n; ++i) {
          auto v = rope[i], p = rope[i - 1];
          if (std::max(std::abs(v.r - p.r), std::abs(v.c - p.c)) <= 1) {
            continue;
          }
          int best = 100;
          for (int r = v.r - 1; r <= v.r + 1; ++r) {
            for (int c = v.c - 1; c <= v.c + 1; ++c) {
              int s = (r - p.r) * (r - p.r) + (c - p.c) * (c - p.c);
              if (s < best) {
                best = s;
                rope[i] = {r, c};
              }
            }
          }
        }
        tail.emplace(rope.back().r, rope.back().c);
      }
    }
    auto z = lattice_rope_trace(n, cmd);
    test(z.knots == rope && z.tail == tail);
  }
  for (int bits = 0; bits < 512; ++bits) {
    for (int floor = 0; floor < 2; ++floor) {
      std::set<P> rocks, blocked;
      std::vector<std::vector<Cell>> lines;
      int low = 0;
      for (int i = 0; i < 9; ++i) {
        if (bits >> i & 1) {
          Cell p{1 + i / 3, i % 3 - 1};
          lines.push_back({p});
          rocks.emplace(p.r, p.c);
          low = std::max(low, p.r);
        }
      }
      blocked = rocks;
      std::set<L> sand;
      bool escaped = false;
      while (!blocked.count({0, 0}) && !escaped) {
        int r = 0, c = 0;
        for (;;) {
          int nr = r + 1;
          if (!floor && nr > low) {
            escaped = true;
            break;
          }
          bool go = false;
          for (int nc : {c, c - 1, c + 1}) {
            if ((!floor || nr != low + 2) && !blocked.count({nr, nc})) {
              r = nr;
              c = nc;
              go = true;
              break;
            }
          }
          if (!go) {
            blocked.emplace(r, c);
            sand.emplace(r, c);
            break;
          }
        }
      }
      auto z = rock_shelf_sand_fill(lines, {0, 0}, floor);
      test(z.escaped == escaped && z.sand == sand);
    }
  }
  for (int bits = 0; bits < 512; ++bits) {
    std::vector<Cell> p;
    std::set<P> a;
    for (int i = 0; i < 9; ++i) {
      if (bits >> i & 1) {
        p.push_back({i / 3, i % 3});
        a.emplace(i / 3, i % 3);
      }
    }
    int T = bits % 7;
    std::optional<int> first;
    for (int t = 0; t < T; ++t) {
      std::vector<P> src(a.begin(), a.end()), dest = src;
      for (int i = 0; i < int(src.size()); ++i) {
        auto [r, c] = src[i];
        if (std::none_of(src.begin(), src.end(), [&](P q) {
              return q != src[i] && std::max(std::abs(q.first - r), std::abs(q.second - c)) <= 1;
            })) {
          continue;
        }
        for (int j = 0; j < 4; ++j) {
          int d = (t + j) % 4;
          bool clear = true;
          for (auto [y, x] : src) {
            if ((d == 0 && y == r - 1 && std::abs(x - c) <= 1) ||
                (d == 1 && y == r + 1 && std::abs(x - c) <= 1) ||
                (d == 2 && x == c - 1 && std::abs(y - r) <= 1) ||
                (d == 3 && x == c + 1 && std::abs(y - r) <= 1)) {
              clear = false;
            }
          }
          if (clear) {
            dest[i] = {r + (d == 1) - (d == 0), c + (d == 3) - (d == 2)};
            break;
          }
        }
      }
      std::set<P> b;
      for (int i = 0; i < int(src.size()); ++i) {
        b.insert(std::count(dest.begin(), dest.end(), dest[i]) == 1 ? dest[i] : src[i]);
      }
      if (b == a && !first) {
        first = t + 1;
      }
      a.swap(b);
    }
    auto z = rotating_preference_crowd(p, T);
    std::set<L> b(a.begin(), a.end());
    test(z.points == b && first == z.first_rest);
  }
  for (int q = 0; q < 320; ++q) {
    int h = 1 + g() % 3, w = 1 + g() % 3, u = g() % w, b = g() % w, start = g() % 8;
    bool rev = g() % 2;
    std::vector<std::string> a(h + 2, std::string(w + 2, '#'));
    a[0][u + 1] = a[h + 1][b + 1] = '.';
    struct Wind {
      int r, c, d;
    };
    std::vector<Wind> wind;
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        int d = g() % 8;
        a[r + 1][c + 1] = d < 4 ? "^>v<"[d] : '.';
        if (d < 4) {
          wind.push_back({r, c, d});
        }
      }
    }
    int per = std::lcm(h, w);
    std::vector<std::set<P>> weather(per);
    for (int i = 0; i < per; ++i) {
      for (auto &v : wind) {
        weather[i].emplace(v.r, v.c);
        v.r = (v.r + h + detail::dr[v.d]) % h;
        v.c = (v.c + w + detail::dc[v.d]) % w;
      }
    }
    P p{-1, u}, end{h, b};
    if (rev) {
      std::swap(p, end);
    }
    std::set<P> current{p};
    std::optional<std::uint64_t> expected;
    for (int step = 1; step <= per * (h * w + 2); ++step) {
      int time = start + step;
      std::set<P> next;
      for (auto [r, c] : current) {
        for (int j = 0; j < 5; ++j) {
          P y{r + (j < 4 ? detail::dr[j] : 0), c + (j < 4 ? detail::dc[j] : 0)};
          if (y == p || y == end ||
              (0 <= y.first && y.first < h && 0 <= y.second && y.second < w &&
               !weather[time % per].count(y))) {
            next.insert(y);
          }
        }
      }
      if (next.count(end)) {
        expected = time;
        break;
      }
      current.swap(next);
    }
    test(periodic_blizzard_crossing(a, start, rev) == expected);
  }
  for (int q = 0; q < 500; ++q) {
    int h = 1 + g() % 5, w = 1 + g() % 7;
    std::vector<std::string> a(h, std::string(w, '.'));
    for (auto &r : a) {
      for (char &c : r) {
        c = "..@*$012345"[g() % 11];
      }
    }
    auto z = schematic_number_contacts(a);
    std::map<P, std::vector<int>> exp;
    std::uint64_t sum = 0;
    int id = 0;
    for (int r = 0; r < h; ++r) {
      for (int l = 0; l < w;) {
        auto isd = [](char c) { return c >= '0' && c <= '9'; };
        if (!isd(a[r][l])) {
          ++l;
          continue;
        }
        int j = l;
        while (j < w && isd(a[r][j])) {
          ++j;
        }
        auto val = std::stoull(a[r].substr(l, j - l));
        auto n = z.numbers[id];
        test(n.row == r && n.begin == l && n.end == j && n.value == val);
        std::set<P> adj;
        for (int c = l; c < j; ++c) {
          for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
              if (!isd(a[y][x]) && a[y][x] != '.' && std::abs(y - r) <= 1 && std::abs(x - c) <= 1) {
                adj.emplace(y, x);
              }
            }
          }
        }
        if (!adj.empty()) {
          sum += val;
        }
        for (auto p : adj) {
          exp[p].push_back(id);
        }
        ++id;
        l = j;
      }
    }
    test(z.sum == sum && z.symbols == exp && int(z.numbers.size()) == id);
    Bits bits(h, std::string(w, '0'));
    for (auto &r : bits) {
      for (auto &c : r) {
        c = char('0' + g() % 2);
      }
    }
    int f = 1 + g() % 6;
    std::vector<P> v;
    int y = 0;
    for (int r = 0; r < h; ++r) {
      int x = 0;
      for (int c = 0; c < w; ++c) {
        bool nonempty = false;
        for (int i = 0; i < h; ++i) {
          nonempty |= bits[i][c] == '1';
        }
        if (bits[r][c] == '1') {
          v.emplace_back(y, x);
        }
        x += nonempty ? 1 : f;
      }
      y += bits[r].find('1') == std::string::npos ? f : 1;
    }
    std::uint64_t tot = 0;
    for (auto i = v.begin(); i != v.end(); ++i) {
      for (auto j = v.begin(); j != i; ++j) {
        tot += std::abs(i->first - j->first) + std::abs(i->second - j->second);
      }
    }
    test(empty_band_galaxy_distances(bits, f) == tot);
  }
  std::cout << ck << " independent grid comparisons\n";
}
