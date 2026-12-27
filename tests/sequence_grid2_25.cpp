#include "../daily/algorithm/SingleCellEmblemRepair.hpp"
#include "../daily/algorithm/TriangularNailUnion.hpp"
#include "../daily/algorithm/SparseAxisSwitchMansion.hpp"
#include "../daily/algorithm/SquareRampartInventory.hpp"
#include "../daily/algorithm/OrthoconvexAltitudePartition.hpp"
#include "../daily/algorithm/AlternatingWalkExit.hpp"
#include "../daily/algorithm/BoundaryMaxColorHistogram.hpp"
#include "../daily/algorithm/SlipperySteppingRows.hpp"
#include "../daily/algorithm/SmokeBlockedDeliveryTours.hpp"
#include "../daily/algorithm/RepeatedPatrolUnitSquares.hpp"
#include <iostream>
#include <random>
using namespace eez::daily::board;
namespace {
int checks = 0;
void ck(bool v) {
  if (!v) {
    throw std::runtime_error("comparison " + std::to_string(checks));
  }
  ++checks;
}
std::mt19937 rng(1252525);
int pick(int n) { return rng() % n; }
int L1(int i, int j, int w) { return std::abs(i / w - j / w) + std::abs(i % w - j % w); }
void emblems() {
  for (int trial = 0; trial < 850; ++trial) {
    int h = 1 + pick(5), w = 1 + pick(5);
    Bits a(h, std::string(w, 'J')), p(2, "JJ");
    for (auto *b : {&a, &p}) {
      for (auto &row : *b) {
        for (char &c : row) {
          c = "JOI"[pick(3)];
        }
      }
    }
    auto count = [&]() {
      int n = 0;
      for (int r = 0; r + 1 < h; ++r) {
        for (int c = 0; c + 1 < w; ++c) {
          n += a[r].substr(c, 2) == p[0] && a[r + 1].substr(c, 2) == p[1];
        }
      }
      return n;
    };
    int old = count(), best = old;
    for (auto &row : a) {
      for (char &c : row) {
        char was = c;
        for (char x : std::string("JOI")) {
          c = x;
          best = std::max(best, count());
        }
        c = was;
      }
    }
    auto z = single_cell_emblem_repair(a, p);
    ck(z.before == old && z.best == best);
    if (z.edit) {
      auto [u, x] = *z.edit;
      a[u.r][u.c] = x;
    }
    ck(count() == best);
  }
}
void triangle() {
  for (int it = 0; it < 800; ++it) {
    int n = 1 + pick(12);
    std::vector<std::array<int, 3>> t;
    std::set<std::pair<int, int>> all;
    for (int i = 0, m = pick(15); i < m; ++i) {
      int r = pick(n), c = pick(r + 1), k = pick(n - r);
      t.push_back({r, c, k});
      for (int j = 0; j <= k; ++j) {
        for (int u = 0; u <= j; ++u) {
          all.emplace(r + j, c + u);
        }
      }
    }
    ck(triangular_nail_union(n, t) == int(all.size()));
  }
}
void mansion() {
  for (int it = 0; it < 700; ++it) {
    int h = 1 + pick(6), w = 1 + pick(7), N = h * w;
    std::vector<Cell> s;
    std::vector<int> sw(N), d(2 * N, -1), q{0};
    d[0] = 0;
    for (int i = 0; i < N; ++i) {
      if (pick(4) == 0) {
        sw[i] = 1;
        s.push_back({i / w, i % w});
      }
    }
    for (std::size_t z = 0; z < q.size(); ++z) {
      int x = q[z], v = x / 2, b = x % 2;
      auto put = [&](int i) {
        if (d[i] < 0) {
          d[i] = d[x] + 1;
          q.push_back(i);
        }
      };
      if (sw[v]) {
        put(x ^ 1);
      }
      for (int j = 0; j < N; ++j) {
        if (L1(v, j, w) == 1 && (b ? v / w == j / w : v % w == j % w)) {
          put(2 * j + b);
        }
      }
    }
    int x = d[2 * N - 2], y = d[2 * N - 1];
    ck(sparse_axis_switch_mansion(h, w, s) == (x < 0 ? y : y < 0 ? x : std::min(x, y)));
  }
}
void rampart() {
  for (int it = 0; it < 600; ++it) {
    int h = 1 + pick(7), w = 1 + pick(7);
    Bits a(h, std::string(w, '0'));
    for (auto &row : a) {
      for (auto &c : row) {
        c = '0' + (pick(4) == 0);
      }
    }
    for (int l = 1; l <= std::min(h, w) + 1; ++l) {
      int n = 0;
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
          for (int k = l; r + k <= h && c + k <= w; ++k) {
            bool ok = true;
            for (int i = 0; i < k; ++i) {
              ok = ok && a[r][c + i] == '0' && a[r + k - 1][c + i] == '0' && a[r + i][c] == '0' &&
                   a[r + i][c + k - 1] == '0';
            }
            n += ok;
          }
        }
      }
      ck(square_rampart_inventory(a, l) == n);
    }
  }
}
void altitudes() {
  for (int it = 0; it < 600; ++it) {
    int h = 1 + pick(3), w = 1 + pick(3), n = h * w;
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &x : row) {
        x = pick(15) - 7;
      }
    }
    auto ans = orthoconvex_altitude_partition(a);
    if (n == 1) {
      ck(!ans);
      continue;
    }
    int best = 1000;
    for (int m = 1; m + 1 < (1 << n); ++m) {
      int range = 0;
      bool valid = true;
      for (int k = 0; k < 2 && valid; ++k) {
        int cnt = 0, visited = 0, lo = 99, hi = -99;
        for (int i = 0; i < n; ++i) {
          if (((m >> i) & 1) == k) {
            if (!cnt) {
              visited = 1 << i;
            }
            ++cnt;
            lo = std::min(lo, int(a[i / w][i % w]));
            hi = std::max(hi, int(a[i / w][i % w]));
          }
        }
        for (int z = 0; z < n; ++z) {
          for (int i = 0; i < n; ++i) {
            if ((visited >> i) & 1) {
              for (int j = 0; j < n; ++j) {
                if ((((m >> j) & 1) == k) && L1(i, j, w) == 1) {
                  visited |= 1 << j;
                }
              }
            }
          }
        }
        valid = std::popcount(unsigned(visited)) == cnt;
        for (int i = 0; i < n; ++i) {
          for (int j = i + 1; j < n; ++j) {
            if ((visited >> i & 1) && (visited >> j & 1) && (i % w == j % w || i / w == j / w)) {
              int step = i / w == j / w ? 1 : w;
              for (int v = i; v <= j; v += step) {
                valid = valid && (visited >> v & 1);
              }
            }
          }
        }
        range = std::max(range, hi - lo);
      }
      if (valid) {
        best = std::min(best, range);
      }
    }
    ck(ans == best);
  }
}
void rotors() {
  for (int it = 0; it < 320; ++it) {
    int h = 1 + pick(5), w = 1 + pick(5);
    Bits a(h, std::string(w, '0'));
    for (auto &row : a) {
      for (auto &c : row) {
        c += pick(2);
      }
    }
    auto b = a;
    for (int t = 1; t <= 32; ++t) {
      int r = 0, c = 0;
      while (r < h && c < w) {
        bool e = b[r][c] == '1';
        b[r][c] = e ? '0' : '1';
        if (e) {
          ++c;
        } else {
          ++r;
        }
      }
      ck(alternating_walk_exit(a, t) == Cell{r, c});
    }
  }
}
void boundary() {
  for (int it = 0; it < 700; ++it) {
    int h = 1 + pick(8), w = 1 + pick(8);
    std::vector<int> a(h), b(w);
    for (auto &x : a) {
      x = pick(15) - 7;
    }
    for (auto &x : b) {
      x = pick(15) - 7;
    }
    a[0] = b[0];
    Matrix board(h, std::vector<std::int32_t>(w));
    std::map<int, std::int64_t> f;
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        int x = r && c ? std::max(board[r - 1][c], board[r][c - 1]) : r ? a[r] : b[c];
        board[r][c] = x;
        ++f[x];
      }
    }
    ck(boundary_max_color_histogram(a, b) == f);
  }
}
void stepping() {
  for (int it = 0; it < 650; ++it) {
    int n = pick(8), k = pick(5);
    using P = std::pair<int, int>;
    std::vector<std::vector<P>> a(n), p;
    for (auto &row : a) {
      for (int j = 0, z = pick(4); j < z; ++j) {
        int pos = pick(9) - 4, s = pick(5);
        row.emplace_back(pos, s);
      }
    }
    p.push_back({{0, 0}});
    p.insert(p.end(), a.begin(), a.end());
    p.push_back({{0, 0}});
    std::optional<std::int64_t> want;
    auto dfs = [&](auto &&self, int r, int i, int b, std::int64_t v) -> void {
      if (r == n + 1) {
        if (!want || v < *want) {
          want = v;
        }
        return;
      }
      for (int t = r + 1; t <= std::min(n + 1, r + 2); ++t) {
        if (t == r + 1 || b < k) {
          for (int j = 0; j < int(p[t].size()); ++j) {
            auto [x, s] = p[r][i];
            auto [y, z] = p[t][j];
            self(self, t, j, b + (t == r + 2), v + ((r && t <= n) ? std::abs(x - y) * (s + z) : 0));
          }
        }
      }
    };
    dfs(dfs, 0, 0, 0, 0);
    ck(slippery_stepping_rows(a, k) == want);
  }
}
void smoke() {
  for (int it = 0; it < 400; ++it) {
    int h = 1 + pick(3), w = 1 + pick(4), home = pick(h * w);
    Bits a(h, std::string(w, '.'));
    std::vector<int> p;
    for (int i = 0; i < h * w; ++i) {
      if (i != home && p.size() < 7 && pick(3) == 0) {
        p.push_back(i);
        a[i / w][i % w] = 'H';
      }
    }
    a[home / w][home % w] = 'C';
    int want = 0;
    do {
      bool ok = true;
      std::set<int> visited;
      int last = home;
      auto go = [&](int t) {
        if (t % w != last % w && t / w != last / w) {
          ok = false;
          return;
        }
        int r = last / w, c = last % w;
        int dr = (t / w > r) - (t / w < r), dc = (t % w > c) - (t % w < c);
        while (r != t / w || c != t % w) {
          r += dr;
          c += dc;
          if (visited.contains(r * w + c)) {
            ok = false;
          }
        }
        last = t;
      };
      for (int i : p) {
        go(i);
        visited.insert(i);
      }
      go(home);
      want += ok;
    } while (std::next_permutation(p.begin(), p.end()));
    ck(smoke_blocked_delivery_tours(a) == std::uint64_t(want));
  }
}
void squares() {
  for (int it = 0; it < 2500; ++it) {
    std::string s;
    for (int i = 0, n = pick(17); i < n; ++i) {
      s += "NESW"[pick(4)];
    }
    int k = pick(15), x = 0, y = 0;
    std::set<std::pair<int, int>> points{{0, 0}};
    for (int d = 0; d < k; ++d) {
      for (char c : s) {
        x += (c == 'E') - (c == 'W');
        y += (c == 'N') - (c == 'S');
        points.emplace(x, y);
      }
    }
    int cnt = 0;
    for (auto [i, j] : points) {
      cnt += points.contains({i + 1, j}) && points.contains({i, j + 1}) &&
             points.contains({i + 1, j + 1});
    }
    ck(repeated_patrol_unit_squares(s, k) == cnt);
  }
  ck(repeated_patrol_unit_squares("ENW", 1000000000000LL) == 1000000000000LL);
}
} // namespace
int main() {
  emblems();
  triangle();
  mansion();
  rampart();
  altitudes();
  rotors();
  boundary();
  stepping();
  smoke();
  squares();
  std::cout << checks << " independent checks\n";
}
