#include "../daily/algorithm/TimedIntersectionCorners.hpp"
#include "../daily/algorithm/RecedingCavePaddling.hpp"
#include "../daily/algorithm/TwoByTwoPatternTiling.hpp"
#include "../daily/algorithm/OneClickMineLayout.hpp"
#include "../daily/algorithm/IncreasingSpiralShortcuts.hpp"
#include "../daily/algorithm/RoundedDiskRasterGap.hpp"
#include "../daily/algorithm/ExactExitArrowDesign.hpp"
#include "../daily/algorithm/ShortestMazeLoot.hpp"
#include "../daily/algorithm/WeightedWordSubgridDensity.hpp"
#include "../daily/algorithm/StackedFilledTriangles.hpp"
#include <iostream>
#include <set>
using namespace eez::daily::board;
using std::cin;
using std::cout;
Matrix matrix(int h, int w) {
  Matrix a(h, std::vector<int>(w));
  for (auto &row : a) {
    for (auto &x : row) {
      cin >> x;
    }
  }
  return a;
}
Bits rows(int h) {
  Bits a(h);
  for (auto &r : a) {
    cin >> r;
  }
  return a;
}
bool click(const Bits &a, int m) {
  int h = a.size(), w = a[0].size(), p = -1, mines = 0;
  for (int i = 0; i < h * w; ++i) {
    char x = a[i / w][i % w];
    if (x == 'c') {
      if (p != -1) {
        return false;
      }
      p = i;
    } else if (x == '*') {
      ++mines;
    } else if (x != '.') {
      return false;
    }
  }
  if (p == -1 || mines != m) {
    return false;
  }
  std::set<int> seen{p};
  std::vector<int> q{p};
  for (std::size_t t = 0; t < q.size(); ++t) {
    int v = q[t];
    std::vector<int> near;
    bool iszero = true;
    for (int r = std::max(0, v / w - 1); r < std::min(h, v / w + 2); ++r) {
      for (int c = std::max(0, v % w - 1); c < std::min(w, v % w + 2); ++c) {
        near.push_back(r * w + c);
        if (a[r][c] == '*') {
          iszero = false;
        }
      }
    }
    if (iszero) {
      for (int i : near) {
        if (seen.insert(i).second) {
          q.push_back(i);
        }
      }
    }
  }
  return int(seen.size()) == h * w - m;
}
bool escape(const Bits &a, int k) {
  int h = a.size(), w = a[0].size(), good = 0;
  for (int i = 0; i < h * w; ++i) {
    int r = i / w, c = i % w;
    std::set<std::pair<int, int>> seen;
    while (r >= 0 && c >= 0 && r < h && c < w && seen.emplace(r, c).second) {
      char x = a[r][c];
      auto d = std::string("NESW").find(x);
      if (d == std::string::npos) {
        return false;
      }
      r += detail::dr[d];
      c += detail::dc[d];
    }
    if (r < 0 || c < 0 || r >= h || c >= w) {
      ++good;
    }
  }
  return good == k;
}
bool spiral(int n, int k, const std::vector<std::pair<int, int>> &p) {
  Matrix a(n, std::vector<int>(n, -1));
  std::vector<Cell> cells(n * n + 1);
  int r = 0, c = 0, d = 1;
  for (int i = 1; i <= n * n; ++i) {
    cells[i] = {r, c};
    a[r][c] = i;
    int y = r + detail::dr[d], x = c + detail::dc[d];
    if (y < 0 || x < 0 || y >= n || x >= n || a[y][x] != -1) {
      d = (d + 1) % 4;
    }
    r += detail::dr[d];
    c += detail::dc[d];
  }
  int prev = 1, steps = n * n - 1;
  for (auto [u, v] : p) {
    if (u < prev || u >= v || v > n * n) {
      return false;
    }
    auto b = cells[u], e = cells[v];
    if (std::abs(b.r - e.r) + std::abs(b.c - e.c) != 1) {
      return false;
    }
    steps -= v - u - 1;
    prev = v;
  }
  return steps == k;
}
int main(int ac, char **av) {
  if (ac != 2) {
    return 2;
  }
  std::string n = av[1];
  int h, w, k;
  if (n == "pixelated_circle") {
    cin >> k;
    cout << rounded_disk_raster_gap(k);
  } else if (n == "spiraling_into_control") {
    cin >> h >> k;
    std::string s;
    cin >> s;
    auto p = increasing_spiral_shortcuts(h, k);
    if (s == "IMPOSSIBLE") {
      if (!p) {
        cout << "OK";
      }
    } else {
      int cnt = std::stoi(s);
      std::vector<std::pair<int, int>> official(cnt);
      for (auto &v : official) {
        cin >> v.first >> v.second;
      }
      if (p && spiral(h, k, official) && spiral(h, k, *p)) {
        cout << "OK";
      }
    }
  } else if (n == "tide_goes_in_tide_goes_out") {
    cin >> k >> h >> w;
    auto a = matrix(h, w), b = matrix(h, w);
    auto p = receding_cave_paddling(k, a, b);
    if (p) {
      cout << *p;
    }
  } else {
    cin >> h >> w;
    if (n == "crossing_the_road") {
      std::vector<std::vector<CornerSignal>> g(h, std::vector<CornerSignal>(w));
      for (auto &row : g) {
        for (auto &s : row) {
          cin >> s.north_south >> s.east_west >> s.phase;
        }
      }
      cout << timed_intersection_corners(g);
    } else if (n == "square_tiles") {
      auto a = rows(h), bits = a;
      for (auto &row : bits) {
        for (char &x : row) {
          x = x == '#' ? '1' : '0';
        }
      }
      auto p = two_by_two_pattern_tiling(bits);
      if (!p) {
        cout << "Impossible";
      } else {
        for (auto [r, c] : *p) {
          a[r][c] = a[r + 1][c + 1] = '/';
          a[r][c + 1] = a[r + 1][c] = '\\';
        }
        for (auto &row : a) {
          cout << row << '\n';
        }
      }
    } else if (n == "minesweeper_master") {
      cin >> k;
      auto p = one_click_mine_layout(h, w, k);
      std::string s;
      cin >> s;
      if (s == "Impossible") {
        if (!p) {
          cout << "OK";
        }
      } else {
        auto a = rows(h - 1);
        a.insert(a.begin(), s);
        if (p && click(*p, k) && click(a, k)) {
          cout << "OK";
        }
      }
    } else if (n == "grid_escape") {
      cin >> k;
      auto p = exact_exit_arrow_design(h, w, k);
      std::string v;
      cin >> v;
      if (v == "IMPOSSIBLE") {
        if (!p) {
          cout << "OK";
        }
      } else {
        auto ref = rows(h);
        if (p && escape(ref, k) && escape(*p, k)) {
          cout << "OK";
        }
      }
    } else if (n == "dragon_maze") {
      Cell s, t;
      cin >> s.r >> s.c >> t.r >> t.c;
      auto a = shortest_maze_loot(matrix(h, w), s, t);
      if (a) {
        cout << a->reward;
      } else {
        cout << "Mission Impossible.";
      }
    } else if (n == "funniest_word_search") {
      cin >> k;
      auto a = rows(h), words = rows(k);
      auto z = weighted_word_subgrid_density(a, words);
      cout << z.numerator << '/' << z.denominator << ' ' << z.count;
    } else if (n == "christmas_tree") {
      cin >> k;
      auto a = rows(h);
      for (auto &row : a) {
        for (char &x : row) {
          x = x == '#' ? '1' : '0';
        }
      }
      cout << stacked_filled_triangles(a, k);
    } else {
      return 2;
    }
  }
}
