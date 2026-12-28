#include "../daily/algorithm/CubeShadowOrientation.hpp"
#include "../daily/algorithm/AdversarialOminoRectangle.hpp"
#include "../daily/algorithm/OccupiedRectangleMeetingHome.hpp"
#include "../daily/algorithm/DirectionalTollDeliveries.hpp"
#include "../daily/algorithm/PersistentMagnifiedPatch.hpp"
#include "../daily/algorithm/RigidSegmentMotion.hpp"
#include "../daily/algorithm/SingleDiskRopeRoute.hpp"
#include "../daily/algorithm/EquispacedPolylineStops.hpp"
#include "../daily/algorithm/CylindricalOtherContinents.hpp"
#include "../daily/algorithm/LexicographicGardenColoring.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace eez::daily::board;
int ct;
void ck(bool v) {
  assert(v);
  ++ct;
}
int main() {
  std::mt19937 rng(1513487);
  auto R = [&](int n) { return int(rng() % n); };
  for (int i = 0; i <= 1000; ++i) {
    auto target = 1 + (std::sqrt(3.L) - 1) * i / 1000;
    auto a = cube_shadow_orientation(target);
    using P = std::pair<long double, long double>;
    std::vector<P> pts;
    for (int m = 0; m < 8; ++m) {
      P p{};
      for (int z = 0; z < 3; ++z) {
        p.first += (m >> z & 1 ? 1 : -1) * a[z][0];
        p.second += (m >> z & 1 ? 1 : -1) * a[z][2];
      }
      pts.push_back(p);
    }
    std::sort(pts.begin(), pts.end());
    std::vector<P> hull;
    auto cross = [](P p, P q, P r) {
      return (q.first - p.first) * (r.second - p.second) -
             (q.second - p.second) * (r.first - p.first);
    };
    for (int s = 0; s < 2; ++s) {
      auto base = hull.size();
      for (auto p : pts) {
        while (hull.size() >= base + 2 && cross(hull[hull.size() - 2], hull.back(), p) <= 1e-18L) {
          hull.pop_back();
        }
        hull.push_back(p);
      }
      hull.pop_back();
      std::reverse(pts.begin(), pts.end());
    }
    long double area = 0;
    for (std::size_t j = 0; j < hull.size(); ++j) {
      area += cross({0, 0}, hull[j], hull[(j + 1) % hull.size()]) / 2;
    }
    ck(std::abs(area - target) < 1e-9L);
  }
  using Tile = std::vector<std::pair<int, int>>;
  auto normalize = [](Tile p) {
    int a = p[0].first, b = p[0].second;
    for (auto [x, y] : p) {
      a = std::min(a, x);
      b = std::min(b, y);
    }
    for (auto &[x, y] : p) {
      x -= a;
      y -= b;
    }
    std::sort(p.begin(), p.end());
    return p;
  };
  std::set<Tile> shapes{Tile{{0, 0}}};
  for (int x = 1; x <= 6; ++x) {
    if (x > 1) {
      std::set<Tile> newshapes;
      for (auto const &p : shapes) {
        for (auto [r, c] : p) {
          for (int d = 0; d < 4; ++d) {
            auto v = p;
            auto u = std::pair{r + detail::dr[d], c + detail::dc[d]};
            if (std::find(v.begin(), v.end(), u) != v.end()) {
              continue;
            }
            v.push_back(u);
            newshapes.insert(normalize(v));
          }
        }
      }
      shapes.swap(newshapes);
    }
    for (int h = 1; h <= 4; ++h) {
      for (int w = 1; w <= 6; ++w) {
        int n = h * w;
        if (n > 18 || n % x) {
          continue;
        }
        std::map<Tile, std::vector<unsigned>> layouts;
        std::vector<unsigned> all;
        for (auto p : shapes) {
          Tile q = p, canon = p;
          for (int t = 0; t < 8; ++t) {
            canon = std::min(canon, normalize(q));
            for (auto &[r, c] : q) {
              int a = r;
              r = -c;
              c = a;
              if (t == 3) {
                c = -c;
              }
            }
          }
          layouts[canon];
          for (int dr = 0; dr < h; ++dr) {
            for (int dc = 0; dc < w; ++dc) {
              unsigned m = 0;
              for (auto [r, c] : p) {
                if (r + dr >= h || c + dc >= w) {
                  m = 0;
                  break;
                }
                m |= 1U << ((r + dr) * w + c + dc);
              }
              if (m) {
                layouts[canon].push_back(m);
                all.push_back(m);
              }
            }
          }
        }
        std::map<unsigned, bool> cache{{0, true}};
        auto fill = [&](auto &&self, unsigned rem) -> bool {
          if (cache.contains(rem)) {
            return cache[rem];
          }
          unsigned bit = rem & (~rem + 1U);
          for (unsigned m : all) {
            if ((m & bit) && (m & rem) == m && self(self, rem ^ m)) {
              return cache[rem] = true;
            }
          }
          return cache[rem] = false;
        };
        bool can = true;
        for (auto const &[_, v] : layouts) {
          bool win = false;
          for (unsigned m : v) {
            if (fill(fill, ((1U << n) - 1) ^ m)) {
              win = true;
              break;
            }
          }
          can &= win;
        }
        ck(adversarial_omino_rectangle(x, h, w) == can);
      }
    }
  }
  for (int t = 0; t < 650; ++t) {
    std::vector<MeetingHomeBlock> a;
    std::vector<std::pair<int, int>> homes;
    for (int i = 0; i < 1 + int(t % 5); ++i) {
      int x = 6 * i - 18, y = R(11) - 5, w = 1 + R(3), h = 1 + R(3);
      a.push_back({x, y, x + w - 1, y + h - 1});
      for (int u = x; u < x + w; ++u) {
        for (int v = y; v < y + h; ++v) {
          homes.emplace_back(u, v);
        }
      }
    }
    long long best = 1LL << 60;
    std::pair<int, int> p{};
    for (auto u : homes) {
      int s = 0;
      for (auto v : homes) {
        s += std::abs(u.first - v.first) + std::abs(u.second - v.second);
      }
      if (s < best || (s == best && u < p)) {
        best = s;
        p = u;
      }
    }
    auto z = occupied_rectangle_meeting_home(a);
    ck(z.distance == best && std::pair{z.x, z.y} == p);
  }
  for (int t = 0; t < 500; ++t) {
    int h = 1 + R(2), w = 2 + R(2), n = h * w, T = R(5), customer = 1 + R(n - 1);
    std::array<DeliveryToll, 4> f;
    for (auto &v : f) {
      v = {"+-*/"[R(4)], 1 + R(4)};
    }
    int pay = 1 + R(4);
    std::optional<std::int64_t> best;
    auto rec = [&](auto &&self, int p, int steps, int money, bool done) -> void {
      if (!steps) {
        if (done) {
          best = std::max(best.value_or(-999999), std::int64_t(money));
        }
        return;
      }
      for (int q = 0; q < n; ++q) {
        int dy = q / w - p / w, dx = q % w - p % w;
        if (std::abs(dy) + std::abs(dx) > 1) {
          continue;
        }
        int val = money;
        if (p != q) {
          auto op = f[dy < 0 ? 0 : dx > 0 ? 1 : dy > 0 ? 2 : 3];
          switch (op.op) {
          case '+':
            val += op.v;
            break;
          case '-':
            val -= op.v;
            break;
          case '*':
            val *= op.v;
            break;
          default:
            val = static_cast<int>(std::floor(static_cast<double>(val) / op.v));
          }
        }
        self(self, q, steps - 1, val, done);
        if (q == customer && !done) {
          self(self, q, steps - 1, val + pay, true);
        }
      }
    };
    rec(rec, 0, T, 0, false);
    ck(directional_toll_deliveries(h, w, {0, 0}, T, f, {{{customer / w, customer % w}, pay}}) ==
       best);
  }
  for (int h = 1; h <= 3; ++h) {
    for (int w = 1; w <= 3; ++w) {
      for (int m = 0; m < (1 << (h * w)); ++m) {
        Bits a(h, std::string(w, 'W'));
        for (int i = 0; i < h * w; ++i) {
          if (m >> i & 1) {
            a[i / w][i % w] = 'B';
          }
        }
        int best = 0;
        for (int dr = 0; dr <= 4 * h - h; ++dr) {
          for (int dc = 0; dc <= 4 * w - w; ++dc) {
            unsigned ok = 0;
            for (int i = 0; i < h * w; ++i) {
              if (a[i / w][i % w] == a[(i / w + dr) / 4][(i % w + dc) / 4]) {
                ok |= 1U << i;
              }
            }
            while (ok) {
              int p = std::countr_zero(ok);
              unsigned s = 1U << p;
              bool change = true;
              while (change) {
                change = false;
                for (int u = 0; u < h * w; ++u) {
                  if ((s >> u & 1) == 0 && (ok >> u & 1)) {
                    for (int v = 0; v < h * w; ++v) {
                      if ((s >> v & 1) && std::abs(v / w - u / w) + std::abs(v % w - u % w) == 1) {
                        s |= 1U << u;
                        change = true;
                        break;
                      }
                    }
                  }
                }
              }
              ok ^= s;
              best = std::max(best, std::popcount(s));
            }
          }
        }
        ck(int(persistent_magnified_patch(a).size()) == best);
      }
    }
  }
  for (int t = 0; t < 1500; ++t) {
    auto point = [&]() {
      return MotionPoint{static_cast<long double>(R(100) - 50),
                         static_cast<long double>(R(100) - 50)};
    };
    auto a = point(), b = point(), c = point();
    if (a == b) {
      continue;
    }
    int ang = t % 5 ? 1 + R(358) : 0;
    auto rot = std::polar(1.L, ang * std::acos(-1.L) / 180);
    auto A = ang ? c + (a - c) * rot : a + c, B = ang ? c + (b - c) * rot : b + c;
    auto z = rigid_segment_motion(a, b, A, B);
    if (ang) {
      ck(z.kind == SegmentMotionKind::rotate && std::abs(z.degrees - ang) < 1e-7L &&
         std::abs(z.parameter - c) < 1e-7L);
    } else {
      ck(std::abs(z.parameter - c) < 1e-9L && z.kind != (SegmentMotionKind::rotate));
    }
  }
  for (int t = 0; t < 1000; ++t) {
    int r = 1 + R(10), dist = r + 1 + R(20);
    long double theta = R(3140) / 1000.L;
    RopePoint a{static_cast<long double>(dist), 0},
        b = std::polar(static_cast<long double>(dist), theta);
    auto ans = single_disk_rope_route(a, b, {0, 0}, r);
    auto margin = dist * std::cos(theta / 2);
    auto tangent = std::acos(static_cast<long double>(r) / dist);
    auto expected = margin >= r ? 2 * dist * std::sin(theta / 2)
                                : 2 * std::sqrt(dist * dist - r * r) + (theta - 2 * tangent) * r;
    ck(std::abs(ans.length - expected) < 1e-8L);
  }
  for (int t = 0; t < 1000; ++t) {
    int n = 1 + R(10), k = 2 + R(16);
    std::vector<PolylineStop> p{{0, 0}}, samples = p;
    for (int i = 0; i < n; ++i) {
      int d = R(4), len = R(5);
      PolylineStop delta{static_cast<long double>(detail::dr[d]),
                         static_cast<long double>(detail::dc[d])};
      for (int j = 0; j < len; ++j) {
        samples.push_back(samples.back() + delta);
      }
      p.push_back(samples.back());
    }
    auto q = equispaced_polyline_stops(p, k);
    for (int i = 0; i < k; ++i) {
      long double at = static_cast<long double>(samples.size() - 1) * i / (k - 1);
      auto u = std::size_t(at);
      auto expect =
          samples[u] + (at - u) * (samples[std::min(u + 1, samples.size() - 1)] - samples[u]);
      ck(std::abs(q[i] - expect) < 1e-9L);
    }
  }
  for (int t = 0; t < 1200; ++t) {
    int h = 1 + R(4), w = 1 + R(5), n = h * w, s = R(n);
    Bits a(h, std::string(w, 'a'));
    for (auto &r : a) {
      for (auto &v : r) {
        v += R(3);
      }
    }
    std::vector<int> p(n);
    for (int i = 0; i < n; ++i) {
      p[i] = i;
    }
    auto leader = [&](int x) {
      while (p[x] != x) {
        x = p[x];
      }
      return x;
    };
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < i; ++j) {
        if (a[i / w][i % w] == a[j / w][j % w] &&
            ((i % w == j % w && i / w == j / w + 1) ||
             (i / w == j / w && (i % w == j % w + 1 || i % w - j % w == w - 1)))) {
          p[leader(i)] = leader(j);
        }
      }
    }
    std::map<int, int> sizes;
    for (int i = 0; i < n; ++i) {
      if (a[i / w][i % w] == a[s / w][s % w]) {
        ++sizes[leader(i)];
      }
    }
    auto z = cylindrical_other_continents(a, {s / w, s % w});
    ck(z.home == sizes[leader(s)]);
    sizes.erase(leader(s));
    for (auto [cnt, pt] : z.other) {
      int f = leader(pt.r * w + pt.c);
      ck(sizes.contains(f) && sizes[f] == cnt);
      sizes.erase(f);
    }
    ck(sizes.empty());
  }
  for (int t = 0; t < 1000; ++t) {
    int h = 1 + R(2), w = 1 + R(3);
    Bits a(h, std::string(w, '.'));
    for (auto &r : a) {
      for (auto &v : r) {
        if (R(3) == 0) {
          v = char('A' + R(5));
        }
      }
    }
    std::optional<Bits> first;
    auto dfs = [&](auto &&self, Bits &b, int p) -> void {
      if (first) {
        return;
      }
      if (p == h * w) {
        first = b;
        return;
      }
      int r = p / w, c = p % w;
      for (char x = 'A'; x <= 'E'; ++x) {
        if ((a[r][c] != '.' && a[r][c] != x) || (r && b[r - 1][c] == x) ||
            (c && b[r][c - 1] == x)) {
          continue;
        }
        b[r][c] = x;
        self(self, b, p + 1);
      }
    };
    auto b = a;
    dfs(dfs, b, 0);
    ck(lexicographic_garden_coloring(a, "ABCDE") == first);
  }
  std::cout << ct << " independent grid checks passed\n";
}
