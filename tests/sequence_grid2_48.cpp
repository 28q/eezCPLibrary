#include "../daily/algorithm/TangentCircleRingGaps.hpp"
#include "../daily/algorithm/CenterReturnBilliards.hpp"
#include "../daily/algorithm/NestedCircularOrbits.hpp"
#include "../daily/algorithm/ColoredShapeOverprint.hpp"
#include "../daily/algorithm/MorleyTrisectorTriangle.hpp"
#include "../daily/algorithm/CongruentSquareSheetChoice.hpp"
#include "../daily/algorithm/FilledPolygonInkGroups.hpp"
#include "../daily/algorithm/ApproachSignedArrowMaze.hpp"
#include "../daily/algorithm/OverlappingSquareCarpets.hpp"
#include "../daily/algorithm/OffsetMemoryPairLayouts.hpp"
#include <iostream>
#include <random>
#include <functional>
using namespace eez::daily::board;
int count48 = 0;
void ck(bool ok) {
  ++count48;
  if (!ok) {
    std::cerr << "failed " << count48 << "\n";
    std::abort();
  }
}
int main() {
  std::mt19937 gen(202648);
  auto rd = [&](int n) { return int(gen() % n); };
  using F = long double;
  using P = std::complex<F>;
  const F pi = std::acos(-1.L);
  for (int n = 1; n <= 200; ++n) {
    for (int r : {0, 1, 10, 170}) {
      auto z = tangent_circle_ring_gaps(r, n);
      F polygon = 0, sector = 0;
      for (int i = 0; i < n; ++i) {
        auto u = std::polar(r - z.radius, 2 * pi * i / n),
             v = std::polar(r - z.radius, 2 * pi * (i + 1) / n);
        polygon += std::imag(std::conj(u) * v) / 2;
        if (n > 1) {
          ck(std::abs(std::abs(u - v) - 2 * z.radius) < 1e-9L);
        }
        if (n > 2) {
          auto t = std::polar(r - z.radius, 2 * pi * (i - 1) / n);
          if (r) {
            sector += std::abs(std::arg((t - u) / (v - u))) * z.radius * z.radius / 2;
          }
        }
      }
      ck(std::abs(z.center_area - (polygon - sector)) < 1e-8L &&
         std::abs(z.center_area + z.rim_area + n * pi * z.radius * z.radius - pi * r * r) < 1e-8L);
    }
  }
  for (int tc = 0; tc < 500; ++tc) {
    int w = 1 + rd(16), h = 1 + rd(16), m = rd(15), n = rd(15), s = 1 + rd(8);
    auto z = center_return_billiards(w, h, s, m, n);
    auto bounce = [](F coord, F v, F t, int L) {
      int nh = 0;
      F left = t;
      while (v > 0 && left > 0) {
        F dx = (L - coord) / v;
        if (dx > left) {
          break;
        }
        left -= dx;
        coord = 0;
        ++nh;
      }
      coord += left * v;
      return std::pair{nh, nh % 2 ? L - coord : coord};
    };
    auto [u, x] = bounce(F(w) / 2, z.vx, s, w);
    auto [v, y] = bounce(F(h) / 2, z.vy, s, h);
    ck(u == m && v == n && std::abs(x - F(w) / 2) < 1e-8L && std::abs(y - F(h) / 2) < 1e-8L);
  }
  for (int tc = 0; tc < 400; ++tc) {
    std::vector<CircularOrbit> a(1 + rd(8));
    int t = rd(21) - 10;
    for (auto &z : a) {
      z = {rd(12), 1 + rd(14)};
    }
    auto pos = nested_circular_orbits(a, t);
    P sum{};
    for (std::size_t i = 0; i < a.size(); ++i) {
      P p(a[i].radius, 0), rot = std::polar(1.L, 2 * pi * (t < 0 ? -1 : 1) / a[i].period);
      for (int j = 0; j < std::abs(t); ++j) {
        p *= rot;
      }
      sum += p;
      ck(std::abs(sum - pos[i]) < 1e-9L);
    }
  }
  for (int tc = 0; tc < 500; ++tc) {
    std::vector<ColorInkShape> a(rd(11));
    for (auto &v : a) {
      v = {bool(rd(2)), rd(11) - 5, rd(11) - 5, rd(7), {rd(256), rd(256), rd(256)}};
    }
    int x = rd(16) - 6, y = rd(16) - 6;
    std::array<int, 3> expected{255, 255, 255};
    std::array<F, 3> sum{};
    int num = 0;
    bool edge = false;
    for (auto z : a) {
      F d = z.circle
                ? std::hypot(F(x - z.x), F(y - z.y)) - z.size
                : std::max(std::abs(x - z.x - F(z.size) / 2), std::abs(y - z.y - F(z.size) / 2)) -
                      F(z.size) / 2;
      if (std::abs(d) < 1e-12L) {
        edge = true;
      }
      if (d < -1e-12L) {
        ++num;
        for (int k = 0; k < 3; ++k) {
          sum[k] += z.rgb[k];
        }
      }
    }
    if (edge) {
      expected = {0, 0, 0};
    } else if (num) {
      for (int k = 0; k < 3; ++k) {
        expected[k] = int(std::round(sum[k] / num));
      }
    }
    ck(colored_shape_overprint(a, x, y) == expected);
  }
  for (int tc = 0; tc < 500; ++tc) {
    std::array<P, 3> a;
    for (auto &z : a) {
      z = {F(rd(31) - 15), F(rd(31) - 15)};
    }
    if (std::imag(std::conj(a[1] - a[0]) * (a[2] - a[0])) == 0) {
      continue;
    }
    auto q = morley_trisector_triangle(a[0], a[1], a[2]);
    auto angle = [](P p, P u, P v) { return std::abs(std::arg((u - p) / (v - p))); };
    for (int k = 0; k < 3; ++k) {
      P u = a[(k + 1) % 3], v = a[(k + 2) % 3];
      ck(std::abs(3 * angle(u, v, q[k]) - angle(u, v, a[k])) < 1e-8L &&
         std::abs(3 * angle(v, u, q[k]) - angle(v, u, a[k])) < 1e-8L);
      ck(std::abs(std::abs(q[k] - q[(k + 1) % 3]) - std::abs(q[(k + 2) % 3] - q[k])) < 1e-8L);
    }
  }
  for (int tc = 0; tc < 700; ++tc) {
    std::vector<std::pair<int, int>> s(1 + rd(8));
    for (auto &p : s) {
      p = {1 + rd(30), 1 + rd(30)};
    }
    int k = 1 + rd(20);
    auto z = congruent_square_sheet_choice(s, k);
    F best = -1;
    std::size_t idx = 0;
    for (std::size_t i = 0; i < s.size(); ++i) {
      auto [w, h] = s[i];
      F l = 0, r = 31;
      for (int j = 0; j < 65; ++j) {
        F m = (l + r) / 2;
        if (std::floor(w / m) * std::floor(h / m) >= k) {
          l = m;
        } else {
          r = m;
        }
      }
      if (l > best + 1e-10L) {
        best = l;
        idx = i;
      }
    }
    ck(z.sheet == idx && std::abs(F(z.num) / z.den - best) < 1e-8L && z.rows * z.cols >= k);
  }
  for (int tc = 0; tc < 400; ++tc) {
    int n = 1 + rd(8);
    std::vector<std::vector<InkPolygonPoint>> a;
    std::vector<std::array<int, 4>> rect;
    for (int i = 0; i < n; ++i) {
      int x = rd(17) - 8, y = rd(17) - 8, w = 1 + rd(8), h = 1 + rd(8);
      a.push_back({{x, y}, {x + w, y}, {x + w, y + h}, {x, y + h}});
      rect.push_back({x, y, x + w, y + h});
    }
    auto z = filled_polygon_ink_groups(a);
    std::vector<std::vector<int>> adj(n, std::vector<int>(n));
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        auto l = rect[i], r = rect[j];
        adj[i][j] = std::max(l[0], r[0]) <= std::min(l[2], r[2]) &&
                    std::max(l[1], r[1]) <= std::min(l[3], r[3]);
      }
    }
    for (int k = 0; k < n; ++k) {
      for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
          adj[i][j] |= adj[i][k] & adj[k][j];
        }
      }
    }
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        ck((z.label[i] == z.label[j]) == bool(adj[i][j]));
      }
    }
  }
  std::vector<InkPolygonPoint> el{{0, 0}, {4, 0}, {4, 1}, {1, 1}, {1, 4}, {0, 4}},
      notch{{2, 2}, {3, 2}, {2, 3}};
  ck(filled_polygon_ink_groups({el, notch}).count == 2);
  for (int tc = 0; tc < 450; ++tc) {
    int h = 2 + rd(3), w = 2 + rd(3), n = h * w;
    std::vector<std::vector<ArrowSigns>> a(h, std::vector<ArrowSigns>(w));
    for (auto &r : a) {
      for (auto &v : r) {
        for (auto &u : v) {
          u = rd(8);
        }
      }
    }
    Cell s{rd(h), rd(w)}, g{rd(h), rd(w)};
    int f = rd(4);
    auto z = approach_signed_arrow_maze(a, s, f, g);
    std::vector<int> dist(4 * n, 10000);
    auto inside = [&](int r, int c) { return r >= 0 && r < h && c >= 0 && c < w; };
    int rr = s.r + detail::dr[f], cc = s.c + detail::dc[f];
    if (inside(rr, cc)) {
      dist[4 * (rr * w + cc) + f] = 1;
    }
    for (int u = 0; u < 4 * n; ++u) {
      bool upd = false;
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
          for (int d = 0; d < 4; ++d) {
            for (int j = 0; j < 3; ++j) {
              int k = (d + 3 + j) % 4, x = r + detail::dr[k], y = c + detail::dc[k];
              if (inside(x, y) && (a[r][c][d] >> j & 1U) &&
                  dist[4 * (x * w + y) + k] > dist[4 * (r * w + c) + d] + 1) {
                dist[4 * (x * w + y) + k] = dist[4 * (r * w + c) + d] + 1;
                upd = true;
              }
            }
          }
        }
      }
      if (!upd) {
        break;
      }
    }
    int best = *std::min_element(dist.begin() + 4 * (g.r * w + g.c),
                                 dist.begin() + 4 * (g.r * w + g.c) + 4);
    ck(z ? (z->front() == s && z->back() == g && int(z->size()) == best + 1) : best == 10000);
  }
  for (unsigned board = 0; board < (1U << 9); ++board) {
    Bits b(3, "000");
    for (int i = 0; i < 9; ++i) {
      if (board >> i & 1U) {
        b[i / 3][i % 3] = '1';
      }
    }
    std::vector<unsigned> sq;
    for (int r = 0; r < 3; ++r) {
      for (int c = 0; c < 3; ++c) {
        for (int l = 1; r + l <= 3 && c + l <= 3; ++l) {
          unsigned m = 0;
          for (int i = 0; i < l; ++i) {
            for (int j = 0; j < l; ++j) {
              m |= 1U << ((r + i) * 3 + c + j);
            }
          }
          if ((m & board) == m) {
            sq.push_back(m);
          }
        }
      }
    }
    std::array<int, 512> dp;
    dp.fill(20);
    dp[0] = 0;
    for (auto m : sq) {
      for (unsigned i = 0; i < 512; ++i) {
        dp[i | m] = std::min(dp[i | m], dp[i] + 1);
      }
    }
    auto z = overlapping_square_carpets(b);
    unsigned m = 0;
    for (auto x : z) {
      for (int i = 0; i < x.side; ++i) {
        for (int j = 0; j < x.side; ++j) {
          m |= 1U << ((x.corner.r + i) * 3 + x.corner.c + j);
        }
      }
    }
    ck(int(z.size()) == dp[board] && m == board);
  }
  for (int tc = 0; tc < 200; ++tc) {
    int h = 1 + rd(3), w = 1 + rd(3), n = h * w;
    std::vector<Cell> d;
    for (int i = 0; i < 4; ++i) {
      d.push_back({rd(5) - 2, rd(5) - 2});
    }
    std::vector<int> v(n);
    for (int i = 0; i < n; ++i) {
      v[i] = i;
    }
    int total = 0;
    if (n % 2 == 0) {
      do {
        bool ok = true;
        for (int i = 0; i < n; i += 2) {
          int r = v[i] / w - v[i + 1] / w, c = v[i] % w - v[i + 1] % w;
          ok &= v[i] < v[i + 1] && (!i || v[i - 2] < v[i]) &&
                (std::find(d.begin(), d.end(), Cell{r, c}) != d.end() ||
                 std::find(d.begin(), d.end(), Cell{-r, -c}) != d.end());
        }
        total += ok;
      } while (std::next_permutation(v.begin(), v.end()));
    }
    ck(offset_memory_pair_layouts(h, w, d) == total);
  }
  std::cout << count48 << " independent grid checks passed\n";
}
