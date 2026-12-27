#include "../daily/algorithm/TwoColorKnightHole.hpp"
#include "../daily/algorithm/ColorWheelMonocycle.hpp"
#include "../daily/algorithm/EqualConnectedDistricts.hpp"
#include "../daily/algorithm/GoAreaTerritoryScore.hpp"
#include "../daily/algorithm/CyclicDominanceRounds.hpp"
#include "../daily/algorithm/RightWallVisitProfile.hpp"
#include "../daily/algorithm/EdgeWarningExplorers.hpp"
#include "../daily/algorithm/TriangularFieldCenters.hpp"
#include "../daily/algorithm/CenteredUniformSquareIndex.hpp"
#include "../daily/algorithm/PalaceGeneralEscapes.hpp"
#include <iostream>
#include <array>
#include <numeric>
#include <cassert>
#include <random>
#include <set>
using namespace eez::daily::board;
int checks;
void test(bool x) {
  assert(x);
  ++checks;
}
int main() {
  std::mt19937 g(408451);
  Bits goal;
  for (auto s : {"11111", "01111", "00 11", "00001", "00000"}) {
    goal.emplace_back(s);
  }
  std::map<Bits, int> dist{{goal, 0}};
  std::vector<Bits> q{goal};
  for (std::size_t i = 0; i < q.size(); ++i) {
    Bits a = q[i];
    int dep = dist[a];
    if (dep >= 4) {
      continue;
    }
    Cell v{-1, -1};
    for (int r = 0; r < 5; ++r) {
      for (int c = 0; c < 5; ++c) {
        if (a[r][c] == ' ') {
          v = {r, c};
        }
      }
    }
    for (auto dr : {-2, -1, 1, 2}) {
      for (auto dc : {-2, -1, 1, 2}) {
        if (std::abs(dr) + std::abs(dc) == 3) {
          Cell t{v.r + dr, v.c + dc};
          if (t.r >= 0 && t.r < 5 && t.c >= 0 && t.c < 5) {
            std::swap(a[v.r][v.c], a[t.r][t.c]);
            if (dist.emplace(a, dep + 1).second) {
              q.push_back(a);
            }
            std::swap(a[v.r][v.c], a[t.r][t.c]);
          }
        }
      }
    }
  }
  for (auto &[a, d] : dist) {
    test(two_color_knight_hole(a, goal, 4) == d);
    if (d) {
      test(!two_color_knight_hole(a, goal, d - 1));
    }
  }
  using S = std::array<int, 3>;
  for (int t = 0; t < 250; ++t) {
    int h = 1 + g() % 4, w = 1 + g() % 4, n = h * w, C = 1 + g() % 3;
    Bits b(h, std::string(w, '.'));
    for (auto &r : b) {
      for (char &x : r) {
        if (g() % 4 == 0) {
          x = '#';
        }
      }
    }
    int src = g() % n, dst = g() % n, dir = g() % 4, initial = g() % C, target = g() % C;
    b[src / w][src % w] = b[dst / w][dst % w] = '.';
    std::set<S> seen{{src, dir, initial}}, cur = seen;
    int ref = -1;
    for (int time = 0; !cur.empty(); ++time) {
      std::set<S> next;
      for (auto a : cur) {
        int p = a[0], d = a[1], c = a[2];
        if (p == dst && c == target) {
          ref = time;
          break;
        }
        for (int turn : {-1, 0, 1}) {
          S v = a;
          if (turn) {
            v[1] = (d + turn + 4) % 4;
          } else {
            int i = p / w + detail::dr[d], j = p % w + detail::dc[d];
            if (i < 0 || i >= h || j < 0 || j >= w || b[i][j] == '#') {
              continue;
            }
            v[0] = i * w + j;
            v[2] = (c + 1) % C;
          }
          if (seen.insert(v).second) {
            next.insert(v);
          }
        }
      }
      if (ref >= 0) {
        break;
      }
      cur.swap(next);
    }
    test(color_wheel_monocycle(b, {src / w, src % w}, {dst / w, dst % w}, C, dir, initial, target)
             .value_or(-1) == ref);
  }
  for (int t = 0; t < 350; ++t) {
    int h = 1 + g() % 6, w = 1 + g() % 7, n = h * w, k = 1 + g() % 5;
    Matrix a(h, std::vector<int>(w));
    Bits bg(h, std::string(w, '.'));
    for (int i = 0; i < n; ++i) {
      a[i / w][i % w] = g() % k;
      bg[i / w][i % w] = "XO."[g() % 3];
    }
    std::vector<int> parent(n);
    std::iota(parent.begin(), parent.end(), 0);
    auto root = [&](int v) {
      while (v != parent[v]) {
        v = parent[v];
      }
      return v;
    };
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < i; ++j) {
        if (a[i / w][i % w] == a[j / w][j % w] &&
            std::abs(i / w - j / w) + std::abs(i % w - j % w) == 1) {
          parent[root(i)] = root(j);
        }
      }
    }
    auto au = equal_connected_districts(a, k);
    bool good = true;
    for (int c = 0; c < k; ++c) {
      int num = 0;
      std::set<int> components;
      for (int i = 0; i < n; ++i) {
        if (a[i / w][i % w] == c) {
          ++num;
          components.insert(root(i));
        }
      }
      test(au.area[c] == num && au.components[c] == int(components.size()));
      good &= num * k == n && components.size() == 1;
    }
    test(good == au.equal_connected);
    auto z = go_area_territory_score(bg);
    int B = 0, W = 0;
    for (int p = 0; p < n; ++p) {
      char own = bg[p / w][p % w];
      if (own == '.') {
        std::set<int> space{p};
        std::set<char> border;
        bool more = true;
        while (more) {
          more = false;
          for (int i = 0; i < n; ++i) {
            if (space.contains(i)) {
              for (int j = 0; j < n; ++j) {
                if (std::abs(i / w - j / w) + std::abs(i % w - j % w) == 1) {
                  if (bg[j / w][j % w] == '.') {
                    more |= space.insert(j).second;
                  } else {
                    border.insert(bg[j / w][j % w]);
                  }
                }
              }
            }
          }
        }
        if (border.size() == 1) {
          own = *border.begin();
        }
      }
      test(own == z.owners[p / w][p % w]);
      B += own == 'X';
      W += own == 'O';
    }
    test(z.black == B && z.white == W && z.neutral == n - B - W);
    int steps = g() % 6;
    auto c = cyclic_dominance_rounds(a, k, steps);
    Matrix slow = a;
    int changed = 0;
    for (int ti = 0; ti < steps; ++ti) {
      Matrix next = slow;
      for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
          if (std::abs(i / w - j / w) + std::abs(i % w - j % w) == 1 &&
              (slow[i / w][i % w] + 1) % k == slow[j / w][j % w]) {
            next[j / w][j % w] = slow[i / w][i % w];
          }
        }
      }
      if (next == slow) {
        break;
      }
      ++changed;
      slow = next;
    }
    test(c.board == slow && c.changing_rounds == changed);
    auto idx = centered_uniform_square_index(bg);
    for (int p = 0; p < n; ++p) {
      int rad = 0, r = p / w, c2 = p % w;
      while (r - rad >= 0 && r + rad < h && c2 - rad >= 0 && c2 + rad < w) {
        bool ok = true;
        for (int i = r - rad; i <= r + rad; ++i) {
          for (int j = c2 - rad; j <= c2 + rad; ++j) {
            ok &= bg[i][j] == bg[r][c2];
          }
        }
        if (!ok) {
          break;
        }
        ++rad;
      }
      test(idx[r][c2] == 2 * rad - 1);
    }
  }
  for (int m = 0; m < 512; ++m) {
    for (int init = 0; init < 4; ++init) {
      Bits b(3, std::string(3, '0'));
      int s = 4;
      for (int i = 0; i < 9; ++i) {
        if (i != s && (m >> i & 1)) {
          b[i / 3][i % 3] = '1';
        }
      }
      Matrix e(3, std::vector<int>(3));
      int p = s, d = init;
      std::set<std::pair<int, int>> seen;
      WallWalkEnd end = WallWalkEnd::cycle;
      while (seen.emplace(p, d).second) {
        int best = -1, nxt = -1;
        for (int v = 0; v < 9; ++v) {
          if (b[v / 3][v % 3] == '0' && std::abs(p / 3 - v / 3) + std::abs(p % 3 - v % 3) == 1) {
            int dir2 = v / 3 < p / 3   ? 0
                       : v % 3 > p % 3 ? 1
                       : v / 3 > p / 3 ? 2
                                       : 3,
                rel = (dir2 - d + 4) % 4;
            int rank = rel == 1 ? 4 : rel == 0 ? 3 : rel == 3 ? 2 : 1;
            if (rank > best) {
              best = rank;
              nxt = v;
            }
          }
        }
        if (nxt < 0) {
          end = WallWalkEnd::isolated;
          break;
        }
        d = nxt / 3 < p / 3 ? 0 : nxt % 3 > p % 3 ? 1 : nxt / 3 > p / 3 ? 2 : 3;
        p = nxt;
        ++e[p / 3][p % 3];
        if (p == s) {
          end = WallWalkEnd::returned;
          break;
        }
      }
      auto z = right_wall_visit_profile(b, {1, 1}, init);
      test(z.end == end && z.entries == e);
    }
  }
  for (int t = 0; t < 200; ++t) {
    int h = 1 + g() % 4, w = 1 + g() % 5;
    std::vector<EdgeExplorer> v;
    std::vector<EdgeExplorerEnd> ref;
    std::vector<bool> edge(h * w);
    for (int j = 0; j < 10; ++j) {
      int i = g() % h, c = g() % w, d = g() % 4;
      std::string s(1 + g() % 18, 'F');
      for (char &x : s) {
        x = "FLR"[g() % 3];
      }
      v.push_back({{i, c}, d, s});
      bool lost = false;
      for (char x : s) {
        if (x == 'L') {
          d = (d + 3) % 4;
        } else if (x == 'R') {
          d = (d + 1) % 4;
        } else {
          int nr = i - (d == 0) + (d == 2), nc = c - (d == 3) + (d == 1);
          if (nr < 0 || nc < 0 || nr >= h || nc >= w) {
            if (!edge[i * w + c]) {
              edge[i * w + c] = true;
              lost = true;
              break;
            }
          } else {
            i = nr;
            c = nc;
          }
        }
      }
      ref.push_back({{i, c}, d, lost});
    }
    auto a = edge_warning_explorers(h, w, v);
    for (int j = 0; j < 10; ++j) {
      test(a[j].lost == ref[j].lost && a[j].dir == ref[j].dir && a[j].position == ref[j].position);
    }
  }
  long double ht = std::sqrt(3.L) / 2;
  int id = 0;
  for (int r = 0; r < 45; ++r) {
    for (int j = 0; j <= 2 * r; ++j, ++id) {
      long double x = .5L * (j - r), a = r * ht, b = (r + 1) * ht,
                  expect = ((j % 2 == 0) ? (a + 2 * b) : (2 * a + b)) / 3;
      auto p = triangular_field_center(id);
      test(std::abs(p.x - x) + std::abs(p.y - expect) < 1e-12L);
      if (j) {
        test(std::abs(triangular_field_distance(id, id - 1) - 1 / std::sqrt(3.L)) < 1e-12L);
      }
    }
  }
  for (int t = 0; t < 500; ++t) {
    Cell s{int(g() % 3), 3 + int(g() % 3)}, king{7 + int(g() % 3), 3 + int(g() % 3)};
    std::vector<PalacePiece> red{{'G', king}};
    std::set<int> occupied{s.r * 9 + s.c, king.r * 9 + king.c};
    int cap = g() % 8;
    while (int(red.size()) <= cap) {
      int i = g() % 90;
      if (occupied.insert(i).second) {
        red.push_back({"HRC" [g() % 3], { i / 9, i % 9 }});
      }
    }
    std::set<int> expected;
    auto marked = [&](Cell q) {
      bool occ[10][9]{};
      for (auto z : red) {
        if (z.at != q) {
          occ[z.at.r][z.at.c] = true;
        }
      }
      for (auto z : red) {
        Cell a = z.at;
        if (a == q) {
          continue;
        }
        if (z.type == 'H') {
          for (int r = -2; r <= 2; ++r) {
            for (int c = -2; c <= 2; ++c) {
              if (std::abs(r) * std::abs(c) == 2 && a.r + r == q.r && a.c + c == q.c) {
                int lr = a.r + (std::abs(r) == 2 ? (r > 0 ? 1 : -1) : 0),
                    lc = a.c + (std::abs(c) == 2 ? (c > 0 ? 1 : -1) : 0);
                if (!occ[lr][lc]) {
                  return true;
                }
              }
            }
          }
        } else {
          for (int dir = 0; dir < 4; ++dir) {
            if (z.type == 'G' && (dir & 1)) {
              continue;
            }
            int nr = a.r, nc = a.c, stops = 0;
            for (;;) {
              nr += detail::dr[dir];
              nc += detail::dc[dir];
              if (nr < 0 || nr >= 10 || nc < 0 || nc >= 9) {
                break;
              }
              if (Cell{nr, nc} == q && stops == (z.type == 'C')) {
                return true;
              }
              stops += occ[nr][nc];
            }
          }
        }
      }
      return false;
    };
    for (int i = 0; i < 3; ++i) {
      for (int j = 3; j <= 5; ++j) {
        if (std::abs(i - s.r) + std::abs(j - s.c) == 1 && !marked({i, j})) {
          expected.insert(i * 9 + j);
        }
      }
    }
    if (s.c == king.c) {
      bool clear = true;
      for (auto z : red) {
        if (z.type != 'G' && z.at.c == s.c && z.at.r > s.r && z.at.r < king.r) {
          clear = false;
        }
      }
      if (clear) {
        expected.insert(king.r * 9 + king.c);
      }
    }
    auto ans = palace_general_escapes(s, red);
    std::set<int> got;
    for (auto x : ans) {
      got.insert(x.r * 9 + x.c);
    }
    test(got == expected && got.size() == ans.size());
  }
  std::cout << checks << " independent grid comparisons\n";
}
