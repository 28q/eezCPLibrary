#include "../daily/algorithm/TwoRegionPaletteRepaint.hpp"
#include "../daily/algorithm/RemovableDividerSquareHole.hpp"
#include "../daily/algorithm/SlidingDistinctValueGap.hpp"
#include "../daily/algorithm/ParallelRectangleSectionCuts.hpp"
#include "../daily/algorithm/DualScanPatternCoverage.hpp"
#include "../daily/algorithm/BoundedColumnVariationChain.hpp"
#include "../daily/algorithm/PerimeterCommandRobot.hpp"
#include "../daily/algorithm/SquareAreaBisector.hpp"
#include "../daily/algorithm/FewMonotonePathCanvas.hpp"
#include "../daily/algorithm/MonotoneDigitPathInterval.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace eez::daily::board;
static int ck;
void test(bool x) {
  assert(x);
  ++ck;
}
int main() {
  std::mt19937 rng(340808);
  for (int q = 0; q < 800; ++q) {
    int h = 1 + rng() % 5, w = 1 + rng() % 5;
    Matrix a(h, std::vector<int>(w));
    Bits mask(h, std::string(w, '0'));
    for (int i = 0; i < h * w; ++i) {
      a[i / w][i % w] = rng() % 3;
      mask[i / w][i % w] = char('0' + rng() % 2);
    }
    auto p = two_region_palette_repaint(a, mask);
    int best = h * w + 1, observed = -1;
    for (int x = 0; x < 3; ++x) {
      for (int y = 0; y < 3; ++y) {
        if (x != y) {
          int s = 0;
          for (int i = 0; i < h * w; ++i) {
            s += a[i / w][i % w] != (mask[i / w][i % w] == '1' ? x : y);
          }
          best = std::min(best, s);
          if (x == p.inside && y == p.outside) {
            observed = s;
          }
        }
      }
    }
    test(p.edits == best && p.edits == observed);
  }
  for (int h = 1; h <= 6; ++h) {
    for (int w = 1; w <= 6; ++w) {
      for (int bits = 0; bits < 1 << (h + w - 2); ++bits) {
        std::vector<int> a, b;
        for (int i = 1; i < h; ++i) {
          if (bits >> (i - 1) & 1) {
            a.push_back(i);
          }
        }
        for (int j = 1; j < w; ++j) {
          if (bits >> (h - 2 + j) & 1) {
            b.push_back(j);
          }
        }
        int expected = 0;
        bool witness = false;
        auto z = removable_divider_square_hole(h, w, a, b);
        for (int r = 0; r < h; ++r) {
          for (int c = 0; c < w; ++c) {
            for (int k = 1; r + k <= h && c + k <= w; ++k) {
              bool ok = true;
              for (int d = 1; d < k; ++d) {
                if (std::find(a.begin(), a.end(), r + d) == a.end() ||
                    std::find(b.begin(), b.end(), c + d) == b.end()) {
                  ok = false;
                }
              }
              if (ok) {
                expected = std::max(expected, k);
                witness |= z.corner == Cell{r, c} && z.side == k;
              }
            }
          }
        }
        test(z.side == expected && witness);
      }
    }
  }
  for (int q = 0; q < 720; ++q) {
    int h = 1 + rng() % 5, w = 1 + rng() % 6;
    Matrix a(h, std::vector<int>(w));
    for (auto &r : a) {
      for (auto &v : r) {
        v = int(rng() % 17) - 8;
      }
    }
    if (q % 40 == 0) {
      a[0][0] = INT32_MAX;
      a.back().back() = INT32_MIN;
    }
    for (int k = 1; k <= std::min(h, w); ++k) {
      auto z = sliding_distinct_value_gap(a, k);
      for (int r = 0; r + k <= h; ++r) {
        for (int c = 0; c + k <= w; ++c) {
          std::int64_t gap = INT64_MAX;
          for (int i = 0; i < k * k; ++i) {
            for (int j = 0; j < i; ++j) {
              auto u = a[r + i / k][c + i % k], v = a[r + j / k][c + j % k];
              if (u != v) {
                gap = std::min(gap, std::abs(std::int64_t(u) - v));
              }
            }
          }
          test(z[r][c] == (gap == INT64_MAX ? 0 : gap));
        }
      }
    }
    int limit = rng() % 10;
    auto z = bounded_column_variation_chain(a, limit);
    auto valid = [&](const std::vector<int> &v) {
      for (std::size_t i = 1; i < v.size(); ++i) {
        if (v[i - 1] >= v[i]) {
          return false;
        }
        for (auto &r : a) {
          if (std::abs(std::int64_t(r[v[i - 1]]) - r[v[i]]) > limit) {
            return false;
          }
        }
      }
      return true;
    };
    std::size_t len = 0;
    for (int mask = 1; mask < (1 << w); ++mask) {
      std::vector<int> v;
      for (int j = 0; j < w; ++j) {
        if (mask >> j & 1) {
          v.push_back(j);
        }
      }
      if (valid(v)) {
        len = std::max(len, v.size());
      }
    }
    test(z.size() == len && valid(z));
  }
  for (int q = 0; q < 600; ++q) {
    std::vector<std::array<int, 4>> v;
    for (int j = rng() % 7; j--;) {
      int x = rng() % 5, y = rng() % 5;
      v.push_back({x, y, x + 1 + int(rng() % (5 - x)), y + 1 + int(rng() % (5 - y))});
    }
    for (int k = 1; k <= 4; ++k) {
      auto ok = [&](int axis, const std::vector<int> &line) {
        std::vector<int> occup(line.size() + 1);
        for (auto a : v) {
          int band = 0;
          for (int x : line) {
            if (a[axis] < x && x < a[axis + 2]) {
              return false;
            }
            if (a[axis] >= x) {
              ++band;
            }
          }
          ++occup[band];
        }
        return std::find(occup.begin(), occup.end(), 0) == occup.end();
      };
      bool possible = false;
      for (int mask = 0; mask < 16; ++mask) {
        if (std::popcount(unsigned(mask)) == k - 1) {
          std::vector<int> s;
          for (int j = 0; j < 4; ++j) {
            if (mask >> j & 1) {
              s.push_back(j + 1);
            }
          }
          possible |= ok(0, s) || ok(1, s);
        }
      }
      auto cuts = parallel_rectangle_section_cuts(v, k);
      test(bool(cuts) == possible);
      if (cuts) {
        test(ok(cuts->axis, cuts->lines) && int(cuts->lines.size()) == k - 1);
      }
    }
  }
  for (int h = 1; h <= 3; ++h) {
    for (int w = 1; w <= 3; ++w) {
      for (int bits = 0; bits < (1 << h * w); ++bits) {
        std::vector<std::string> a(h, std::string(w, 'a'));
        for (int i = 0; i < h * w; ++i) {
          if (bits >> i & 1) {
            a[i / w][i % w] = 'b';
          }
        }
        for (const std::string s : {"a", "b", "aa", "ab", "aaa", "bab", "aba"}) {
          Bits u(h, std::string(w, '0')), v = u;
          for (int start = 0; start + int(s.size()) <= h * w; ++start) {
            for (int dir = 0; dir < 2; ++dir) {
              std::vector<Cell> cells;
              std::string seq;
              for (int t = start; t < start + int(s.size()); ++t) {
                Cell p = dir ? Cell{t % h, t / h} : Cell{t / w, t % w};
                cells.push_back(p);
                seq += a[p.r][p.c];
              }
              if (seq == s) {
                for (auto p : cells) {
                  (dir ? v : u)[p.r][p.c] = '1';
                }
              }
            }
          }
          int count = 0;
          for (int i = 0; i < h * w; ++i) {
            if (v[i / w][i % w] == '0') {
              u[i / w][i % w] = '0';
            }
            count += u[i / w][i % w] == '1';
          }
          auto found = dual_scan_pattern_coverage(a, s);
          test(found.cells == u && found.count == count);
        }
      }
    }
  }
  for (int w = 2; w <= 7; ++w) {
    for (int h = 2; h <= 7; ++h) {
      int x = 0, y = 0, dir = 0;
      std::array<int, 4> dx{1, 0, -1, 0}, dy{0, 1, 0, -1};
      std::array<std::string, 4> name{"East", "North", "West", "South"};
      PerimeterCommandRobot robot(w, h);
      for (int q = 0; q < 70; ++q) {
        int k = rng() % 38;
        robot.step(k);
        while (k--) {
          int nx = x + dx[dir], ny = y + dy[dir];
          if (nx < 0 || ny < 0 || nx >= w || ny >= h) {
            dir = (dir + 1) % 4;
          }
          x += dx[dir];
          y += dy[dir];
        }
        auto z = robot.pose();
        test(z.x == x && z.y == y && z.direction == name[dir]);
      }
    }
  }
  for (int q = 0; q < 900; ++q) {
    std::vector<std::array<int, 3>> v;
    int cells[9][9]{};
    for (int i = 1 + rng() % 5; i--;) {
      int x = rng() % 5, y = rng() % 5, l = 1 + rng() % 4;
      v.push_back({x, y, l});
      for (int r = y; r < y + l; ++r) {
        for (int c = x; c < x + l; ++c) {
          ++cells[r][c];
        }
      }
    }
    for (int mode = 0; mode <= 1; ++mode) {
      int total = 0, rows[9]{};
      for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
          rows[r] += mode ? (cells[r][c] > 0) : cells[r][c];
          total += mode ? (cells[r][c] > 0) : cells[r][c];
        }
      }
      int prev = 0;
      auto level = *square_area_bisector(v, mode);
      for (int r = 0; r < 9; ++r) {
        if (2 * (prev + rows[r]) >= total) {
          auto lhs =
              (level.base_y - r) * 2 * rows[r] * level.denominator + 2 * rows[r] * level.numerator;
          test(lhs == (total - 2 * prev) * level.denominator);
          break;
        }
        prev += rows[r];
      }
    }
  }
  for (int h = 1; h <= 4; ++h) {
    for (int w = 1; w <= 4; ++w) {
      std::array<bool, 5> possible{};
      auto dp = [&](auto free) {
        int d[4]{};
        d[0] = 1;
        for (int r = 0; r < h; ++r) {
          for (int c = 0; c < w; ++c) {
            if (!free(r, c)) {
              d[c] = 0;
            } else if (c) {
              d[c] += d[c - 1];
            }
          }
        }
        return d[w - 1];
      };
      for (int mask = 0; mask < 1 << (h * w); ++mask) {
        int n = dp([&](int r, int c) { return mask >> (r * w + c) & 1; });
        if (n <= 4) {
          possible[n] = true;
        }
      }
      for (int k = 0; k <= 4; ++k) {
        auto b = few_monotone_path_canvas(h, w, k);
        test(bool(b) == possible[k]);
        if (b) {
          test(dp([&](int r, int c) { return (*b)[r][c] == '.'; }) == k);
        }
      }
    }
  }
  std::string dir = "DDDRRR";
  do {
    for (int q = 0; q < 22; ++q) {
      std::uint64_t lo = std::uint64_t(rng()) * 100000 % 9999999999990000ULL,
                    hi = lo + rng() % 150 + 1;
      std::uint64_t count = 0;
      for (auto x = lo; x <= hi; ++x) {
        auto s = std::to_string(x);
        s = std::string(16 - s.size(), '0') + s;
        int j = 0;
        char last = s[0];
        bool ok = true;
        for (char c : dir) {
          j += c == 'D' ? 4 : 1;
          ok &= last <= s[j];
          last = s[j];
        }
        count += ok;
      }
      test(monotone_digit_path_interval(lo, hi, dir) == count);
    }
  } while (std::next_permutation(dir.begin(), dir.end()));
  test(!square_area_bisector({}));
  auto huge = square_area_bisector({{0, 0, 1000000000}, {0, 1000000000, 1000000000}}, true);
  test(huge && huge->base_y + huge->numerator / huge->denominator == 1000000000);
  std::cout << ck << " independent grid comparisons\n";
}
