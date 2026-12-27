#include "../daily/algorithm/ZeroLineSnapshot.hpp"
#include "../daily/algorithm/BinaryRowValueFlipPlan.hpp"
#include "../daily/algorithm/TwoPortStreetRoute.hpp"
#include "../daily/algorithm/DistinctColumnDescent.hpp"
#include "../daily/algorithm/AppleGardenBoundary.hpp"
#include "../daily/algorithm/KnightKeypadWordCounts.hpp"
#include "../daily/algorithm/ExactRectangleMosaic.hpp"
#include "../daily/algorithm/RaggedDiagonalVisit.hpp"
#include "../daily/algorithm/UniqueLabelSquareRadius.hpp"
#include "../daily/algorithm/PairIntersectionInscribedSquare.hpp"
#include <iostream>
#include <cassert>
#include <random>
#include <set>
#include <tuple>
using namespace eez::daily::board;
int c;
void test(bool ok) {
  assert(ok);
  ++c;
}
int main() {
  std::mt19937 g(411645);
  for (int t = 0; t < 550; ++t) {
    int h = 1 + g() % 5, w = 1 + g() % 5;
    Matrix a(h, std::vector<int>(w));
    Bits b(h, std::string(w, '0'));
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        a[i][j] = int(g() % 7) - 3;
        b[i][j] += g() % 2;
      }
    }
    auto s = a;
    zero_line_snapshot(s);
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        bool zero = false;
        for (int r = 0; r < h; ++r) {
          zero |= a[r][j] == 0;
        }
        for (int p = 0; p < w; ++p) {
          zero |= a[i][p] == 0;
        }
        test(s[i][j] == (zero ? 0 : a[i][j]));
      }
    }
    int best = 0;
    for (int mask = 0; mask < (1 << (h + w)); ++mask) {
      int val = 0;
      for (int r = 0; r < h; ++r) {
        int row = 0;
        for (int j = 0; j < w; ++j) {
          row = 2 * row + ((b[r][j] - '0') ^ ((mask >> r) & 1) ^ ((mask >> (h + j)) & 1));
        }
        val += row;
      }
      best = std::max(best, val);
    }
    auto z = binary_row_value_flip_plan(b);
    test(z.score64 == std::uint64_t(best));
    int witness = 0;
    for (int r = 0; r < h; ++r) {
      for (int j = 0; j < w; ++j) {
        witness += ((b[r][j] - '0') ^ int(z.rows[r]) ^ int(z.cols[j])) << (w - 1 - j);
      }
    }
    test(witness == best);
    int minimum = 999;
    auto visit = [&](auto &&self, int i, int last, int cost) -> void {
      if (i == h) {
        minimum = std::min(minimum, cost);
        return;
      }
      for (int j = 0; j < w; ++j) {
        if (j != last) {
          self(self, i + 1, j, cost + a[i][j]);
        }
      }
    };
    visit(visit, 0, -1, 0);
    auto d = distinct_column_descent(a);
    test(bool(d) == (minimum != 999));
    if (d) {
      int v = 0;
      for (int i = 0; i < h; ++i) {
        test(!i || d->columns[i - 1] != d->columns[i]);
        v += a[i][d->columns[i]];
      }
      test(v == d->value && v == minimum);
    }
    Matrix tiles(h, std::vector<int>(w));
    for (auto &r : tiles) {
      for (int &x : r) {
        x = 1 + g() % 6;
      }
    }
    std::vector<std::string> str{"", "EW", "NS", "WS", "ES", "WN", "EN"};
    auto linked = [&](Cell u, Cell v) {
      char dir = u.r < v.r ? 'S' : u.r > v.r ? 'N' : u.c < v.c ? 'E' : 'W';
      char opp = dir == 'S' ? 'N' : dir == 'N' ? 'S' : dir == 'E' ? 'W' : 'E';
      return std::abs(u.r - v.r) + std::abs(u.c - v.c) == 1 &&
             str[tiles[u.r][u.c]].find(dir) != std::string::npos &&
             str[tiles[v.r][v.c]].find(opp) != std::string::npos;
    };
    int n = h * w;
    Matrix dst(n, std::vector<int>(n, 999));
    for (int i = 0; i < n; ++i) {
      dst[i][i] = 0;
      for (int j = 0; j < n; ++j) {
        if (linked({i / w, i % w}, {j / w, j % w})) {
          dst[i][j] = 1;
        }
      }
    }
    for (int k = 0; k < n; ++k) {
      for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
          dst[i][j] = std::min(dst[i][j], dst[i][k] + dst[k][j]);
        }
      }
    }
    int p = g() % n, q = g() % n;
    auto path = two_port_street_route(tiles, {p / w, p % w}, {q / w, q % w});
    test(bool(path) == (dst[p][q] < 999));
    if (path) {
      test(path->front() == Cell{p / w, p % w} && path->back() == Cell{q / w, q % w} &&
           int(path->size()) == 1 + dst[p][q]);
      for (std::size_t j = 1; j < path->size(); ++j) {
        test(linked((*path)[j - 1], (*path)[j]));
      }
    }
  }
  Bits huge(2, std::string(66, '1'));
  test(!binary_row_value_flip_plan(huge).score64);
  for (int r = 1; r <= 26; ++r) {
    std::uint64_t total = 0, last = 0;
    for (int i = -r; i <= r; ++i) {
      for (int j = -r; j <= r; ++j) {
        total += std::abs(i) + std::abs(j);
        if (std::abs(i) < r && std::abs(j) < r) {
          last += std::abs(i) + std::abs(j);
        }
      }
    }
    for (auto n : {last + 1, total, (last + total) / 2 + 1}) {
      test(apple_garden_boundary(n).perimeter == 8u * r);
    }
  }
  test(apple_garden_boundary(0).perimeter == 0);
  test(apple_garden_boundary(UINT64_MAX).radius > 0);
  std::array<std::string, 10> moves{"46", "68", "79", "48", "039", "", "017", "26", "13", "24"};
  for (unsigned mod : {1u, 3u, 1000000007u, UINT32_MAX}) {
    KnightKeyCounts ref{};
    for (int i = 0; i < 10; ++i) {
      ref[i][i] = 1 % mod;
    }
    for (int n = 1; n <= 55; ++n) {
      auto z = knight_keypad_word_counts(n, mod);
      test(z == ref);
      KnightKeyCounts next{};
      for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
          for (char x : moves[j]) {
            next[i][x - '0'] = (std::uint64_t(next[i][x - '0']) + ref[i][j]) % mod;
          }
        }
      }
      ref = next;
    }
  }
  for (int t = 0; t < 1200; ++t) {
    int k = 1 + g() % 7;
    std::vector<MosaicRect> tiles;
    std::vector<SquareHost> hosts;
    int xlo = 9, ylo = 9, xhi = -1, yhi = -1;
    for (int i = 0; i < k; ++i) {
      int x = g() % 5, y = g() % 5, X = x + 1 + g() % (6 - x), Y = y + 1 + g() % (6 - y);
      tiles.push_back({x, y, X, Y});
      hosts.push_back({x, y, X, Y});
      xlo = std::min(xlo, x);
      ylo = std::min(ylo, y);
      xhi = std::max(xhi, X);
      yhi = std::max(yhi, Y);
    }
    auto count = [&](int x, int y) {
      int v = 0;
      for (auto a : tiles) {
        v += a.x0 <= x && x < a.x1 && a.y0 <= y && y < a.y1;
      }
      return v;
    };
    bool perfect = true;
    for (int x = xlo; x < xhi; ++x) {
      for (int y = ylo; y < yhi; ++y) {
        perfect &= count(x, y) == 1;
      }
    }
    auto a = exact_rectangle_mosaic(tiles);
    test(a.perfect == perfect);
    for (int x = a.region.x0; x < a.region.x1; ++x) {
      for (int y = a.region.y0; y < a.region.y1; ++y) {
        test(count(x, y) == a.multiplicity);
      }
    }
    test(a.perfect == (a.multiplicity == 1));
    int best = 0;
    for (int x = xlo; x < xhi; ++x) {
      for (int y = ylo; y < yhi; ++y) {
        for (int len = 1; x + len <= xhi && y + len <= yhi; ++len) {
          int cnt = 0;
          for (auto q : tiles) {
            cnt += q.x0 <= x && q.y0 <= y && q.x1 >= x + len && q.y1 >= y + len;
          }
          if (cnt >= 2) {
            best = std::max(best, len);
          }
        }
      }
    }
    auto z = pair_intersection_inscribed_square(hosts);
    test((z ? z->side : 0) == best);
    if (z) {
      for (auto i : {z->first, z->second}) {
        auto v = hosts[i];
        test(v.x0 <= z->x && v.y0 <= z->y && v.x1 >= z->x + z->side && v.y1 >= z->y + z->side);
      }
      test(z->first != z->second);
    }
    std::vector<Cell> p;
    std::vector<int> labels;
    for (int i = 0; i < k; ++i) {
      p.push_back({int(g() % 7) - 3, int(g() % 7) - 3});
      labels.push_back(g() % 4);
    }
    int bad = -1;
    std::vector<int> ids;
    for (int rad = 0; rad <= 4; ++rad) {
      std::set<int> seen;
      std::vector<int> cand;
      bool ok = true;
      for (int i = 0; i < k; ++i) {
        if (std::abs(p[i].r) <= rad && std::abs(p[i].c) <= rad) {
          ok &= seen.insert(labels[i]).second;
          cand.push_back(i);
        }
      }
      if (ok) {
        ids = cand;
      } else {
        bad = rad;
        break;
      }
    }
    auto v = unique_label_square_radius(p, labels);
    test(v.possible == (bad != 0) && v.ids == ids && v.first_bad.value_or(-1) == bad);
    std::vector<int> lens(k);
    for (int &d : lens) {
      d = g() % 9;
    }
    std::vector<Cell> x;
    for (int i = 0; i < k; ++i) {
      for (int j = 0; j < lens[i]; ++j) {
        x.push_back({i, j});
      }
    }
    std::sort(x.begin(), x.end(), [](Cell a, Cell b) {
      return std::pair{a.r + a.c, -a.r} < std::pair{b.r + b.c, -b.r};
    });
    test(x == ragged_diagonal_visit(lens));
  }
  std::cout << c << " independent grid comparisons\n";
}
