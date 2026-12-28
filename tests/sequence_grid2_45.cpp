#include "../daily/algorithm/NthTogglingGridWalk.hpp"
#include "../daily/algorithm/RepeatingFramePalette.hpp"
#include "../daily/algorithm/UnstackAndPileCubes.hpp"
#include "../daily/algorithm/MaxMonotoneDecimalWord.hpp"
#include "../daily/algorithm/AlternatingFootCliff.hpp"
#include "../daily/algorithm/RelativeTurnOverrideRoute.hpp"
#include "../daily/algorithm/EdgeAttachedSquareArtwork.hpp"
#include "../daily/algorithm/StackedPieceMassAudit.hpp"
#include "../daily/algorithm/TargetColorFloodFive.hpp"
#include "../daily/algorithm/HorizontalRunFallScore.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace eez::daily::board;
int checks;
void ck(bool b) {
  assert(b);
  ++checks;
}
int main() {
  std::mt19937 gen(45281);
  auto R = [&](int n) { return int(gen() % n); };
  for (int k = 0; k < 700; ++k) {
    int h = 1 + R(4), w = 1 + R(5);
    Bits b(h, std::string(w, '0'));
    for (auto &r : b) {
      for (char &x : r) {
        x += R(2);
      }
    }
    auto a = b;
    for (int n = 1; n <= 18; ++n) {
      Cell p{0, 0};
      std::vector<Cell> path;
      while (p.r < h && p.c < w) {
        path.push_back(p);
        char &x = a[p.r][p.c];
        if (x == '0') {
          x = '1';
          ++p.r;
        } else {
          x = '0';
          ++p.c;
        }
      }
      auto z = nth_toggling_grid_walk(b, n);
      ck(z.exit == p && z.path == path);
    }
  }
  for (int h = 1; h <= 16; ++h) {
    for (int w = 1; w <= 17; ++w) {
      for (int k = 1; k <= 6; ++k) {
        RepeatingFramePalette z(h, w, k);
        std::vector<std::int64_t> s(k);
        for (int dep = 0; 2 * dep < std::min(h, w); ++dep) {
          for (int r = dep; r < h - dep; ++r) {
            for (int c = dep; c < w - dep; ++c) {
              if (r == dep || r == h - 1 - dep || c == dep || c == w - 1 - dep) {
                ck(z.color({r, c}) == dep % k);
                ++s[dep % k];
              }
            }
          }
        }
        ck(s == z.counts());
      }
    }
  }
  for (int t = 0; t < 200; ++t) {
    int n = 1 + R(12);
    UnstackAndPileCubes z(n);
    std::vector<std::vector<int>> s;
    for (int i = 0; i < n; ++i) {
      s.push_back({i});
    }
    auto find = [&](int x) {
      for (int i = 0; i < int(s.size()); ++i) {
        for (int j = 0; j < int(s[i].size()); ++j) {
          if (s[i][j] == x) {
            return std::pair{i, j};
          }
        }
      }
      return std::pair{-1, -1};
    };
    for (int i = 0; i < 100; ++i) {
      int a = R(n), b = R(n + 1) - 1;
      z.move(a, b);
      auto [u, j] = find(a);
      auto [v, l] = find(b);
      if (!(a == b || (b == -1 && j == 0) || (u == v && j > l))) {
        std::vector<int> ab(s[u].begin() + j + 1, s[u].end());
        s[u].resize(j);
        for (int x : ab) {
          s.push_back({x});
        }
        if (b < 0) {
          s.push_back({a});
        } else {
          s[find(b).first].push_back(a);
        }
        std::erase_if(s, [](auto const &x) { return x.empty(); });
      }
      auto p = z.piles(), q = s;
      std::sort(p.begin(), p.end());
      std::sort(q.begin(), q.end());
      ck(p == q);
    }
  }
  for (int t = 0; t < 1800; ++t) {
    int h = 1 + R(4), w = 1 + R(4);
    Bits b(h, std::string(w, '.'));
    for (auto &r : b) {
      for (auto &c : r) {
        if (R(4)) {
          c = char('0' + R(10));
        }
      }
    }
    int best = -1;
    auto dfs = [&](auto &&self, int r, int c, int x) -> void {
      if (r >= h || c >= w || b[r][c] == '.') {
        return;
      }
      x = x * 10 + (b[r][c] - '0');
      best = std::max(best, x);
      self(self, r + 1, c, x);
      self(self, r, c + 1, x);
    };
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        dfs(dfs, r, c, 0);
      }
    }
    auto z = max_monotone_decimal_word(b);
    ck(best < 0 ? !z : z == std::to_string(best));
  }
  for (int t = 0; t < 650; ++t) {
    int h = 1 + R(4), w = 2 + R(3), n = h * w;
    Bits b(h, std::string(w, 'X'));
    for (auto &r : b) {
      for (auto &v : r) {
        if (R(4)) {
          v = char('1' + R(9));
        }
      }
    }
    b[h - 1][0] = 'S';
    b[0][w - 1] = 'T';
    std::vector<int> d(2 * n, 99999);
    d[2 * ((h - 1) * w)] = d[2 * ((h - 1) * w) + 1] = 0;
    for (int pass = 0; pass < 2 * n; ++pass) {
      for (int u = 0; u < n; ++u) {
        for (int v = 0; v < n; ++v) {
          if (b[v / w][v % w] == 'X' || b[u / w][u % w] == 'X' || u % w == v % w ||
              std::abs(u / w - v / w) + std::abs(u % w - v % w) > 3) {
            continue;
          }
          int src = 2 * u + (u % w > v % w), dst = 2 * v + (u % w < v % w);
          char x = b[v / w][v % w];
          d[dst] = std::min(d[dst], d[src] + (x <= '9' ? x - '0' : 0));
        }
      }
    }
    ck(alternating_foot_cliff(b).value_or(99999) == std::min(d[2 * (w - 1)], d[2 * (w - 1) + 1]));
  }
  for (int t = 0; t < 500; ++t) {
    int h = 1 + R(4), w = 1 + R(4), n = h * w, s = R(n), e = R(n), d0 = R(4);
    Matrix a(h, std::vector<int>(w));
    for (auto &r : a) {
      for (auto &v : r) {
        v = R(5);
      }
    }
    std::array<int, 4> cost{};
    for (int &v : cost) {
      v = R(7);
    }
    std::vector<int> d(4 * n, 99999);
    d[4 * s + d0] = 0;
    for (int pass = 0; pass < 4 * n; ++pass) {
      for (int p = 0; p < n; ++p) {
        for (int v = 0; v < n; ++v) {
          int rr = v / w - p / w, cc = v % w - p % w;
          if (std::abs(rr) + std::abs(cc) != 1) {
            continue;
          }
          int f = rr == -1 ? 0 : cc == 1 ? 1 : rr == 1 ? 2 : 3;
          for (int u = 0; u < 4; ++u) {
            int rot = (f + 4 - u) % 4;
            d[v * 4 + f] =
                std::min(d[v * 4 + f], d[p * 4 + u] + (rot == a[p / w][p % w] ? 0 : cost[rot]));
          }
        }
      }
    }
    ck(relative_turn_override_route(a, {s / w, s % w}, {e / w, e % w}, d0, cost) ==
       *std::min_element(d.begin() + 4 * e, d.begin() + 4 * e + 4));
  }
  for (int t = 0; t < 2000; ++t) {
    std::vector<std::pair<int, int>> ops;
    std::vector<Cell> v{{0, 0}};
    constexpr int dr[] = {0, 1, 0, -1}, dc[] = {-1, 0, 1, 0};
    int h = 1, w = 1, n = 1 + R(12);
    bool ok = true;
    for (int i = 1; i < n; ++i) {
      int j = R(i), d = R(4);
      ops.emplace_back(j, d);
      Cell p{v[j].r + dr[d], v[j].c + dc[d]};
      for (auto q : v) {
        ok &= q != p;
        h = std::max(h, 1 + std::abs(q.r - p.r));
        w = std::max(w, 1 + std::abs(q.c - p.c));
      }
      v.push_back(p);
    }
    auto z = edge_attached_square_artwork(ops);
    ck(ok ? (z && z->tiles == v && z->height == h && z->width == w) : !z);
  }
  for (int t = 0; t < 1000; ++t) {
    int h = 1 + R(8), w = 1 + R(8);
    Bits b(h, std::string(w, '.'));
    std::vector<std::pair<int, int>> span;
    for (int r = 0; r < h; ++r) {
      int pivot = r ? span.back().first + R(span.back().second - span.back().first) : R(w),
          l = R(pivot + 1), e = pivot + 1 + R(w - pivot);
      span.emplace_back(l, e);
      for (int c = l; c < e; ++c) {
        b[r][c] = char('A' + r);
      }
    }
    bool good = true;
    auto z = stacked_piece_mass_audit(b);
    for (int r = 0; r < h; ++r) {
      auto [l, e] = span[r];
      if (r + 1 < h) {
        l = std::max(l, span[r + 1].first);
        e = std::min(e, span[r + 1].second);
      }
      int mass = 0, sum = 0;
      for (int u = 0; u <= r; ++u) {
        for (int c = span[u].first; c < span[u].second; ++c) {
          ++mass;
          sum += 2 * c + 1;
        }
      }
      bool stable = 2 * l * mass < sum && sum < 2 * e * mass;
      ck(z.pieces[r].mass == mass && z.pieces[r].twice_moment == sum &&
         z.pieces[r].stable == stable);
      good &= stable;
    }
    ck(z.stable == good);
  }
  auto component = [](const Matrix &g) {
    int h = g.size(), w = g.front().size();
    std::set<int> a{0};
    for (int round = 0; round < h * w; ++round) {
      for (int p = 0; p < h * w; ++p) {
        if (g[p / w][p % w] == g[0][0]) {
          for (int q : a) {
            if (std::abs(p / w - q / w) + std::abs(p % w - q % w) == 1) {
              a.insert(p);
              break;
            }
          }
        }
      }
    }
    return a;
  };
  for (int t = 0; t < 20; ++t) {
    int h = 1 + R(2), w = 1 + R(3), target = 1 + R(6);
    Matrix a(h, std::vector<int>(w));
    for (auto &r : a) {
      for (auto &x : r) {
        x = 1 + R(6);
      }
    }
    auto paint = [&](Matrix b, int c) {
      for (int p : component(b)) {
        b[p / w][p % w] = c;
      }
      return b;
    };
    int best = 0;
    auto dfs = [&](auto &&self, const Matrix &b, int d) -> void {
      if (d == 4) {
        best = std::max(best, int(component(paint(b, target)).size()));
      } else {
        for (int c = 1; c <= 6; ++c) {
          self(self, paint(b, c), d + 1);
        }
      }
    };
    dfs(dfs, a, 0);
    auto z = target_color_flood_five(a, target);
    for (int c : z.colors) {
      a = paint(a, c);
    }
    ck(z.cells == best && a[0][0] == target && int(component(a).size()) == best);
  }
  for (int t = 0; t < 2000; ++t) {
    int h = 1 + R(6), w = 1 + R(6), k = 1 + R(4);
    Matrix a(h, std::vector<int>(w));
    for (auto &r : a) {
      for (auto &v : r) {
        v = 1 + R(4);
      }
    }
    auto ans = horizontal_run_fall_score(a, k);
    long long sum = 0;
    std::vector<std::int64_t> scores;
    for (;;) {
      Matrix dead(h, std::vector<int>(w));
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c + k <= w; ++c) {
          if (a[r][c] && std::count(a[r].begin() + c, a[r].begin() + c + k, a[r][c]) == k) {
            std::fill(dead[r].begin() + c, dead[r].begin() + c + k, 1);
          }
        }
      }
      int gain = 0;
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
          if (dead[r][c]) {
            gain += a[r][c];
            a[r][c] = 0;
          }
        }
      }
      if (!gain) {
        break;
      }
      sum += gain;
      scores.push_back(gain);
      for (int i = 0; i < h; ++i) {
        for (int r = 1; r < h; ++r) {
          for (int c = 0; c < w; ++c) {
            if (!a[r][c]) {
              std::swap(a[r - 1][c], a[r][c]);
            }
          }
        }
      }
    }
    ck(ans.board == a && ans.rounds == scores && ans.total == sum);
  }
  std::cout << checks << " independent grid checks passed\n";
}
