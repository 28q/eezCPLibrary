#include "../daily/algorithm/EvenNeighborhoodCompletion.hpp"
#include "../daily/algorithm/KnightThreatKingRoute.hpp"
#include "../daily/algorithm/ThreeLineRotationPuzzle.hpp"
#include "../daily/algorithm/RotatedBoardWrap.hpp"
#include "../daily/algorithm/BaselineCirclePacking.hpp"
#include "../daily/algorithm/RegularPolygonAxisBox.hpp"
#include "../daily/algorithm/ChosenClusterGravity.hpp"
#include "../daily/algorithm/DiceSilhouettePips.hpp"
#include "../daily/algorithm/FleetDamageRegister.hpp"
#include "../daily/algorithm/MatchstickSquareRemoval.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::board;
int checks;
void ck(bool x) {
  assert(x);
  ++checks;
}
int main() {
  std::mt19937 rng(8987);
  auto R = [&](int n) { return int(rng() % n); };
  for (int h = 1; h <= 3; ++h) {
    for (int w = 1; w <= 4; ++w) {
      int n = h * w;
      std::vector<unsigned> good;
      for (unsigned m = 0; m < (1U << n); ++m) {
        bool ok = true;
        for (int p = 0; p < n; ++p) {
          int count = 0;
          for (int q = 0; q < n; ++q) {
            if (std::abs(p / w - q / w) + std::abs(p % w - q % w) == 1) {
              count += m >> q & 1U;
            }
          }
          ok &= count % 2 == 0;
        }
        if (ok) {
          good.push_back(m);
        }
      }
      for (unsigned m = 0; m < (1U << n); ++m) {
        Bits a(h, std::string(w, '0'));
        for (int p = 0; p < n; ++p) {
          a[p / w][p % w] += m >> p & 1U;
        }
        int best = n + 1;
        for (auto g : good) {
          if ((g & m) == m) {
            best = std::min(best, std::popcount(g ^ m));
          }
        }
        auto z = even_neighborhood_completion(a);
        if (z) {
          unsigned val = 0;
          for (int p = 0; p < n; ++p) {
            val |= unsigned(z->board[p / w][p % w] - '0') << p;
          }
          ck(std::find(good.begin(), good.end(), val) != good.end() && (val & m) == m &&
             z->added == best);
        } else {
          ck(best > n);
        }
      }
    }
  }
  for (int t = 0; t < 1100; ++t) {
    int h = 1 + R(4), w = 2 + R(4), n = h * w, s = R(n), e = R(n - 1);
    if (e >= s) {
      ++e;
    }
    Bits a(h, std::string(w, '.'));
    for (auto &r : a) {
      for (auto &x : r) {
        if (R(5) == 0) {
          x = 'Z';
        }
      }
    }
    a[s / w][s % w] = 'A';
    a[e / w][e % w] = 'B';
    auto free = [&](int p) {
      if (p == s || p == e) {
        return true;
      }
      if (a[p / w][p % w] == 'Z') {
        return false;
      }
      for (int q = 0; q < n; ++q) {
        if (a[q / w][q % w] == 'Z' && std::abs(q / w - p / w) * std::abs(q % w - p % w) == 2) {
          return false;
        }
      }
      return true;
    };
    std::vector<int> d(n, 9999);
    d[s] = 0;
    for (int rep = 0; rep < n; ++rep) {
      for (int p = 0; p < n; ++p) {
        if (free(p)) {
          for (int q = 0; q < n; ++q) {
            if (free(q) && std::abs(p / w - q / w) <= 1 && std::abs(p % w - q % w) <= 1) {
              d[q] = std::min(d[q], 1 + d[p]);
            }
          }
        }
      }
    }
    auto z = knight_threat_king_route(a);
    if (!z) {
      ck(d[e] == 9999);
      continue;
    }
    bool valid = z->front() == (Cell{s / w, s % w}) && z->back() == (Cell{e / w, e % w});
    for (std::size_t i = 1; i < z->size(); ++i) {
      auto p = (*z)[i - 1], q = (*z)[i];
      valid &= std::max(std::abs(q.r - p.r), std::abs(q.c - p.c)) == 1 && free(q.r * w + q.c);
    }
    ck(valid && int(z->size()) == d[e] + 1);
  }
  using A = std::array<int, 9>;
  A goal{1, 2, 3, 4, 5, 6, 7, 8, 9};
  auto shift = [](A a, int v, bool rev) {
    auto b = a;
    for (int i = 0; i < 3; ++i) {
      if (v < 3) {
        b[3 * v + (i + (rev ? 2 : 1)) % 3] = a[3 * v + i];
      } else {
        b[3 * ((i + (rev ? 1 : 2)) % 3) + v - 3] = a[3 * i + v - 3];
      }
    }
    return b;
  };
  std::map<A, int> dist{{goal, 0}};
  std::vector<A> front{goal};
  for (std::size_t i = 0; i < front.size(); ++i) {
    auto a = front[i];
    if (dist[a] == 5) {
      continue;
    }
    for (int t = 0; t < 6; ++t) {
      auto b = shift(a, t, true);
      if (dist.emplace(b, dist[a] + 1).second) {
        front.push_back(b);
      }
    }
  }
  for (auto a : front) {
    auto v = three_line_rotation_puzzle(a);
    ck(v && int(v->size()) == dist[a]);
    for (int t : *v) {
      a = shift(a, t, false);
    }
    ck(a == goal);
  }
  std::swap(goal[0], goal[1]);
  ck(!three_line_rotation_puzzle(goal));
  auto eq = [](long double a, long double b) {
    return std::abs(a - b) < 1e-8L * (1 + std::abs(a) + std::abs(b));
  };
  for (int t = 0; t < 600; ++t) {
    int n = 1 + R(10), gap = R(5), w = 1 + R(9), h = 1 + R(9), deg = R(360);
    long double angle = -deg * std::acos(-1.L) / 180;
    std::vector<WrappedBoard> b;
    for (int i = 0; i < n; ++i) {
      b.push_back({i * (w + gap) * std::cos(angle), i * (w + gap) * std::sin(angle),
                   static_cast<long double>(w), static_cast<long double>(h),
                   static_cast<long double>(deg)});
    }
    auto z = rotated_board_wrap(b);
    ck(eq(z.area, n * w * h) && eq(z.frame, h * (n * w + (n - 1) * gap)) &&
       eq(z.utilization, z.area / z.frame));
  }
  for (int t = 0; t < 500; ++t) {
    int n = 1 + R(7);
    std::vector<long double> r(n);
    for (auto &v : r) {
      v = 1 + R(8);
    }
    auto z = baseline_circle_packing(r);
    std::vector<int> perm(n);
    for (int i = 0; i < n; ++i) {
      perm[i] = i;
    }
    long double best = 1e30L;
    do {
      std::vector<std::vector<long double>> d(n + 2, std::vector<long double>(n + 2, -1e30L));
      for (int i = 0; i < n; ++i) {
        d[0][i + 1] = d[i + 1][n + 1] = r[perm[i]];
        for (int j = i + 1; j < n; ++j) {
          d[i + 1][j + 1] = std::sqrt((r[perm[i]] + r[perm[j]]) * (r[perm[i]] + r[perm[j]]) -
                                      (r[perm[i]] - r[perm[j]]) * (r[perm[i]] - r[perm[j]]));
        }
      }
      for (int k = 1; k <= n; ++k) {
        for (int i = 0; i < k; ++i) {
          for (int j = k + 1; j <= n + 1; ++j) {
            d[i][j] = std::max(d[i][j], d[i][k] + d[k][j]);
          }
        }
      }
      best = std::min(best, d[0][n + 1]);
    } while (std::next_permutation(perm.begin(), perm.end()));
    ck(eq(z.width, best));
    for (int i = 0; i < n; ++i) {
      ck(z.x[i] + 1e-9L >= r[i] && z.x[i] + r[i] <= z.width + 1e-9L);
      for (int j = 0; j < i; ++j) {
        auto dx = z.x[i] - z.x[j], dy = r[i] - r[j];
        ck(dx * dx + dy * dy + 1e-8L >= (r[i] + r[j]) * (r[i] + r[j]));
      }
    }
  }
  for (int t = 0; t < 1500; ++t) {
    int n = 3 + R(38), x = R(80) - 40, y = R(80) - 40, r = 1 + R(20);
    long double phi = R(1000) * 0.003L;
    std::vector<RegularBoxPoint> a;
    for (int i = 0; i < n; ++i) {
      auto theta = phi + i * 2 * std::acos(-1.L) / n;
      a.push_back({x + r * std::cos(theta), y + r * std::sin(theta)});
    }
    std::shuffle(a.begin(), a.end(), rng);
    auto b = regular_polygon_axis_box(n, a[0], a[1], a[2]);
    long double xmin = a[0].x, xmax = xmin, ymin = a[0].y, ymax = ymin;
    for (auto p : a) {
      xmin = std::min(xmin, p.x);
      xmax = std::max(xmax, p.x);
      ymin = std::min(ymin, p.y);
      ymax = std::max(ymax, p.y);
    }
    ck(eq(b.xmin, xmin) && eq(b.xmax, xmax) && eq(b.ymin, ymin) && eq(b.ymax, ymax));
  }
  auto region = [](const Bits &a, int p, auto eligible) {
    int h = a.size(), w = a.front().size();
    std::set<int> s{p};
    for (int rep = 0; rep < h * w; ++rep) {
      for (int q = 0; q < h * w; ++q) {
        if (eligible(a[q / w][q % w])) {
          for (int v : s) {
            if (std::abs(v / w - q / w) + std::abs(v % w - q % w) == 1) {
              s.insert(q);
              break;
            }
          }
        }
      }
    }
    return s;
  };
  for (int t = 0; t < 900; ++t) {
    int h = 1 + R(4), w = 1 + R(5);
    Bits b(h, std::string(w, 'a'));
    for (auto &r : b) {
      for (auto &v : r) {
        v = char('a' + R(4));
      }
    }
    auto ref = b;
    std::vector<Cell> moves;
    std::vector<int> gone;
    for (int i = 0; i < 10; ++i) {
      Cell p{R(h), R(w)};
      moves.push_back(p);
      gone.push_back(0);
      char x = ref[p.r][p.c];
      if (x == '.') {
        continue;
      }
      auto s = region(ref, p.r * w + p.c, [&](char v) { return v == x; });
      if (s.size() < 2) {
        continue;
      }
      gone.back() = s.size();
      for (int q : s) {
        ref[q / w][q % w] = '.';
      }
      for (int k = 0; k < h; ++k) {
        for (int r = 1; r < h; ++r) {
          for (int c = 0; c < w; ++c) {
            if (ref[r][c] == '.') {
              std::swap(ref[r][c], ref[r - 1][c]);
            }
          }
        }
      }
      for (int k = 0; k < w; ++k) {
        for (int c = 0; c + 1 < w; ++c) {
          if (ref[h - 1][c] == '.') {
            for (int r = 0; r < h; ++r) {
              std::swap(ref[r][c], ref[r][c + 1]);
            }
          }
        }
      }
    }
    auto z = chosen_cluster_gravity(b, moves);
    ck(z.board == ref && z.removed == gone);
  }
  for (int t = 0; t < 1700; ++t) {
    int h = 1 + R(5), w = 1 + R(5);
    Bits a(h, std::string(w, '.'));
    for (auto &r : a) {
      for (auto &v : r) {
        v = ".*X"[R(3)];
      }
    }
    auto z = dice_silhouette_pips(a);
    std::set<int> seen;
    int n = 0;
    for (int p = 0; p < h * w; ++p) {
      if (a[p / w][p % w] != '.' && !seen.contains(p)) {
        auto body = region(a, p, [](char x) { return x != '.'; });
        std::set<int> dots;
        int k = 0;
        for (int q : body) {
          if (a[q / w][q % w] == 'X' && !dots.contains(q)) {
            auto d = region(a, q, [](char x) { return x == 'X'; });
            dots.insert(d.begin(), d.end());
            ++k;
          }
        }
        ck(z[n].cells == int(body.size()) && z[n].pips == k);
        ++n;
        seen.insert(body.begin(), body.end());
      }
    }
    ck(n == int(z.size()));
  }
  for (int t = 0; t < 950; ++t) {
    int h = 1 + R(4), w = 1 + R(4);
    Bits a(h, std::string(w, '.'));
    for (auto &r : a) {
      for (auto &v : r) {
        v = ".@x"[R(3)];
      }
    }
    FleetDamageRegister z(a);
    auto count = [&]() {
      std::set<int> seen;
      int k = 0;
      for (int p = 0; p < h * w; ++p) {
        if (a[p / w][p % w] == 'x' && !seen.contains(p)) {
          auto v = region(a, p, [](char c) { return c != '.'; });
          seen.insert(v.begin(), v.end());
          ++k;
        }
      }
      return k;
    };
    for (int it = 0; it < 10; ++it) {
      int r = R(h), c = R(w), before = count();
      if (a[r][c] == 'x') {
        a[r][c] = '@';
      }
      int after = count();
      ck(z.afloat() == before && z.hit({r, c}) == (after < before) && z.afloat() == after);
    }
  }
  for (int n = 1; n <= 2; ++n) {
    int s = 2 * n + 1, e = 2 * n * (n + 1);
    std::vector<unsigned> squares;
    for (int k = 1; k <= n; ++k) {
      for (int y = 0; y + k <= n; ++y) {
        for (int x = 0; x + k <= n; ++x) {
          unsigned m = 0;
          for (int j = 0; j < e; ++j) {
            int yy = j / s, xx = j % s;
            if (xx < n) {
              if ((yy == y || yy == y + k) && x <= xx && xx < x + k) {
                m |= 1U << j;
              }
            } else if ((xx - n == x || xx - n == x + k) && y <= yy && yy < y + k) {
              m |= 1U << j;
            }
          }
          squares.push_back(m);
        }
      }
    }
    unsigned lim = 1U << e;
    std::vector<int> d(lim, 100);
    for (unsigned u = 0; u < lim; ++u) {
      bool ok =
          std::none_of(squares.begin(), squares.end(), [&](unsigned k) { return (k & u) == k; });
      if (ok) {
        d[u] = 0;
      } else {
        for (int j = 0; j < e; ++j) {
          if (u >> j & 1U) {
            d[u] = std::min(d[u], 1 + d[u ^ (1U << j)]);
          }
        }
      }
      std::vector<int> miss;
      for (int j = 0; j < e; ++j) {
        if (!(u >> j & 1U)) {
          miss.push_back(j);
        }
      }
      auto v = matchstick_square_removal(n, miss);
      unsigned z = u;
      for (int edge : v) {
        z &= ~(1U << edge);
      }
      ck(int(v.size()) == d[u] && d[z] == 0);
    }
  }
  std::cout << checks << " independent grid checks passed\n";
}
