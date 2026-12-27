#include "../daily/algorithm/PointQuotaBoundingRectangle.hpp"
#include "../daily/algorithm/NonemptyLineProjection.hpp"
#include "../daily/algorithm/ScaledDiskLatticeCount.hpp"
#include "../daily/algorithm/LineFlipUniformRectangle.hpp"
#include "../daily/algorithm/QuadrantHalfTurnStream.hpp"
#include "../daily/algorithm/RookPawnSeparationCapacity.hpp"
#include "../daily/algorithm/WildcardMonotoneTrailUnion.hpp"
#include "../daily/algorithm/EqualScorePathCompletion.hpp"
#include "../daily/algorithm/DistinctBlackRectangleOutcomes.hpp"
#include "../daily/algorithm/ForwardKnightArrangements.hpp"
#include <cassert>
#include <cmath>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::board;
int check;
void test(bool b) {
  assert(b);
  ++check;
}
int main() {
  std::mt19937 g(380873);
  for (int q = 0; q < 400; ++q) {
    int n = 1 + g() % 9, k = 1 + g() % (n + 1);
    std::vector<Cell> p(n);
    for (auto &v : p) {
      v = {int(g() % 7) - 3, int(g() % 7) - 3};
    }
    auto z = point_quota_bounding_rectangle(p, k);
    if (k > n) {
      test(!z);
      continue;
    }
    int best = 100;
    for (int r = -3; r <= 3; ++r) {
      for (int b = r; b <= 3; ++b) {
        for (int c = -3; c <= 3; ++c) {
          for (int R = c; R <= 3; ++R) {
            int cnt = 0;
            for (auto v : p) {
              cnt += v.r >= r && v.r <= b && v.c >= c && v.c <= R;
            }
            if (cnt >= k) {
              best = std::min(best, (R - c) * (b - r));
            }
          }
        }
      }
    }
    int cnt = 0;
    for (auto v : p) {
      cnt += z->lo.r <= v.r && v.r <= z->hi.r && z->lo.c <= v.c && v.c <= z->hi.c;
    }
    test(z->area == unsigned(best) && cnt >= k);
  }
  test(point_quota_bounding_rectangle({{INT32_MIN, INT32_MIN}, {INT32_MAX, INT32_MAX}}, 2)->area ==
       18446744065119617025ULL);
  for (int scale = 1; scale <= 6; ++scale) {
    for (int x = -6; x <= 6; ++x) {
      for (int y = -6; y <= 6; ++y) {
        for (int R = 0; R <= 9; ++R) {
          int cnt = 0;
          for (int i = -16; i <= 16; ++i) {
            for (int j = -16; j <= 16; ++j) {
              int a = x - i * scale, b = y - j * scale;
              cnt += (a * a + b * b <= R * R);
            }
          }
          test(scaled_disk_lattice_count(x, y, R, scale) == unsigned(cnt));
        }
      }
    }
  }
  for (int h = 1; h <= 3; ++h) {
    for (int w = 1; w <= 3; ++w) {
      for (int mask = 0; mask < 1 << (h * w); ++mask) {
        Bits a(h, std::string(w, '0'));
        for (int i = 0; i < h * w; ++i) {
          if (mask >> i & 1) {
            a[i / w][i % w] = '1';
          }
        }
        auto z = nonempty_line_projection(a, '0');
        std::vector<int> rows, cols;
        for (int r = 0; r < h; ++r) {
          if (a[r].find('1') != std::string::npos) {
            rows.push_back(r);
          }
        }
        for (int c = 0; c < w; ++c) {
          bool black = false;
          for (int r = 0; r < h; ++r) {
            black |= a[r][c] == '1';
          }
          if (black) {
            cols.push_back(c);
          }
        }
        Bits projected;
        for (int r : rows) {
          std::string s;
          for (int c : cols) {
            s += a[r][c];
          }
          projected.push_back(s);
        }
        test(z.rows == rows && z.cols == cols && z.board == projected);
        auto rect = line_flip_uniform_rectangle(a);
        int best = 0;
        std::set<int> outcomes{mask};
        for (int r = 0; r < h; ++r) {
          for (int b = r; b < h; ++b) {
            for (int c = 0; c < w; ++c) {
              for (int e = c; e < w; ++e) {
                int selected = 0;
                for (int i = r; i <= b; ++i) {
                  for (int j = c; j <= e; ++j) {
                    selected |= 1 << (i * w + j);
                  }
                }
                outcomes.insert(mask | selected);
                for (int flips = 0; flips < 1 << (h + w); ++flips) {
                  bool ok = true;
                  for (int i = r; i <= b; ++i) {
                    for (int j = c; j <= e; ++j) {
                      if (((mask >> (i * w + j)) ^ (flips >> i) ^ (flips >> (h + j))) & 1) {
                        ok = false;
                      }
                    }
                  }
                  if (ok) {
                    best = std::max(best, (b - r + 1) * (e - c + 1));
                    break;
                  }
                }
              }
            }
          }
        }
        test(distinct_black_rectangle_outcomes(a) == outcomes.size());
        test(rect.height * rect.width == best);
        for (int r = 0; r < rect.height; ++r) {
          for (int c = 0; c < rect.width; ++c) {
            test((a[rect.corner.r + r][rect.corner.c + c] - '0') ==
                 ((rect.row_flip[r] - '0') ^ (rect.col_flip[c] - '0')));
          }
        }
      }
    }
  }
  for (int q = 0; q < 500; ++q) {
    int h = 1 + g() % 6, w = 1 + g() % 6;
    std::vector<std::string> a(h, std::string(w, 'A'));
    for (auto &r : a) {
      for (auto &v : r) {
        v = char('A' + g() % 26);
      }
    }
    auto naive = a;
    std::vector<Cell> cut;
    for (int m = g() % 12; m--;) {
      int u = g() % (h + 1), v = g() % (w + 1);
      cut.push_back({u, v});
      auto b = naive;
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
          int y = r < u ? u - 1 - r : u + h - 1 - r, x = c < v ? v - 1 - c : v + w - 1 - c;
          b[y][x] = naive[r][c];
        }
      }
      naive.swap(b);
    }
    test(quadrant_half_turn_stream(a, cut) == naive);
  }
  for (int n = 0; n <= 3; ++n) {
    std::vector<int> max(n + 1, -1);
    int all = 1;
    for (int i = 0; i < n * n; ++i) {
      all *= 3;
    }
    for (int m = 0; m < all; ++m) {
      std::vector<int> a(n * n);
      int z = m, R = 0, B = 0;
      for (auto &x : a) {
        x = z % 3;
        z /= 3;
        R += (x == 1);
        B += (x == 2);
      }
      if (R > n) {
        continue;
      }
      bool ok = true;
      for (int i = 0; i < n * n; ++i) {
        if (a[i] == 1) {
          for (int j = 0; j < n * n; ++j) {
            if (i != j && a[j] && (i / n == j / n || i % n == j % n)) {
              ok = false;
            }
          }
        } else if (a[i] == 2 && i >= n && a[i - n]) {
          ok = false;
        }
      }
      if (ok) {
        max[R] = std::max(max[R], B);
      }
    }
    for (int R = 0; R <= n; ++R) {
      test(rook_pawn_capacity(n, R) == max[R]);
      for (int B = 0; B <= max[R] + 1; ++B) {
        auto v = rook_pawn_layout(n, R, B);
        test(bool(v) == (B <= max[R]));
        if (v) {
          std::set<std::pair<int, int>> occupied;
          for (auto p : v->rooks) {
            occupied.emplace(p.r, p.c);
          }
          for (auto p : v->pawns) {
            occupied.emplace(p.r, p.c);
          }
          test(int(occupied.size()) == R + B);
          for (auto p : v->rooks) {
            for (auto [y, x] : occupied) {
              if (p != Cell{y, x}) {
                test(y != p.r && x != p.c);
              }
            }
          }
          for (auto p : v->pawns) {
            test(!occupied.count({p.r - 1, p.c}));
          }
        }
      }
    }
  }
  for (int h = 1; h <= 4; ++h) {
    for (int w = 1; w <= 4; ++w) {
      int l = h + w - 2, variation = 1;
      for (int i = 0; i < l; ++i) {
        variation *= 3;
      }
      for (int q = 0; q < variation; ++q) {
        std::string s(l, '?');
        int m = q;
        for (auto &ch : s) {
          ch = "DR?"[m % 3];
          m /= 3;
        }
        std::vector<std::set<int>> reach(l + 1);
        for (int b = 0; b < (1 << l); ++b) {
          int r = 0, c = 0;
          std::vector<int> route{0};
          bool good = true;
          for (int j = 0; j < l; ++j) {
            char d = (b >> j & 1) ? 'D' : 'R';
            if (s[j] != '?' && d != s[j]) {
              good = false;
            }
            r += d == 'D';
            c += d == 'R';
            route.push_back(r);
          }
          if (good && r + 1 == h && c + 1 == w) {
            for (int j = 0; j <= l; ++j) {
              reach[j].insert(route[j]);
            }
          }
        }
        auto z = wildcard_monotone_trail_union(h, w, s);
        test(bool(z) == !reach[0].empty());
        if (z) {
          int sum = 0;
          for (int j = 0; j <= l; ++j) {
            test(z->rows[j] == std::pair{*reach[j].begin(), *reach[j].rbegin()});
            sum += reach[j].size();
          }
          test(z->count == unsigned(sum));
        }
      }
    }
  }
  for (int q = 0; q < 500; ++q) {
    int h = 1 + g() % 3, w = 1 + g() % 4;
    std::vector<std::string> a(h, std::string(w, '?'));
    int unknown = 0;
    for (auto &r : a) {
      for (auto &v : r) {
        v = "01122?"[g() % 6];
        unknown += v == '?';
      }
    }
    int variants = 1;
    for (int i = 0; i < unknown; ++i) {
      variants *= 3;
    }
    auto equal = [](const auto &a) {
      auto [h, w] = detail::shape(a);
      std::set<int> scores;
      auto paths = [&](auto &&self, int r, int c, int sum) -> void {
        sum += a[r][c] - '0';
        if (r + 1 == h && c + 1 == w) {
          scores.insert(sum);
        }
        if (r + 1 < h) {
          self(self, r + 1, c, sum);
        }
        if (c + 1 < w) {
          self(self, r, c + 1, sum);
        }
      };
      paths(paths, 0, 0, 0);
      return scores;
    };
    bool possible = false;
    for (int m = 0; m < variants && !possible; ++m) {
      auto b = a;
      int k = m;
      for (auto &r : b) {
        for (auto &v : r) {
          if (v == '?') {
            v = char('0' + k % 3);
            k /= 3;
          }
        }
      }
      possible = equal(b).size() == 1;
    }
    auto z = equal_score_path_completion(a);
    test(bool(z) == possible);
    if (z) {
      auto sums = equal(z->board);
      test(sums.size() == 1 && *sums.begin() == z->score);
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
          test(a[r][c] == '?' || a[r][c] == z->board[r][c]);
        }
      }
    }
  }
  int d[45][45]{};
  d[0][0] = 1;
  for (int r = 0; r < 45; ++r) {
    for (int c = 0; c < 45; ++c) {
      if (r >= 2 && c) {
        d[r][c] = (d[r][c] + d[r - 2][c - 1]) % 1000000007;
      }
      if (c >= 2 && r) {
        d[r][c] = (d[r][c] + d[r - 1][c - 2]) % 1000000007;
      }
      auto z = forward_knight_arrangements(r, c);
      test(z ? z->count == d[r][c] && z->one_two + 2 * z->two_one == r &&
                   2 * z->one_two + z->two_one == c
             : d[r][c] == 0);
    }
  }
  std::cout << check << " independent grid comparisons\n";
}
