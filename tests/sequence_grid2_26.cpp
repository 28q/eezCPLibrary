#include "../daily/algorithm/MazeDiameterWitness.hpp"
#include "../daily/algorithm/AlternatingRookDigitWords.hpp"
#include "../daily/algorithm/SkybridgeStairIndex.hpp"
#include "../daily/algorithm/RedPivotLineErasure.hpp"
#include "../daily/algorithm/MonotoneMarkedEdgeMoments.hpp"
#include "../daily/algorithm/OverwritingRookStream.hpp"
#include "../daily/algorithm/RowBandWindowCounts.hpp"
#include "../daily/algorithm/HexDiameterSubsetCount.hpp"
#include "../daily/algorithm/CornerTileCubeAssemblies.hpp"
#include "../daily/algorithm/ManhattanBudgetLatticePoints.hpp"
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int checks = 0;
void ck(bool x) {
  if (!x) {
    throw std::logic_error("comparison " + std::to_string(checks));
  }
  ++checks;
}
std::mt19937 g(12626);
int rd(int n) { return g() % n; }
int man(int i, int j, int w) { return std::abs(i % w - j % w) + std::abs(i / w - j / w); }
void diam() {
  for (int tt = 0; tt < 350; ++tt) {
    int h = 1 + rd(5), w = 1 + rd(5), n = h * w;
    Bits a(h, std::string(w, '0'));
    std::vector<std::vector<int>> d(n, std::vector<int>(n, 900));
    for (int i = 0; i < n; ++i) {
      a[i / w][i % w] += rd(2);
    }
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        if (a[i / w][i % w] == '0' && a[j / w][j % w] == '0' && man(i, j, w) <= 1) {
          d[i][j] = man(i, j, w);
        }
      }
    }
    for (int k = 0; k < n; ++k) {
      for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
          d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);
        }
      }
    }
    int mx = -1;
    for (auto &row : d) {
      for (int v : row) {
        if (v < 900) {
          mx = std::max(mx, v);
        }
      }
    }
    auto sol = maze_diameter_witness(a);
    ck(bool(sol) == (mx >= 0));
    if (sol) {
      ck(sol->length == mx && d[sol->a.r * w + sol->a.c][sol->b.r * w + sol->b.c] == mx);
    }
  }
}
void words() {
  for (int it = 0; it < 380; ++it) {
    int h = 1 + rd(3), w = 1 + rd(3), round = rd(4);
    Bits a(h, std::string(w, '0'));
    for (auto &row : a) {
      for (auto &x : row) {
        x += rd(4);
      }
    }
    std::set<std::string> reached;
    auto dfs = [&](auto &&self, int i, int step, std::string s) -> void {
      if (step == 2 * round) {
        reached.insert(s);
        return;
      }
      for (int j = 0; j < h * w; ++j) {
        if (step % 2 ? i % w == j % w : i / w == j / w) {
          self(self, j, step + 1, s + a[j / w][j % w]);
        }
      }
    };
    for (int i = 0; i < h * w; ++i) {
      dfs(dfs, i, 0, {});
    }
    std::uint32_t mod = 1 + rd(97);
    ck(alternating_rook_digit_words(a, round, mod) == reached.size() % mod);
  }
}
void stairs() {
  for (int it = 0; it < 160; ++it) {
    int h = 1 + rd(3), w = 1 + rd(4), V = 4, n = h * w * V;
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &x : row) {
        x = 1 + rd(V);
      }
    }
    SkybridgeStairIndex idx(a);
    for (int s = 0; s < n; ++s) {
      if (s % V < a[(s / V) / w][(s / V) % w]) {
        std::vector<int> d(n, 1000);
        d[s] = 0;
        std::deque<int> q{s};
        while (!q.empty()) {
          int t = q.front();
          q.pop_front();
          int i = t / V, l = t % V;
          for (int j = 0; j < n; ++j) {
            int k = j / V, z = j % V;
            if (z >= a[k / w][k % w]) {
              continue;
            }
            int cost = (k == i && std::abs(z - l) == 1) ? 1 : (z == l && man(i, k, w) == 1) ? 0 : 2;
            if (cost < 2 && d[j] > d[t] + cost) {
              d[j] = d[t] + cost;
              if (cost) {
                q.push_back(j);
              } else {
                q.push_front(j);
              }
            }
          }
        }
        for (int t = 0; t < n; ++t) {
          if (d[t] < 1000) {
            ck(idx.stairs({(s / V) / w, (s / V) % w}, s % V + 1, {(t / V) / w, (t / V) % w},
                          t % V + 1) == d[t]);
          }
        }
      }
    }
  }
}
void erasure() {
  for (int it = 0; it < 430; ++it) {
    int h = 1 + rd(4), w = 1 + rd(4);
    Bits a(h, std::string(w, 'B'));
    for (auto &row : a) {
      for (auto &x : row) {
        if (rd(2)) {
          x = 'R';
        }
      }
    }
    int n = h + w;
    std::vector<int> seen(1 << n);
    seen[0] = 1;
    int ans = 0;
    for (int mask = 0; mask < 1 << n; ++mask) {
      if (seen[mask]) {
        int area = 0;
        for (int i = 0; i < h; ++i) {
          for (int j = 0; j < w; ++j) {
            if ((mask >> i & 1) || (mask >> (h + j) & 1)) {
              ++area;
            } else if (a[i][j] == 'R') {
              seen[mask | (1 << i)] = 1;
              seen[mask | (1 << (h + j))] = 1;
            }
          }
        }
        ans = std::max(ans, area);
      }
    }
    auto sol = red_pivot_line_erasure(a);
    ck(ans == sol.white);
    for (auto [row, p] : sol.moves) {
      auto [r, c] = p;
      ck(a[r][c] == 'R');
      if (row) {
        std::fill(a[r].begin(), a[r].end(), 'W');
      } else {
        for (auto &z : a) {
          z[c] = 'W';
        }
      }
    }
    int area = 0;
    for (auto &row : a) {
      area += std::count(row.begin(), row.end(), 'W');
    }
    ck(area == ans);
  }
}
void moments() {
  for (int q = 0; q < 530; ++q) {
    int h = 1 + rd(5), w = 1 + rd(5), n = h + w - 2;
    Bits a(h, std::string(w, '0'));
    for (auto &row : a) {
      for (auto &c : row) {
        c += rd(2);
      }
    }
    std::uint32_t mod = q % 3 ? 1 + rd(43) : UINT32_MAX;
    std::array<std::uint32_t, 3> sum{};
    for (int mask = 0; mask < 1 << n; ++mask) {
      if (std::popcount(unsigned(mask)) == h - 1) {
        int r = 0, c = 0, s = 0;
        for (int i = 0; i < n; ++i) {
          bool last = a[r][c] == '1';
          if (mask >> i & 1) {
            ++r;
          } else {
            ++c;
          }
          s += last && a[r][c] == '1';
        }
        sum[0] = (sum[0] + 1) % mod;
        sum[1] = (sum[1] + s) % mod;
        sum[2] = (sum[2] + s * s) % mod;
      }
    }
    ck(monotone_marked_edge_moments(a, mod) == sum);
  }
}
void rooks() {
  for (int tt = 0; tt < 600; ++tt) {
    int h = 1 + rd(7), w = 1 + rd(8), m = rd(30);
    std::vector<Cell> p;
    Bits a(h, std::string(w, '0'));
    std::vector<int> cnt;
    for (int j = 0; j < m; ++j) {
      int r = rd(h), c = rd(w);
      p.push_back({r, c});
      std::fill(a[r].begin(), a[r].end(), '0');
      for (auto &row : a) {
        row[c] = '0';
      }
      a[r][c] = '1';
      int k = 0;
      for (auto &row : a) {
        k += std::count(row.begin(), row.end(), '1');
      }
      cnt.push_back(k);
    }
    std::vector<Cell> v;
    for (int i = 0; i < h * w; ++i) {
      if (a[i / w][i % w] == '1') {
        v.push_back({i / w, i % w});
      }
    }
    ck(overwriting_rook_stream(h, w, p) == std::pair{cnt, v});
  }
}
void windows() {
  for (int it = 0; it < 480; ++it) {
    int h = 1 + rd(9), w = 1 + rd(12);
    std::vector<std::pair<int, int>> bands(h);
    for (auto &[l, r] : bands) {
      l = rd(w + 1);
      r = l + rd(w - l + 1);
    }
    std::vector<std::array<int, 4>> qs;
    std::vector<std::int64_t> ans;
    for (int z = 0; z < 40; ++z) {
      int r = rd(h + 1), R = r + rd(h - r + 1), c = rd(w + 1), C = c + rd(w - c + 1), m = 0;
      qs.push_back({r, R, c, C});
      for (int i = r; i < R; ++i) {
        for (int j = c; j < C; ++j) {
          m += bands[i].first <= j && j < bands[i].second;
        }
      }
      ans.push_back(m);
    }
    ck(row_band_window_counts(w, bands, qs) == ans);
  }
}
void hex() {
  for (int it = 0; it < 650; ++it) {
    int n = rd(10), d = rd(8);
    std::set<std::pair<int, int>> coords;
    while (int(coords.size()) < n) {
      int x = rd(9) - 4, y = rd(9) - 4;
      coords.emplace(x, y);
    }
    std::vector<std::pair<int, int>> a(coords.begin(), coords.end());
    std::shuffle(a.begin(), a.end(), g);
    int ans = 0;
    for (int m = 1; m < 1 << n; ++m) {
      bool ok = true;
      for (int i = 0; i < n; ++i) {
        if (m >> i & 1) {
          for (int j = 0; j < i; ++j) {
            if (m >> j & 1) {
              int x = a[i].first - a[j].first, y = a[i].second - a[j].second;
              int dist =
                  x * y >= 0 ? std::max(std::abs(x), std::abs(y)) : std::abs(x) + std::abs(y);
              ok = ok && dist <= d;
            }
          }
        }
      }
      ans += ok;
    }
    int mod = 1 + rd(51);
    ck(int(hex_diameter_subset_count(a, d, mod)) == ans % mod);
  }
}
using A = std::array<int, 4>;
using Cube = std::array<int, 8>;
constexpr std::array<A, 6> panels{
    {A{0, 1, 2, 3}, A{4, 7, 6, 5}, A{0, 4, 5, 1}, A{1, 5, 6, 2}, A{2, 6, 7, 3}, A{3, 7, 4, 0}}};
