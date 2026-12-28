#include "../daily/algorithm/TetheredBalloonCeiling.hpp"
#include "../daily/algorithm/FertilePyramidInventory.hpp"
#include "../daily/algorithm/AxisCornerTriangleCount.hpp"
#include "../daily/algorithm/OverlayIslandContainment.hpp"
#include "../daily/algorithm/StrictGridPeakSearch.hpp"
#include "../daily/algorithm/OrderedMatrixRankIndex.hpp"
#include "../daily/algorithm/CatMouseFoodRace.hpp"
#include "../daily/algorithm/FireShelterDeparture.hpp"
#include "../daily/algorithm/StraightArchipelagoSpanning.hpp"
#include "../daily/algorithm/RollingStoneChutes.hpp"
#include "../daily/algorithm/CityStoreSubsetMedian.hpp"
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int checks = 0;
void ck(bool b) {
  if (!b) {
    throw std::logic_error("check " + std::to_string(checks));
  }
  ++checks;
}
std::mt19937 g(27515);
int rd(int n) { return g() % n; }
int man(int i, int j, int w) { return std::abs(i / w - j / w) + std::abs(i % w - j % w); }
void shapes() {
  for (int it = 0; it < 750; ++it) {
    int h = 1 + rd(6), w = 1 + rd(6), n = h * w;
    Bits a(h, std::string(w, '0')), b = a;
    for (auto *board : {&a, &b}) {
      for (auto &row : *board) {
        for (char &x : row) {
          x += rd(2);
        }
      }
    }
    std::array<std::int64_t, 2> p{};
    std::int64_t tri = 0;
    for (int i = 0; i < n; ++i) {
      int r = i / w, c = i % w;
      for (int d = 0; d < 2; ++d) {
        for (int k = 2; k <= std::min(h, (w + 1) / 2); ++k) {
          bool ok = true;
          for (int z = 0; z < k && ok; ++z) {
            for (int t = -z; t <= z && ok; ++t) {
              int y = r + (d ? -z : z), x = c + t;
              ok = y >= 0 && y < h && x >= 0 && x < w && a[y][x] == '1';
            }
          }
          p[d] += ok;
        }
      }
      if (a[r][c] == '0') {
        continue;
      }
      for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
          tri += y != r && x != c && a[r][x] == '1' && a[y][c] == '1';
        }
      }
    }
    ck(fertile_pyramid_inventory(a) == std::pair{p[0], p[1]});
    ck(axis_corner_triangle_count(a) == tri);
    std::vector<int> group(n, -1);
    auto got = overlay_island_containment(a, b);
    int j = 0;
    for (int s = 0; s < n; ++s) {
      if (b[s / w][s % w] == '1' && group[s] < 0) {
        group[s] = s;
        bool changed = true;
        while (changed) {
          changed = false;
          for (int u = 0; u < n; ++u) {
            if (b[u / w][u % w] == '1' && group[u] < 0) {
              for (int v = 0; v < n; ++v) {
                if (group[v] == s && man(u, v, w) == 1) {
                  group[u] = s;
                  changed = true;
                  break;
                }
              }
            }
          }
        }
        int sz = 0, over = 0;
        for (int u = 0; u < n; ++u) {
          if (group[u] == s) {
            ++sz;
            over += a[u / w][u % w] == '1';
          }
        }
        ck(j < int(got.size()) && got[j].seed == Cell{s / w, s % w} && got[j].cells == sz &&
           got[j].overlap == over);
        ++j;
      }
    }
    ck(j == int(got.size()));
  }
}
void matrices() {
  for (int t = 0; t < 700; ++t) {
    int h = 1 + rd(9), w = 1 + rd(9);
    Matrix a(h, std::vector<std::int32_t>(w));
    std::vector<int> ord(h * w);
    std::iota(ord.begin(), ord.end(), -300);
    std::shuffle(ord.begin(), ord.end(), g);
    for (int i = 0; i < h * w; ++i) {
      a[i / w][i % w] = ord[i];
    }
    auto p = *strict_grid_peak_search(a);
    bool valid = true;
    for (int j = 0; j < h * w; ++j) {
      if (man(j, p.r * w + p.c, w) == 1 && a[j / w][j % w] >= a[p.r][p.c]) {
        valid = false;
      }
    }
    ck(valid);
    ord.clear();
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        a[i][j] = std::max(i ? a[i - 1][j] : -30, j ? a[i][j - 1] : -30) + rd(3);
        ord.push_back(a[i][j]);
      }
    }
    std::sort(ord.begin(), ord.end());
    OrderedMatrixRankIndex idx(a);
    for (int k = 0; k < h * w; ++k) {
      auto v = idx.select(k + 1);
      auto [l, r] = std::equal_range(ord.begin(), ord.end(), ord[k]);
      ck(v.value == ord[k] && v.below == l - ord.begin() && v.at_most == r - ord.begin());
    }
  }
}
void cats() {
  for (int it = 0; it < 210; ++it) {
    int h = 2 + rd(2), w = 2 + rd(2), n = h * w;
    std::vector<int> ids(n);
    std::iota(ids.begin(), ids.end(), 0);
    std::shuffle(ids.begin(), ids.end(), g);
    int f = ids[0], m = ids[1], c = ids[2], mj = rd(4), cj = rd(4);
    Bits b(h, std::string(w, '.'));
    for (int i = 3; i < n; ++i) {
      if (rd(3) == 0) {
        b[ids[i] / w][ids[i] % w] = '#';
      }
    }
    b[f / w][f % w] = 'F';
    b[c / w][c % w] = 'C';
    b[m / w][m % w] = 'M';
    auto legal = [&](int i, int j, int k) {
      if (b[i / w][i % w] == '#' || b[j / w][j % w] == '#' || (i / w != j / w && i % w != j % w) ||
          man(i, j, w) > k) {
        return false;
      }
      for (int x = 0; x < n; ++x) {
        if (b[x / w][x % w] == '#' && man(i, x, w) + man(j, x, w) == man(i, j, w)) {
          return false;
        }
      }
      return true;
    };
    std::vector<std::array<bool, 2>> won(n * n);
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        if (i == f && j != f) {
          won[i * n + j] = {true, true};
        }
      }
    }
    int best = -1;
    for (int t = 1; t <= 2 * n * n; ++t) {
      auto nxt = won;
      for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
          if (i != j && i != f && j != f && b[i / w][i % w] != '#' && b[j / w][j % w] != '#') {
            bool some = false, all = true;
            for (int k = 0; k < n; ++k) {
              if (legal(i, k, mj)) {
                some = some || won[k * n + j][1];
              }
              if (legal(j, k, cj)) {
                all = all && won[i * n + k][0];
              }
            }
            nxt[i * n + j] = {some, all};
          }
        }
      }
      if (nxt[m * n + c][0]) {
        best = t;
        break;
      }
      if (nxt == won) {
        break;
      }
      won.swap(nxt);
    }
    ck(cat_mouse_food_race(b, cj, mj) == best);
  }
}
void fires() {
  for (int it = 0; it < 450; ++it) {
    int h = 2 + rd(4), w = 2 + rd(4), n = h * w;
    Bits b(h, std::string(w, '.'));
    for (auto &row : b) {
      for (char &x : row) {
        x = std::string("....#F")[rd(6)];
      }
    }
    b[0][0] = b[h - 1][w - 1] = '.';
    auto spread = [&](Bits a) {
      auto z = a;
      for (int i = 0; i < n; ++i) {
        if (a[i / w][i % w] == '.') {
          for (int j = 0; j < n; ++j) {
            if (man(i, j, w) == 1 && a[j / w][j % w] == 'F') {
              z[i / w][i % w] = 'F';
            }
          }
        }
      }
      return z;
    };
    auto wait = b;
    int best = -1;
    for (int d = 0; d <= n; ++d) {
      auto a = wait;
      wait = spread(wait);
      if (a[0][0] != '.') {
        break;
      }
      std::set<int> p{0};
      bool ok = false;
      for (int step = 0; step < n && !ok && !p.empty(); ++step) {
        std::set<int> next;
        auto after = spread(a);
        for (int i : p) {
          for (int j = 0; j < n; ++j) {
            if (man(i, j, w) == 1 && a[j / w][j % w] == '.') {
              if (j == n - 1) {
                ok = true;
              } else if (after[j / w][j % w] == '.') {
                next.insert(j);
              }
            }
          }
        }
        p.swap(next);
        a.swap(after);
      }
      if (!ok) {
        break;
      }
      best = d;
    }
    auto v = fire_shelter_departure(b, {0, 0}, {h - 1, w - 1});
    ck(v.possible == (best >= 0));
    if (v.possible) {
      ck((best == n && !v.latest) || (best < n && v.latest == best));
    }
  }
}
void islands() {
  for (int tt = 0; tt < 650; ++tt) {
    int h = 1 + rd(5), w = 1 + rd(5), n = h * w;
    Bits a(h, std::string(w, '0'));
    for (auto &r : a) {
      for (auto &x : r) {
        x += rd(3) == 0;
      }
    }
    std::vector<int> group(n, -1);
    int K = 0;
    for (int i = 0; i < n; ++i) {
      if (group[i] < 0 && a[i / w][i % w] == '1') {
        std::vector<int> q{i};
        group[i] = K;
        for (std::size_t k = 0; k < q.size(); ++k) {
          for (int j = 0; j < n; ++j) {
            if (group[j] < 0 && a[j / w][j % w] == '1' && man(q[k], j, w) == 1) {
              group[j] = K;
              q.push_back(j);
            }
          }
        }
        ++K;
      }
    }
    Matrix d(K, std::vector<std::int32_t>(K, 99999));
    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j < n; ++j) {
        if (group[i] >= 0 && group[j] >= 0 && group[i] != group[j] &&
            (i / w == j / w || i % w == j % w) && man(i, j, w) >= 3) {
          int step = i / w == j / w ? 1 : w;
          bool ok = true;
          for (int v = i + step; v < j; v += step) {
            ok = ok && group[v] < 0;
          }
          if (ok) {
            d[group[j]][group[i]] = d[group[i]][group[j]] =
                std::min(int(d[group[i]][group[j]]), man(i, j, w) - 1);
          }
        }
      }
    }
    int want = 0;
    if (K) {
      std::vector<int> used(K);
      used[0] = 1;
      for (int p = 1; p < K; ++p) {
        int best = 99999, next = -1;
        for (int i = 0; i < K; ++i) {
          for (int j = 0; j < K; ++j) {
            if (used[i] && !used[j] && d[i][j] < best) {
              best = d[i][j];
              next = j;
            }
          }
        }
        if (next < 0) {
          want = -1;
          break;
        }
        used[next] = 1;
        want += best;
      }
    }
    auto v = straight_archipelago_spanning(a);
    ck((v ? v->length : -1) == want);
    if (v) {
      int cost = 0;
      for (auto [u, t] : v->bridges) {
        int i = u.r * w + u.c, j = t.r * w + t.c;
        ck(group[i] >= 0 && group[j] >= 0 && group[i] != group[j] && (u.r == t.r || u.c == t.c));
        cost += man(i, j, w) - 1;
      }
      ck(cost == want && int(v->bridges.size()) == std::max(0, K - 1));
    }
  }
}
void chutes() {
  for (int trial = 0; trial < 650; ++trial) {
    int h = 1 + rd(9), w = 1 + rd(8);
    Bits a(h, std::string(w, '.'));
    for (auto &row : a) {
      for (auto &x : row) {
        if (rd(7) == 0) {
          x = 'X';
        }
      }
    }
    RollingStoneChutes ch(a);
    for (int t = 0; t < 55; ++t) {
      int col = rd(w);
      std::optional<Cell> expect;
      if (a[0][col] == '.') {
        int r = 0, c = col;
        for (; r + 1 < h; ++r) {
          if (a[r + 1][c] == '.') {
            continue;
          }
          if (a[r + 1][c] == 'X') {
            break;
          }
          if (c > 0 && a[r][c - 1] == '.' && a[r + 1][c - 1] == '.') {
            --c;
            continue;
          }
          if (c + 1 < w && a[r][c + 1] == '.' && a[r + 1][c + 1] == '.') {
            ++c;
            continue;
          }
          break;
        }
        a[r][c] = 'O';
        expect = Cell{r, c};
      }
      ck(ch.drop(col) == expect && ch.board() == a);
    }
  }
}
void stores() {
  for (int tt = 0; tt < 590; ++tt) {
    int n = rd(9), m = rd(9), k = rd(n + 1);
    std::vector<Cell> h(m), p(n);
    for (auto *a : {&h, &p}) {
      for (auto &z : *a) {
        z = {rd(11) - 5, rd(11) - 5};
      }
    }
    int best = 99999;
    auto score = [&](int mask) {
      int s = 0;
      for (auto x : h) {
        int d = 99999;
        for (int i = 0; i < n; ++i) {
          if (mask >> i & 1) {
            d = std::min(d, std::abs(x.r - p[i].r) + std::abs(x.c - p[i].c));
          }
        }
        s += d;
      }
      return s;
    };
    for (int mask = 0; mask < 1 << n; ++mask) {
      if (std::popcount(unsigned(mask)) == k) {
        best = std::min(best, score(mask));
      }
    }
    auto v = city_store_subset_median(h, p, k);
    ck(bool(v) == (k != 0 || h.empty()));
    if (v) {
      int mask = 0;
      for (int j : v->second) {
        mask |= 1 << j;
      }
      ck(std::popcount(unsigned(mask)) == k && v->first == best && score(mask) == best);
    }
  }
}
} // namespace
int main() {
  shapes();
  matrices();
  cats();
  fires();
  islands();
  chutes();
  stores();
  std::mt19937 balloon_rng(1190);
  for (int tc = 0; tc < 500; ++tc) {
    std::vector<BalloonAnchor> a(1 + balloon_rng() % 7);
    for (auto &v : a) {
      v = {int(balloon_rng() % 15) - 7, int(balloon_rng() % 15) - 7, int(balloon_rng() % 11) + 1};
    }
    auto eval = [&](long double x, long double y) {
      long double z = 1e9L;
      for (auto c : a) {
        z = std::min(z, c.length * c.length - (x - c.x) * (x - c.x) - (y - c.y) * (y - c.y));
      }
      return z;
    };
    auto maximize = [](auto fun) {
      long double lo = -9, hi = 9;
      for (int i = 0; i < 95; ++i) {
        auto x = (2 * lo + hi) / 3, y = (lo + 2 * hi) / 3;
        if (fun(x) < fun(y)) {
          lo = x;
        } else {
          hi = y;
        }
      }
      return fun((lo + hi) / 2);
    };
    auto val = maximize([&](auto x) { return maximize([&](auto y) { return eval(x, y); }); });
    auto z = tethered_balloon_ceiling(a);
    ck((z && val >= -1e-8L && std::abs(z->height * z->height - val) < 1e-8L &&
        std::abs(eval(z->x, z->y) - val) < 1e-8L) ||
       (!z && val < 0));
  }

  std::cout << checks << " independent checks\n";
}
