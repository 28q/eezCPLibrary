#include "../daily/algorithm/StraightBinaryRuns.hpp"
#include "../daily/algorithm/PolarEdgeJigsaw.hpp"
#include "../daily/algorithm/QuarterTurnPolylineKey.hpp"
#include "../daily/algorithm/ExposedDiscPairRemoval.hpp"
#include "../daily/algorithm/CompactingPairPatience.hpp"
#include "../daily/algorithm/OrthogonalRoyalMoveAudit.hpp"
#include "../daily/algorithm/RotatedPatchOccurrences.hpp"
#include "../daily/algorithm/TiltedBoxFill.hpp"
#include "../daily/algorithm/ConsecutiveRoomRun.hpp"
#include "../daily/algorithm/EqualAreaRibbonCuts.hpp"
#include <cassert>
#include <source_location>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::board;
int ct;
void ck(bool ok, std::source_location loc = std::source_location::current()) {
  if (!ok) {
    std::cerr << "comparison " << ct << " line " << loc.line() << "\n";
  }
  assert(ok);
  ++ct;
}
int main() {
  std::mt19937 rng(1744);
  auto R = [&](int n) { return int(rng() % n); };
  for (int h = 1; h <= 3; ++h) {
    for (int w = 1; w <= 4; ++w) {
      for (int m = 0; m < (1 << (h * w)); ++m) {
        Bits b(h, std::string(w, '0'));
        for (int p = 0; p < h * w; ++p) {
          b[p / w][p % w] += m >> p & 1;
        }
        auto z = straight_binary_runs(b);
        constexpr int dr[] = {0, 1, 1, 1}, dc[] = {1, 0, 1, -1};
        for (int d = 0; d < 4; ++d) {
          int best = 0;
          for (int p = 0; p < h * w; ++p) {
            for (int k = 1; k <= h + w; ++k) {
              int r = p / w + (k - 1) * dr[d], c = p % w + (k - 1) * dc[d];
              if (r < 0 || r >= h || c < 0 || c >= w || b[r][c] == '0') {
                break;
              }
              best = std::max(best, k);
            }
          }
          ck(z[d].length == best && (!best || (z[d].first.r + (best - 1) * dr[d] == z[d].last.r &&
                                               z[d].first.c + (best - 1) * dc[d] == z[d].last.c)));
        }
      }
    }
  }
  for (int k = 0; k < 95; ++k) {
    int h = 1 + R(2), w = 1 + R(2), n = h * w;
    Bits a(n, std::string(4, 'a'));
    for (auto &r : a) {
      for (auto &v : r) {
        v = "aAbB"[R(4)];
      }
    }
    std::vector<int> p(n);
    for (int i = 0; i < n; ++i) {
      p[i] = i;
    }
    std::set<std::vector<std::pair<int, std::string>>> seen;
    do {
      for (int m = 0; m < (1 << (2 * n)); ++m) {
        std::vector<std::pair<int, std::string>> board;
        bool ok = true;
        for (int i = 0; i < n; ++i) {
          std::string s = a[p[i]];
          int r = (m >> (2 * i)) & 3;
          std::rotate(s.begin(), s.begin() + r, s.end());
          if (i >= w) {
            ok &= std::abs(board[i - w].second[2] - s[0]) == 32;
          }
          if (i % w) {
            ok &= std::abs(board[i - 1].second[1] - s[3]) == 32;
          }
          board.emplace_back(p[i], s);
        }
        if (ok) {
          seen.insert(board);
        }
      }
    } while (std::next_permutation(p.begin(), p.end()));
    auto z = polar_edge_jigsaw(h, w, a);
    ck(z.count == seen.size());
    if (z.count) {
      std::vector<std::pair<int, std::string>> b;
      for (auto [i, r] : z.example) {
        auto s = a[i];
        std::rotate(s.begin(), s.begin() + r, s.end());
        b.emplace_back(i, s);
      }
      ck(seen.contains(b));
    }
  }
  for (int k = 0; k < 1200; ++k) {
    int n = 1 + R(8);
    std::vector<Cell> a(n), b;
    for (auto &p : a) {
      p = {R(21) - 10, R(21) - 10};
    }
    b = a;
    int turn = R(4), flip = R(2);
    for (auto &p : b) {
      for (int z = 0; z < turn; ++z) {
        p = {p.c, -p.r};
      }
      p.r += 33;
      p.c -= 15;
    }
    if (flip) {
      std::reverse(b.begin(), b.end());
    }
    if (R(2)) {
      ++b[R(n)].r;
    }
    bool ok = false;
    auto v = a;
    for (int d = 0; d < 8; ++d) {
      bool good = true;
      for (int i = 0; i < n; ++i) {
        good &= b[i].r - b[0].r == v[i].r - v[0].r && b[i].c - b[0].c == v[i].c - v[0].c;
      }
      ok |= good;
      for (auto &p : v) {
        p = {p.c, -p.r};
      }
      if (d == 3) {
        std::reverse(v.begin(), v.end());
      }
    }
    ck((quarter_turn_polyline_key(a) == quarter_turn_polyline_key(b)) == ok);
  }
  for (int k = 0; k < 600; ++k) {
    int n = 1 + R(8);
    std::vector<StackedColorDisc> a;
    for (int i = 0; i < n; ++i) {
      a.push_back({R(12), R(12), 1 + R(4), R(3)});
    }
    auto exposed = [&](int i, unsigned s) {
      for (int j = 0; j < i; ++j) {
        if ((s >> j & 1) &&
            std::hypot(a[j].x - a[i].x, a[j].y - a[i].y) < a[j].radius + a[i].radius) {
          return false;
        }
      }
      return true;
    };
    std::set<unsigned> q{(1U << n) - 1};
    int best = n;
    while (!q.empty()) {
      auto u = *q.begin();
      q.erase(q.begin());
      best = std::min(best, std::popcount(u));
      for (int i = 0; i < n; ++i) {
        if ((u >> i & 1) && exposed(i, u)) {
          for (int j = 0; j < i; ++j) {
            if ((u >> j & 1) && exposed(j, u) && a[j].color == a[i].color) {
              q.insert(u ^ (1U << i) ^ (1U << j));
            }
          }
        }
      }
    }
    auto z = exposed_disc_pair_removal(a);
    unsigned m = (1U << n) - 1;
    for (auto [i, j] : z) {
      ck(i != j && (m >> i & 1) && (m >> j & 1) && exposed(i, m) && exposed(j, m) &&
         a[i].color == a[j].color);
      m ^= (1U << i) | (1U << j);
    }
    ck(std::popcount(m) == best);
  }
  for (int t = 0; t < 500; ++t) {
    int n = 1 + R(10), w = 1 + R(5);
    std::vector<int> a(n);
    for (int &v : a) {
      v = R(4);
    }
    auto rec = [&](auto &&self, std::vector<int> b) -> int {
      int best = b.size();
      for (int i = 0; i < int(b.size()); ++i) {
        for (int j = 0; j < i; ++j) {
          if (b[i] == b[j] && std::max(i / w - j / w, std::abs(i % w - j % w)) == 1) {
            auto v = b;
            v.erase(v.begin() + i);
            v.erase(v.begin() + j);
            best = std::min(best, self(self, v));
          }
        }
      }
      return best;
    };
    auto z = compacting_pair_patience(a, w);
    std::vector<int> ids(n);
    for (int i = 0; i < n; ++i) {
      ids[i] = i;
    }
    for (auto [x, y] : z.removals) {
      int i = std::find(ids.begin(), ids.end(), x) - ids.begin(),
          j = std::find(ids.begin(), ids.end(), y) - ids.begin();
      ck(i < j && j < int(ids.size()) && a[x] == a[y] &&
         std::max(j / w - i / w, std::abs(i % w - j % w)) == 1);
      ids.erase(ids.begin() + j);
      ids.erase(ids.begin() + i);
    }
    ck(z.left == int(ids.size()) && z.left == rec(rec, a));
  }
  for (int h = 1; h <= 4; ++h) {
    for (int w = 1; w <= 4; ++w) {
      int n = h * w;
      for (int s = 0; s < n; ++s) {
        for (int q = 0; q < n; ++q) {
          for (int e = 0; e < n; ++e) {
            auto point = [&](int p) { return Cell{p / w, p % w}; };
            auto line = [&](int from, int wall) {
              std::set<int> x;
              for (auto [dy, dx] :
                   std::array<std::pair<int, int>, 4>{{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}}) {
                for (int i = 1;; ++i) {
                  int r = from / w + i * dy, c = from % w + i * dx;
                  if (r < 0 || c < 0 || r >= h || c >= w || r * w + c == wall) {
                    break;
                  }
                  x.insert(r * w + c);
                }
              }
              return x;
            };
            auto king = [&](int a, int b) {
              return std::abs(a / w - b / w) + std::abs(a % w - b % w) == 1;
            };
            int ans;
            if (s == q) {
              ans = 0;
            } else if (!line(q, s).contains(e)) {
              ans = 1;
            } else if (king(s, e)) {
              ans = 2;
            } else {
              ans = 4;
              auto fire = line(e, -1);
              for (int j = 0; j < n; ++j) {
                if (king(s, j) && j != e && !fire.contains(j)) {
                  ans = 3;
                }
              }
            }
            ck(int(orthogonal_royal_move_audit(h, w, point(s), point(q), point(e)).status) == ans);
          }
        }
      }
    }
  }
  for (int t = 0; t < 900; ++t) {
    int h = 1 + R(5), w = 1 + R(4), u = 1 + R(3), v = 1 + R(4);
    Bits a(h, std::string(w, 'a')), p(u, std::string(v, 'a'));
    for (auto &x : a) {
      for (char &c : x) {
        c += R(2);
      }
    }
    for (auto &x : p) {
      for (char &c : x) {
        c += R(2);
      }
    }
    auto z = rotated_patch_occurrences(a, p);
    for (int d = 0; d < 4; ++d) {
      std::vector<Cell> b;
      for (int r = 0; r + (d % 2 ? v : u) <= h; ++r) {
        for (int c = 0; c + (d % 2 ? u : v) <= w; ++c) {
          bool ok = true;
          for (int i = 0; i < u; ++i) {
            for (int j = 0; j < v; ++j) {
              int dy = d == 0 ? i : d == 1 ? j : d == 2 ? u - 1 - i : v - 1 - j;
              int dx = d == 0 ? j : d == 1 ? u - 1 - i : d == 2 ? v - 1 - j : i;
              ok &= p[i][j] == a[r + dy][c + dx];
            }
          }
          if (ok) {
            b.push_back({r, c});
          }
        }
      }
      ck(z[d] == b);
    }
  }
  for (int i = 0; i < 1200; ++i) {
    long double l = 1 + R(20), w = 1 + R(10), h = 1 + R(20), angle = R(90),
                initial = (l * w * h) * R(101) / 100;
    auto z = tilted_box_fill(l, w, h, angle, initial);
    using P = std::pair<long double, long double>;
    std::vector<P> rect = {{0, 0}, {l, 0}, {l, h}, {0, h}}, clipped;
    const long double m = std::tan(angle * std::acos(-1.L) / 180);
    auto side = [&](P p) { return h - p.second - m * p.first; };
    for (int j = 0; j < 4; ++j) {
      auto a = rect[j], b = rect[(j + 1) % 4];
      long double va = side(a), vb = side(b);
      if (va >= 0) {
        clipped.push_back(a);
      }
      if ((va < 0) != (vb < 0)) {
        long double t = va / (va - vb);
        clipped.emplace_back(a.first + t * (b.first - a.first),
                             a.second + t * (b.second - a.second));
      }
    }
    long double volume = 0;
    for (std::size_t j = 0; j < clipped.size(); ++j) {
      auto a = clipped[j], b = clipped[(j + 1) % clipped.size()];
      volume += a.first * b.second - a.second * b.first;
    }
    volume = std::abs(volume) * w / 2;
    ck(std::abs(z.left - std::min(volume, initial)) < 1e-9L &&
       std::abs(initial - z.left - z.spilled) < 1e-9L);
  }
  for (int t = 0; t < 1500; ++t) {
    int h = 1 + R(5), w = 1 + R(5), n = h * w;
    std::vector<int> v(n);
    for (int i = 0; i < n; ++i) {
      v[i] = i + 1;
    }
    std::shuffle(v.begin(), v.end(), rng);
    Matrix a(h, std::vector<int>(w));
    for (int i = 0; i < n; ++i) {
      a[i / w][i % w] = v[i];
    }
    int len = 0, start = -1;
    for (int i = 0; i < n; ++i) {
      int p = i, l = 1;
      for (;;) {
        int q = 0;
        while (q < n &&
               (v[q] != v[p] + 1 || std::abs(q / w - p / w) + std::abs(q % w - p % w) != 1)) {
          ++q;
        }
        if (q == n) {
          break;
        }
        p = q;
        ++l;
      }
      if (l > len || (l == len && v[i] < start)) {
        len = l;
        start = v[i];
      }
    }
    auto z = consecutive_room_run(a);
    ck(z.start == start && int(z.path.size()) == len);
    for (int i = 0; i < len; ++i) {
      ck(a[z.path[i].r][z.path[i].c] == start + i);
    }
  }
  for (int t = 0; t < 700; ++t) {
    int n = 2 + R(10), g = 2 + R(10);
    std::vector<RibbonPoint> a, b;
    for (int j = 0; j < n; ++j) {
      long double y = R(8);
      a.push_back({static_cast<long double>(j), y});
      b.push_back({static_cast<long double>(j), y + 1 + R(8)});
    }
    auto ref = [&](long double x) {
      long double area = 0;
      for (int i = 1; i < n; ++i) {
        long double tt = std::clamp(x - i + 1, 0.L, 1.L), s = b[i - 1].y - a[i - 1].y,
                    e = b[i].y - a[i].y;
        area += tt * (s + (e - s) * tt / 2);
      }
      return area;
    };
    auto z = equal_area_ribbon_cuts(a, b, g);
    ck(std::abs(z.area - ref(n - 1)) < 1e-8L);
    for (int i = 1; i < g; ++i) {
      ck(std::abs(ref(z.cuts[i - 1]) - z.area * i / g) < 1e-8L);
    }
  }
  std::cout << ct << " independent grid checks passed\n";
}
