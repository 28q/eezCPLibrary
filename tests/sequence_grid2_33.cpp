#include "../daily/algorithm/OrthogonalGridGraphLayout.hpp"
#include "../daily/algorithm/DistinctRowValueHarvest.hpp"
#include "../daily/algorithm/ThreeRookWeightMaximum.hpp"
#include "../daily/algorithm/PaintedSkylineBoundaryScore.hpp"
#include "../daily/algorithm/MonotoneSingleCellCut.hpp"
#include "../daily/algorithm/SuffixCommandSurvival.hpp"
#include "../daily/algorithm/SimultaneousSlidingPiecePlans.hpp"
#include "../daily/algorithm/TwoTypeNeighborHappiness.hpp"
#include "../daily/algorithm/ColorPyramidStack.hpp"
#include "../daily/algorithm/RowHoldClimbingRoutes.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
using namespace eez::daily::board;
int checks = 0;
void test(bool b) {
  assert(b);
  ++checks;
}
int main() {
  std::mt19937 gen(339883);
  for (int n = 1; n <= 5; ++n) {
    std::vector<std::pair<int, int>> all;
    for (int u = 0; u < n; ++u) {
      for (int v = u + 1; v < n; ++v) {
        all.emplace_back(u, v);
      }
    }
    auto key = [&](int u, int v) {
      auto q = std::minmax(u, v);
      return 1 << int(std::find(all.begin(), all.end(), std::pair<int, int>{q.first, q.second}) -
                      all.begin());
    };
    std::vector<bool> possible(1 << all.size());
    std::vector<int> p(n);
    std::iota(p.begin(), p.end(), 0);
    do {
      for (int w = 1; w <= n; ++w) {
        if (n % w == 0) {
          int edges = 0;
          for (int i = 0; i < n; ++i) {
            if (i >= w) {
              edges |= key(p[i], p[i - w]);
            }
            if (i % w) {
              edges |= key(p[i], p[i - 1]);
            }
          }
          possible[edges] = true;
        }
      }
    } while (std::next_permutation(p.begin(), p.end()));
    for (int bits = 0; bits < int(possible.size()); ++bits) {
      std::vector<std::pair<int, int>> e;
      for (int i = 0; i < int(all.size()); ++i) {
        if (bits >> i & 1) {
          e.push_back(all[i]);
        }
      }
      auto result = orthogonal_grid_graph_layout(n, e);
      test(bool(result) == possible[bits]);
      if (result) {
        int edges = 0;
        auto [h, w] = detail::shape(*result);
        std::set<int> seen;
        for (int i = 0; i < h * w; ++i) {
          int u = (*result)[i / w][i % w];
          seen.insert(u);
          if (i >= w) {
            edges |= key(u, (*result)[i / w - 1][i % w]);
          }
          if (i % w) {
            edges |= key(u, (*result)[i / w][i % w - 1]);
          }
        }
        test(int(seen.size()) == n && edges == bits);
      }
    }
  }
  for (int iter = 0; iter < 700; ++iter) {
    int h = 1 + gen() % 4, w = 1 + gen() % 4;
    Matrix a(h, std::vector<int>(w));
    for (auto &r : a) {
      for (auto &v : r) {
        v = int(gen() % 12) - 4;
      }
    }
    std::set<int> used;
    auto rec = [&](auto &&self, int i) -> int {
      if (i == h) {
        return 0;
      }
      int best = self(self, i + 1);
      for (int v : a[i]) {
        if (used.insert(v).second) {
          best = std::max(best, v + self(self, i + 1));
          used.erase(v);
        }
      }
      return best;
    };
    auto hv = distinct_row_value_harvest(a);
    test(hv.score == rec(rec, 0));
    std::set<int> row, values;
    int sum = 0;
    for (auto p : hv.cells) {
      test(row.insert(p.r).second && values.insert(a[p.r][p.c]).second);
      sum += a[p.r][p.c];
    }
    test(sum == hv.score);
    auto rook = three_rook_weight_maximum(a);
    int expected = INT32_MIN;
    for (int i = 0; i < h * w; ++i) {
      for (int j = i + 1; j < h * w; ++j) {
        for (int k = j + 1; k < h * w; ++k) {
          if (i / w != j / w && j / w != k / w && i / w != k / w && i % w != j % w &&
              j % w != k % w && i % w != k % w) {
            expected = std::max(expected, a[i / w][i % w] + a[j / w][j % w] + a[k / w][k % w]);
          }
        }
      }
    }
    test(bool(rook) == (expected != INT32_MIN));
    if (rook) {
      test(rook->score == expected);
      std::set<int> rr, cc;
      int s = 0;
      for (auto p : rook->cells) {
        rr.insert(p.r);
        cc.insert(p.c);
        s += a[p.r][p.c];
      }
      test(s == expected && rr.size() == 3 && cc.size() == 3);
    }
    int skyline = 0;
    std::vector<int> ht(w);
    auto real = [&](auto &&self, int j) -> void {
      if (j < w) {
        for (int x = 0; x <= h; ++x) {
          ht[j] = x;
          self(self, j + 1);
        }
        return;
      }
      int weight = 0;
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
          if (r >= ht[c] && ((c && ht[c - 1] > r) || (c + 1 < w && ht[c + 1] > r))) {
            weight += a[r][c];
          }
        }
      }
      skyline = std::max(skyline, weight);
    };
    real(real, 0);
    test(painted_skyline_boundary_score(a) == skyline);
  }
  for (int h = 1; h <= 3; ++h) {
    for (int w = 1; w <= 4; ++w) {
      for (int bits = 0; bits < (1 << h * w); ++bits) {
        Bits a(h, std::string(w, '0'));
        for (int i = 0; i < h * w; ++i) {
          if (bits >> i & 1) {
            a[i / w][i % w] = '1';
          }
        }
        auto can = [&](auto &&self, int r, int c) -> bool {
          if (r >= h || c >= w || a[r][c] == '0') {
            return false;
          }
          if (r == h - 1 && c == w - 1) {
            return true;
          }
          return self(self, r + 1, c) || self(self, r, c + 1);
        };
        auto z = monotone_single_cell_cut(a);
        bool connected = can(can, 0, 0);
        test(z.already_disconnected == !connected);
        bool cut = false;
        if (connected) {
          for (int i = 1; i + 1 < h * w; ++i) {
            auto &v = a[i / w][i % w];
            char saved = v;
            v = '0';
            if (!can(can, 0, 0)) {
              cut = true;
            }
            v = saved;
          }
        }
        test(bool(z.cell) == cut);
        if (z.cell) {
          auto p = *z.cell;
          test(a[p.r][p.c] == '1' && p.r + p.c != 0 && p.r + p.c != h + w - 2);
          a[p.r][p.c] = '0';
          test(!can(can, 0, 0));
        }
      }
    }
  }
  for (int k = 0; k < 1300; ++k) {
    int h = 1 + gen() % 5, w = 1 + gen() % 5;
    Cell s{int(gen() % h), int(gen() % w)};
    std::string moves;
    for (int n = gen() % 20; n--;) {
      moves += "URDL"[gen() % 4];
    }
    auto ans = suffix_command_survival(h, w, s, moves);
    for (int i = 0; i < int(moves.size()); ++i) {
      auto p = s;
      int j = i;
      for (; j < int(moves.size()); ++j) {
        int d = std::string("URDL").find(moves[j]);
        p.r += detail::dr[d];
        p.c += detail::dc[d];
        if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w) {
          break;
        }
      }
      test(ans[i] == j - i);
    }
  }
  auto chess = [&](std::vector<std::string> type, std::vector<Cell> initial) {
    int n = type.size(), ways = 0;
    std::vector<Cell> dests = initial;
    auto pick = [&](auto &&self, int k) -> void {
      if (k == n) {
        auto pos = initial;
        for (int t = 0; t < 8; ++t) {
          std::set<std::pair<int, int>> seen;
          for (auto x : pos) {
            if (!seen.emplace(x.r, x.c).second) {
              return;
            }
          }
          for (int i = 0; i < n; ++i) {
            pos[i].r += (pos[i].r < dests[i].r) - (pos[i].r > dests[i].r);
            pos[i].c += (pos[i].c < dests[i].c) - (pos[i].c > dests[i].c);
          }
        }
        ++ways;
        return;
      }
      for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
          int dr = std::abs(initial[k].r - r), dc = std::abs(initial[k].c - c);
          if ((type[k] != "rook" && dr == dc) || (type[k] != "bishop" && (!dr || !dc))) {
            dests[k] = {r, c};
            self(self, k + 1);
          }
        }
      }
    };
    pick(pick, 0);
    return ways;
  };
  for (int k = 0; k < 150; ++k) {
    std::vector<std::string> t;
    std::vector<Cell> p;
    int n = 1 + k % 2 + (k < 5);
    for (int j = 0; j < n; ++j) {
      t.push_back(std::array<std::string, 3>{"rook", "bishop", "queen"}[gen() % 3]);
      Cell q;
      do {
        q = {int(gen() % 8), int(gen() % 8)};
      } while (std::find(p.begin(), p.end(), q) != p.end());
      p.push_back(q);
    }
    test(simultaneous_sliding_piece_plans(t, p) == chess(t, p));
  }
  for (int h = 1; h <= 3; ++h) {
    for (int w = 1; w <= 3; ++w) {
      int states = 1;
      for (int j = 0; j < h * w; ++j) {
        states *= 3;
      }
      int best[7][7]{};
      for (int m = 0; m < states; ++m) {
        std::vector<int> a(h * w);
        int z = m;
        for (auto &v : a) {
          v = z % 3;
          z /= 3;
        }
        int I = 0, E = 0, val = 0;
        for (int i = 0; i < h * w; ++i) {
          if (!a[i]) {
            continue;
          }
          I += a[i] == 1;
          E += a[i] == 2;
          int count = 0;
          for (int j = 0; j < h * w; ++j) {
            if (a[j] && std::abs(i / w - j / w) + std::abs(i % w - j % w) == 1) {
              ++count;
            }
          }
          val += a[i] == 1 ? 120 - 30 * count : 40 + 20 * count;
        }
        if (I <= 6 && E <= 6) {
          best[I][E] = std::max(best[I][E], val);
        }
      }
      for (int i = 0; i <= std::min(6, h * w); ++i) {
        for (int e = 0; e <= std::min(6, h * w); ++e) {
          if (i) {
            best[i][e] = std::max(best[i][e], best[i - 1][e]);
          }
          if (e) {
            best[i][e] = std::max(best[i][e], best[i][e - 1]);
          }
          test(two_type_neighbor_happiness(h, w, i, e) == best[i][e]);
        }
      }
    }
  }
  for (int mask = 0; mask < 256; ++mask) {
    std::set<std::string> rules;
    std::vector<std::string> v;
    for (int t = 0; t < 8; ++t) {
      std::string tile;
      for (int j = 0; j < 3; ++j) {
        tile += (t & (4 >> j)) ? 'B' : 'A';
      }
      if (mask >> t & 1) {
        rules.insert(tile);
        v.push_back(tile);
      }
    }
    for (int bits = 0; bits < 8; ++bits) {
      std::string bottom;
      for (int k = 0; k < 3; ++k) {
        bottom += (bits >> k & 1) ? 'B' : 'A';
      }
      bool ok = false;
      for (char x : std::string("AB")) {
        for (char y : std::string("AB")) {
          for (char z : std::string("AB")) {
            if (rules.count(bottom.substr(0, 2) + x) && rules.count(bottom.substr(1) + y) &&
                rules.count(std::string{x, y, z})) {
              ok = true;
            }
          }
        }
      }
      auto path = color_pyramid_stack(bottom, v);
      test(bool(path) == ok);
      if (path) {
        test(path->size() == 3 && path->front() == bottom);
        for (int r = 0; r < 2; ++r) {
          for (int j = 0; j < 2 - r; ++j) {
            test(rules.count((*path)[r].substr(j, 2) + (*path)[r + 1][j]));
          }
        }
      }
    }
  }
  for (int h = 1; h <= 3; ++h) {
    for (int w = 1; w <= 3; ++w) {
      for (int bits = 0; bits < (1 << h * w); ++bits) {
        std::vector<std::string> a(h, std::string(w, '#'));
        for (int i = 0; i < h * w; ++i) {
          if (bits >> i & 1) {
            a[i / w][i % w] = '.';
          }
        }
        for (int d = 1; d <= 4; ++d) {
          auto dfs = [&](auto &&self, int r, int c, bool used) -> int {
            if (a[r][c] == '#') {
              return 0;
            }
            int n = (r == 0);
            for (int x = 0; x < w; ++x) {
              if (!used && x != c && std::abs(c - x) <= d) {
                n += self(self, r, x, true);
              }
              if (r > 0 && (x - c) * (x - c) + 1 <= d * d) {
                n += self(self, r - 1, x, false);
              }
            }
            return n;
          };
          int tot = 0;
          for (int c = 0; c < w; ++c) {
            tot += dfs(dfs, h - 1, c, false);
          }
          test(row_hold_climbing_routes(a, d) == unsigned(tot));
          test(row_hold_climbing_routes(a, d, 7) == unsigned(tot % 7));
        }
      }
    }
  }
  auto must_throw = [&](auto f) {
    bool thrown = false;
    try {
      f();
    } catch (std::exception &) {
      thrown = true;
    }
    test(thrown);
  };
  must_throw([] { suffix_command_survival(2, 2, {0, 0}, "A"); });
  must_throw([] { simultaneous_sliding_piece_plans({"rook", "rook"}, {{2, 2}, {2, 2}}); });
  must_throw([] { two_type_neighbor_happiness(3, 3, -1, 2); });
  must_throw([] { color_pyramid_stack("AX", {}); });
  must_throw([] { row_hold_climbing_routes({"."}, 1, 0); });
  test(!orthogonal_grid_graph_layout(3, {{0, 1}, {0, 1}}));
  std::cout << checks << " independent grid checks\n";
}