std::uint64_t count_cube(const std::vector<A> &a) {
  int n = a.size();
  auto dfs = [&](auto &&self, int face, int used, int low, Cube vox) -> std::uint64_t {
    if (face == 6) {
      return 1;
    }
    std::uint64_t v = 0;
    for (int i = low; i < n; ++i) {
      if (!(used >> i & 1)) {
        for (int rot = 0; rot < (face ? 4 : 1); ++rot) {
          auto z = vox;
          bool ok = true;
          for (int j = 0; j < 4; ++j) {
            int k = panels[face][j], x = a[i][(j + rot) % 4];
            if (z[k] != -1 && z[k] != x) {
              ok = false;
              break;
            }
            z[k] = x;
          }
          if (ok) {
            v += self(self, face + 1, used | (1 << i), face ? low : i + 1, z);
          }
        }
      }
    }
    return v;
  };
  Cube v;
  v.fill(-1);
  return dfs(dfs, 0, 0, 0, v);
}
void cubes() {
  for (int it = 0; it < 110; ++it) {
    Cube v{};
    for (auto &i : v) {
      i = rd(3);
    }
    std::vector<A> a;
    for (auto p : panels) {
      A t;
      for (int j = 0; j < 4; ++j) {
        t[j] = v[p[j]];
      }
      int r = rd(4);
      std::rotate(t.begin(), t.begin() + r, t.end());
      a.push_back(t);
    }
    if (it % 3 == 0) {
      a[4][1] = rd(5);
    }
    if (it % 5 == 0) {
      a.push_back(a[1]);
    }
    std::shuffle(a.begin(), a.end(), g);
    ck(corner_tile_cube_assemblies(a) == count_cube(a));
  }
  std::vector<A> a(7, A{0, 0, 0, 0});
  ck(corner_tile_cube_assemblies(a) == 7 * 122880);
}
void ellipse() {
  for (int tt = 0; tt < 1000; ++tt) {
    int n = 1 + rd(9), d = rd(26);
    std::vector<std::pair<int, int>> a;
    for (int i = 0; i < n; ++i) {
      int x = rd(13) - 6, y = rd(13) - 6;
      a.emplace_back(x, y);
    }
    int ans = 0;
    for (int x = -6 - d; x <= 6 + d; ++x) {
      for (int y = -6 - d; y <= 6 + d; ++y) {
        int c = 0;
        for (auto [u, v] : a) {
          c += std::abs(x - u) + std::abs(y - v);
        }
        ans += c <= d;
      }
    }
    ck(manhattan_budget_lattice_points(a, d) == unsigned(ans));
  }
  ck(manhattan_budget_lattice_points({{INT32_MAX, INT32_MAX}}, 500) == 501001);
}
} // namespace
int main() {
  diam();
  words();
  stairs();
  erasure();
  moments();
  rooks();
  windows();
  hex();
  cubes();
  ellipse();
  std::cout << checks << " independent checks\n";
}
