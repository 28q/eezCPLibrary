#include "../daily/algorithm/ColoredHopscotchPaths.hpp"
#include "../daily/algorithm/InvertedGravityRescue.hpp"
#include "../daily/algorithm/ExpandingRobotFootprint.hpp"
#include "../daily/algorithm/RoutedBorderHerd.hpp"
#include "../daily/algorithm/CarvedCubeLines.hpp"
#include "../daily/algorithm/MaximalTwoColorPatches.hpp"
#include "../daily/algorithm/PeriodicGrassTollRoute.hpp"
#include "../daily/algorithm/TwoRowToggleCorridor.hpp"
#include "../daily/algorithm/NearRegularOneBoard.hpp"
#include "../daily/algorithm/OddEvenSquareFlips.hpp"
#include <iostream>
#include <random>
#include <numeric>
using namespace eez::daily::board;
namespace {
int checks = 0;
void ck(bool t) {
  ++checks;
  if (!t) {
    throw std::logic_error("case " + std::to_string(checks));
  }
}
std::mt19937 gen(71529);
int rnd(int n) { return gen() % n; }
Bits binary(int h, int w, int mask) {
  Bits g(h, std::string(w, '0'));
  for (int i = 0; i < h * w; ++i) {
    g[i / w][i % w] += (mask >> i) & 1;
  }
  return g;
}
template <class F> void near(int h, int w, int i, F f) {
  for (int j = 0; j < h * w; ++j) {
    if (std::abs(i / w - j / w) + std::abs(i % w - j % w) == 1) {
      f(j);
    }
  }
}
int gravity(const Bits &a, Cell st, Cell to) {
  int h = a.size(), w = a[0].size(), n = h * w;
  std::vector<int> d(n * 2, 999);
  d[2 * (st.r * w + st.c)] = 0;
  int ans = 999;
  for (int iter = 0; iter < 2 * n; ++iter) {
    bool ch = false;
    for (int i = 0; i < n * 2; ++i) {
      if (d[i] < 999) {
        int r = i / 2 / w, c = i / 2 % w, dir = (i & 1) ? -1 : 1;
        while (true) {
          if (Cell{r, c} == to) {
            ans = std::min(ans, d[i]);
          }
          int nr = r + dir;
          if (nr < 0 || nr == h) {
            break;
          }
          if (a[nr][c] == '0') {
            r = nr;
            continue;
          }
          auto relax = [&](int j, int cost) {
            if (d[j] > d[i] + cost) {
              d[j] = d[i] + cost;
              ch = true;
            }
          };
          for (int b : {c - 1, c + 1}) {
            if (b >= 0 && b < w && a[r][b] == '0') {
              relax(2 * (r * w + b) + (i & 1), 0);
            }
          }
          relax(2 * (r * w + c) + !(i & 1), 1);
          break;
        }
      }
    }
    if (!ch) {
      break;
    }
  }
  return ans == 999 ? -1 : ans;
}
Bits replicate(const Bits &a, int d) {
  using U = std::uint64_t;
  int h = a.size(), w = a[0].size();
  U walls = 0, found = 0;
  std::set<U> cur;
  for (int i = 0; i < h * w; ++i) {
    U b = U(1) << i;
    if (a[i / w][i % w] == '#') {
      walls |= b;
    }
    if (a[i / w][i % w] == 'S') {
      found |= b;
      cur.insert(b);
    }
  }
  auto shift = [&](U b, int k) {
    return k == 0 ? b << 1 : k == 1 ? b >> 1 : k == 2 ? b << w : b >> w;
  };
  for (int t = 1; !cur.empty() && t <= d * (h + w + 2); ++t) {
    std::set<U> next;
    for (auto b : cur) {
      for (int k = 0; k < 4; ++k) {
        auto z = shift(b, k);
        if (z & walls) {
          continue;
        }
        found |= z;
        if (t % d == 0) {
          auto old = z;
          for (int j = 0; j < 4; ++j) {
            z |= shift(old, j);
          }
          if (z & walls) {
            continue;
          }
          found |= z;
        }
        next.insert(z);
      }
    }
    cur.swap(next);
  }
  Bits ans(h, std::string(w, '0'));
  for (int i = 0; i < h * w; ++i) {
    if ((found >> i) & 1) {
      ans[i / w][i % w] = '1';
    }
  }
  return ans;
}
std::set<std::array<int, 4>> patches(const Bits &a) {
  int h = a.size(), w = a[0].size();
  using B = std::array<int, 4>;
  std::vector<B> good;
  for (int t = 0; t < h; ++t) {
    for (int b = t + 1; b <= h; ++b) {
      for (int l = 0; l < w; ++l) {
        for (int r = l + 1; r <= w; ++r) {
          std::set<int> left;
          for (int i = t; i < b; ++i) {
            for (int j = l; j < r; ++j) {
              left.insert(i * w + j);
            }
          }
          std::map<char, int> components;
          while (!left.empty()) {
            int i = *left.begin();
            char x = a[i / w][i % w];
            ++components[x];
            std::set<int> frontier{i};
            left.erase(i);
            while (!frontier.empty()) {
              int z = *frontier.begin();
              frontier.erase(z);
              near(h, w, z, [&](int j) {
                if (a[j / w][j % w] == x && left.erase(j)) {
                  frontier.insert(j);
                }
              });
            }
          }
          if (components.size() == 2 &&
              ((components.begin()->second == 1) != (components.rbegin()->second == 1))) {
            good.push_back({t, l, b, r});
          }
        }
      }
    }
  }
  std::set<B> answer;
  for (auto x : good) {
    bool max = true;
    for (auto y : good) {
      if (y != x && y[0] <= x[0] && y[1] <= x[1] && x[2] <= y[2] && x[3] <= y[3]) {
        max = false;
      }
    }
    if (max) {
      answer.insert(x);
    }
  }
  return answer;
}
int grass(const Matrix &a, int p, int price, Cell s, Cell t) {
  int h = a.size(), w = a[0].size(), n = h * w, inf = 1 << 26;
  std::vector<int> cur(n, inf);
  cur[s.r * w + s.c] = 0;
  int ans = cur[t.r * w + t.c];
  for (int k = 1; k < n * p; ++k) {
    std::vector<int> next(n, inf);
    for (int i = 0; i < n; ++i) {
      if (cur[i] != inf) {
        near(h, w, i, [&](int j) {
          next[j] = std::min(next[j], cur[i] + price + (k % p ? 0 : a[j / w][j % w]));
        });
      }
    }
    cur.swap(next);
    ans = std::min(ans, cur[t.r * w + t.c]);
  }
  return ans;
}
} // namespace
int main() {
  for (int iter = 0; iter < 900; ++iter) {
    int h = 1 + rnd(5), w = 1 + rnd(6);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &x : row) {
        x = rnd(4);
      }
    }
    std::vector<std::vector<int>> d(h, std::vector<int>(w));
    d[0][0] = 1;
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        for (int r = 0; r < i; ++r) {
          for (int c = 0; c < j; ++c) {
            if (a[r][c] != a[i][j]) {
              d[i][j] += d[r][c];
            }
          }
        }
      }
    }
    auto p = 1u + gen() % 99;
    ck(colored_hopscotch_paths(a, p) == d.back().back() % p);
  }
  for (int m = 0; m < 512; ++m) {
    auto a = binary(3, 3, m);
    for (int j = 0; j < 5; ++j) {
      Cell p{rnd(3), rnd(3)}, q{rnd(3), rnd(3)};
      a[p.r][p.c] = a[q.r][q.c] = '0';
      ck(inverted_gravity_rescue(a, p, q) == gravity(a, p, q));
    }
  }
  for (int i = 0; i < 1100; ++i) {
    int h = 4 + rnd(4), w = 4 + rnd(4), d = 1 + rnd(4);
    Bits g(h, std::string(w, '#'));
    for (int r = 1; r < h - 1; ++r) {
      for (int c = 1; c < w - 1; ++c) {
        int z = rnd(10);
        g[r][c] = z < 2 ? '#' : z < 4 ? 'S' : '.';
      }
    }
    ck(expanding_robot_footprint(g, d) == replicate(g, d));
  }
  for (int it = 0; it < 200; ++it) {
    int h = 1 + rnd(6), w = 1 + rnd(6);
    Bits a(h, std::string(w, 'R'));
    for (auto &row : a) {
      for (auto &x : row) {
        if (rnd(2)) {
          x = 'D';
        }
      }
    }
    std::vector<int> r(h), b(w);
    for (auto &x : r) {
      x = rnd(99);
    }
    for (auto &x : b) {
      x = rnd(99);
    }
    auto calc = [&]() {
      int z = 0;
      for (int u = 0; u < h; ++u) {
        for (int v = 0; v < w; ++v) {
          int x = u, y = v;
          while (x < h && y < w) {
            if (a[x][y] == 'R') {
              ++y;
            } else {
              ++x;
            }
          }
          z += x == h ? b[y] : r[x];
        }
      }
      return z;
    };
    RoutedBorderHerd a0(a, r, b);
    ck(a0.total() == calc());
    for (int j = 0; j < 25; ++j) {
      int x = rnd(h), y = rnd(w);
      a[x][y] = a[x][y] == 'R' ? 'D' : 'R';
      ck(a0.flip({x, y}) == calc());
    }
  }
  for (int n = 2; n <= 4; ++n) {
    for (int ii = 0; ii < 40; ++ii) {
      CarvedCubeLines c(n);
      std::set<std::array<int, 3>> gone;
      for (int q = 0; q < 2 * n * n * n; ++q) {
        int x = rnd(n), y = rnd(n), z = rnd(n);
        gone.insert({x, y, z});
        int ans = 0;
        for (int i = 0; i < n; ++i) {
          for (int j = 0; j < n; ++j) {
            for (int axis = 0; axis < 3; ++axis) {
              bool all = true;
              for (int k = 0; k < n; ++k) {
                std::array pp{i, j, k};
                std::rotate(pp.begin(), pp.begin() + axis, pp.end());
                all &= gone.contains(pp);
              }
              ans += all;
            }
          }
        }
        ck(c.erase(x, y, z) == ans);
      }
    }
  }
  for (int i = 0; i < 350; ++i) {
    int h = 1 + rnd(4), w = 1 + rnd(4);
    Bits b(h, std::string(w, 'A'));
    for (auto &row : b) {
      for (char &x : row) {
        x += rnd(3);
      }
    }
    auto v = maximal_two_color_patches(b);
    ck(std::set<std::array<int, 4>>(v.begin(), v.end()) == patches(b));
  }
  for (int i = 0; i < 450; ++i) {
    int h = 1 + rnd(4), w = 1 + rnd(4), p = 1 + rnd(4), step = rnd(5);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &x : row) {
        x = rnd(16);
      }
    }
    Cell s{rnd(h), rnd(w)}, t{rnd(h), rnd(w)};
    ck(periodic_grass_toll_route(a, s, t, step, p) == grass(a, p, step, s, t));
  }
  for (int w = 1; w <= 7; ++w) {
    TwoRowToggleCorridor a(w);
    int prev = 0;
    for (int i = 0; i < (1 << (2 * w)); ++i) {
      int g = i ^ (i >> 1);
      if (i) {
        int j = std::countr_zero(static_cast<unsigned>(g ^ prev));
        a.toggle({j / w, j % w});
      }
      prev = g;
      std::set<int> s;
      if (!(g & 1)) {
        s.insert(0);
      }
      for (int k = 0; k < 2 * w; ++k) {
        auto v = s;
        for (int j : v) {
          near(2, w, j, [&](int x) {
            if (!(g & (1 << x))) {
              s.insert(x);
            }
          });
        }
      }
      ck(a.connected() == s.contains(2 * w - 1));
    }
  }
  for (int n = 1; n <= 3; ++n) {
    std::vector<int> best(n * n + 1, 99);
    for (int mask = 0; mask < 1 << (n * n); ++mask) {
      auto a = binary(n, n, mask);
      std::vector<int> r(n), c(n);
      for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
          int v = a[i][j] - '0';
          r[i] += v;
          c[j] += v;
        }
      }
      auto span = [](auto &x) {
        auto lo = *std::min_element(x.begin(), x.end()), hi = *std::max_element(x.begin(), x.end());
        return (hi - lo) * (hi - lo);
      };
      int k = std::popcount(unsigned(mask));
      best[k] = std::min(best[k], span(r) + span(c));
    }
    for (int k = 0; k <= n * n; ++k) {
      ck(near_regular_one_board(n, k).first == best[k]);
    }
  }
  for (int h = 1; h <= 3; ++h) {
    for (int w = 1; w <= 3; ++w) {
      std::vector<int> good;
      for (int y = 0; y < 1 << (h * w); ++y) {
        auto a = binary(h, w, y);
        bool valid = true;
        for (int r = 1; r < h; ++r) {
          for (int c = 1; c < w; ++c) {
            int cnt = (a[r - 1][c - 1] - '0') + (a[r][c - 1] - '0') + (a[r - 1][c] - '0') +
                      (a[r][c] - '0');
            if (cnt % 2 == 0) {
              valid = false;
            }
          }
        }
        if (valid) {
          good.push_back(y);
        }
      }
      for (int x = 0; x < 1 << (h * w); ++x) {
        int ans = 16;
        for (int y : good) {
          ans = std::min(ans, std::popcount(unsigned(x ^ y)));
        }
        ck(odd_even_square_flips(binary(h, w, x)) == ans);
      }
    }
  }
  ck(odd_even_square_flips({"0000", "0000", "0000", "0000"}) == -1);
  std::cout << checks << " independent checks\n";
}
