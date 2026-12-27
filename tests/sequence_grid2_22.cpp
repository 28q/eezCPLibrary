#include "../daily/algorithm/SquaredNeighborLabelFill.hpp"
#include "../daily/algorithm/ExactRightEdgeMaze.hpp"
#include "../daily/algorithm/TargetSumRectangleCount.hpp"
#include "../daily/algorithm/MonochromaticAxisSubsets.hpp"
#include "../daily/algorithm/SaddleFreeGridPermutations.hpp"
#include "../daily/algorithm/PrescribedLineMinorities.hpp"
#include "../daily/algorithm/EqualLineDominoTouches.hpp"
#include "../daily/algorithm/DownwardCascadeSelection.hpp"
#include "../daily/algorithm/PlusSilhouetteCover.hpp"
#include "../daily/algorithm/DihedralStarClusters.hpp"
#include <iostream>
#include <random>
#include <numeric>
#include <set>
using namespace eez::daily::board;
namespace {
int checks = 0;
void ck(bool b) {
  ++checks;
  if (!b) {
    throw std::logic_error("case " + std::to_string(checks));
  }
}
std::mt19937 gen(17722);
int rnd(int n) { return gen() % n; }
int energy(const Matrix &a) {
  int z = 0;
  for (int i = 0; i < int(a.size()); ++i) {
    for (int j = 0; j < int(a[0].size()); ++j) {
      if (i) {
        z += (a[i][j] - a[i - 1][j]) * (a[i][j] - a[i - 1][j]);
      }
      if (j) {
        z += (a[i][j] - a[i][j - 1]) * (a[i][j] - a[i][j - 1]);
      }
    }
  }
  return z;
}
bool path(const std::vector<Cell> &a, int h, int w, int k) {
  if (int(a.size()) != k || a.front() != Cell{0, w - 1} || a.back() != Cell{h - 1, w - 1}) {
    return false;
  }
  std::set<std::pair<int, int>> visited;
  for (int j = 0; j < k; ++j) {
    auto [r, c] = a[j];
    if (r < 0 || r >= h || c < 0 || c >= w || !visited.emplace(r, c).second) {
      return false;
    }
    if (j && std::abs(r - a[j - 1].r) + std::abs(c - a[j - 1].c) != 1) {
      return false;
    }
  }
  return true;
}
int cascade(const Bits &b) {
  int h = b.size(), w = b[0].size(), n = h * w, all = 0;
  for (int i = 0; i < n; ++i) {
    if (b[i / w][i % w] != '#') {
      all |= 1 << i;
    }
  }
  std::set<int> seen{all};
  std::vector<int> q{all};
  int best = 0;
  for (std::size_t z = 0; z < q.size(); ++z) {
    int mask = q[z], score = 0;
    for (int i = 0; i < n; ++i) {
      if (mask >> i & 1) {
        score += b[i / w][i % w] == '+' ? 1 : -1;
      }
    }
    best = std::max(best, score);
    for (int i = 0; i < n; ++i) {
      if (mask >> i & 1) {
        int kill = 1 << i;
        for (int t = 0; t < n; ++t) {
          int old = kill;
          for (int v = 0; v < n; ++v) {
            if (old >> v & 1) {
              for (int j = 0; j < n; ++j) {
                if ((mask >> j & 1) && j / w >= v / w &&
                    std::abs(v / w - j / w) + std::abs(v % w - j % w) == 1) {
                  kill |= 1 << j;
                }
              }
            }
          }
          if (old == kill) {
            break;
          }
        }
        int next = mask & ~kill;
        if (seen.insert(next).second) {
          q.push_back(next);
        }
      }
    }
  }
  return best;
}
using Points = std::set<std::pair<int, int>>;
bool same(const Points &a, const Points &b) {
  if (a.size() != b.size()) {
    return false;
  }
  for (int sy : {-1, 1}) {
    for (int sx : {-1, 1}) {
      for (bool transpose : {false, true}) {
        auto loc = *a.begin();
        int firstR = (transpose ? loc.second : loc.first) * sy,
            firstC = (transpose ? loc.first : loc.second) * sx;
        for (auto [r, c] : b) {
          bool match = true;
          for (auto [x, y] : a) {
            int p = (transpose ? y : x) * sy + r - firstR,
                q = (transpose ? x : y) * sx + c - firstC;
            if (!b.contains({p, q})) {
              match = false;
              break;
            }
          }
          if (match) {
            return true;
          }
        }
      }
    }
  }
  return false;
}
} // namespace
int main() {
  for (int it = 0; it < 460; ++it) {
    int h = 1 + rnd(3), w = 1 + rnd(3), k = 1 + rnd(4);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &x : row) {
        x = rnd(5) < 2 ? 0 : 1 + rnd(k);
      }
    }
    auto b = a;
    auto f = [&](auto &&self, int i) -> int {
      if (i == h * w) {
        return energy(b);
      }
      if (a[i / w][i % w]) {
        return self(self, i + 1);
      }
      int best = 99999;
      for (int x = 1; x <= k; ++x) {
        b[i / w][i % w] = x;
        best = std::min(best, self(self, i + 1));
      }
      return best;
    };
    auto [v, z] = squared_neighbor_label_fill(a, k);
    ck(v == f(f, 0) && v == energy(z));
    for (int i = 0; i < h * w; ++i) {
      ck(z[i / w][i % w] >= 1 && z[i / w][i % w] <= k &&
         (!a[i / w][i % w] || z[i / w][i % w] == a[i / w][i % w]));
    }
  }
  for (int h = 1; h <= 4; ++h) {
    for (int w = 1; w <= 4; ++w) {
      int n = h * w;
      std::set<int> possible;
      auto f = [&](auto &&self, int v, int used) -> void {
        if (v == n - 1) {
          possible.insert(std::popcount(unsigned(used)));
          return;
        }
        for (int j = 0; j < n; ++j) {
          if (!(used >> j & 1) && std::abs(v / w - j / w) + std::abs(v % w - j % w) == 1) {
            self(self, j, used | (1 << j));
          }
        }
      };
      f(f, w - 1, 1 << (w - 1));
      for (int k = 0; k <= n + 1; ++k) {
        auto p = exact_right_edge_maze(h, w, k);
        ck(bool(p) == possible.contains(k) && (!p || path(*p, h, w, k)));
      }
    }
  }
  for (int h = 5; h <= 12; ++h) {
    for (int w = 1; w <= 13; ++w) {
      for (int k = h; k <= h * w; k += 2) {
        auto p = exact_right_edge_maze(h, w, k);
        ck(p && path(*p, h, w, k));
      }
    }
  }
  for (int it = 0; it < 850; ++it) {
    int h = 1 + rnd(5), w = 1 + rnd(5), k = rnd(20) - 6;
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &x : row) {
        x = it % 2 ? rnd(5) : rnd(7) - 3;
      }
    }
    int count = 0;
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        for (int i = r; i < h; ++i) {
          for (int j = c; j < w; ++j) {
            int sum = 0;
            for (int y = r; y <= i; ++y) {
              for (int x = c; x <= j; ++x) {
                sum += a[y][x];
              }
            }
            count += sum == k;
          }
        }
      }
    }
    ck(target_sum_rectangle_count(a, k) == unsigned(count));
  }
  ck(target_sum_rectangle_count({{-1}}, std::numeric_limits<std::int64_t>::min()) == 0);
  for (int it = 0; it < 460; ++it) {
    int h = 1 + rnd(5), w = 1 + rnd(5);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &x : row) {
        x = rnd(5) - 2;
      }
    }
    int best = 0;
    for (int r = 1; r < 1 << h; ++r) {
      for (int c = 1; c < 1 << w; ++c) {
        std::set<int> vals;
        for (int i = 0; i < h; ++i) {
          for (int j = 0; j < w; ++j) {
            if ((r >> i & 1) && (c >> j & 1)) {
              vals.insert(a[i][j]);
            }
          }
        }
        if (vals.size() == 1) {
          best = std::max(best, std::popcount(unsigned(r)) * std::popcount(unsigned(c)));
        }
      }
    }
    auto p = monochromatic_axis_subsets(a);
    ck(p && p->area == best && int(p->rows.size() * p->columns.size()) == best);
    for (int i : p->rows) {
      for (int j : p->columns) {
        ck(a[i][j] == p->value);
      }
    }
  }
  for (int h = 1; h <= 3; ++h) {
    for (int w = 1; w <= 4; ++w) {
      if (h * w <= 8) {
        int n = h * w;
        std::vector<int> a(n);
        std::iota(a.begin(), a.end(), 1);
        int good = 0;
        do {
          bool ok = true;
          for (int i = 0; i < n; ++i) {
            bool pass = false;
            for (int j = 0; j < n; ++j) {
              if ((j % w == i % w && a[j] > a[i]) || (j / w == i / w && a[j] < a[i])) {
                pass = true;
              }
            }
            if (!pass) {
              ok = false;
            }
          }
          good += ok;
        } while (std::next_permutation(a.begin(), a.end()));
        ck(saddle_free_grid_permutations(h, w) == good);
      }
    }
  }
  for (int h = 1; h <= 9; ++h) {
    for (int w = 1; w <= 10; ++w) {
      for (int a = 0; a <= w / 2 + 1; ++a) {
        for (int b = 0; b <= h / 2 + 1; ++b) {
          auto p = prescribed_line_minorities(h, w, a, b);
          bool yes = 2 * a <= w && 2 * b <= h;
          ck(bool(p) == yes);
          if (!p) {
            continue;
          }
          for (auto &row : *p) {
            int ones = std::count(row.begin(), row.end(), '1');
            ck(std::min(ones, w - ones) == a);
          }
          for (int c = 0; c < w; ++c) {
            int v = 0;
            for (auto &row : *p) {
              v += row[c] == '1';
            }
            ck(std::min(v, h - v) == b);
          }
        }
      }
    }
  }
  for (int n = 1; n <= 100; ++n) {
    auto p = equal_line_domino_touches(n);
    ck(bool(p) == (n >= 3));
    if (!p) {
      continue;
    }
    std::vector<std::set<int>> row(n), col(n);
    std::set<std::pair<int, int>> used;
    for (int i = 0; i < int(p->size()); ++i) {
      auto [v, u] = (*p)[i];
      ck(std::abs(v.r - u.r) + std::abs(v.c - u.c) == 1);
      for (Cell z : {v, u}) {
        ck(z.r >= 0 && z.r < n && z.c >= 0 && z.c < n && used.emplace(z.r, z.c).second);
        row[z.r].insert(i);
        col[z.c].insert(i);
      }
    }
    for (int j = 0; j < n; ++j) {
      ck(row[j].size() == row[0].size() && col[j].size() == row[0].size() && !row[j].empty());
    }
  }
  for (int it = 0; it < 370; ++it) {
    int h = 1 + rnd(3), w = 1 + rnd(4);
    Bits a(h, std::string(w, '+'));
    for (auto &row : a) {
      for (auto &x : row) {
        x = "+-#"[rnd(3)];
      }
    }
    auto [v, b] = downward_cascade_selection(a);
    int score = 0;
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        if (b[i][j] == '1') {
          ck(a[i][j] != '#');
          score += a[i][j] == '+' ? 1 : -1;
          for (auto [r, c] : {std::pair{i - 1, j}, std::pair{i, j - 1}, std::pair{i, j + 1}}) {
            if (r >= 0 && c >= 0 && c < w && a[r][c] != '#') {
              ck(b[r][c] == '1');
            }
          }
        }
      }
    }
    ck(v == score && v == cascade(a));
  }
  for (int h = 1; h <= 4; ++h) {
    for (int w = 1; w <= 4; ++w) {
      int n = h * w;
      std::set<int> unions{0};
      for (int r = 1; r < h - 1; ++r) {
        for (int c = 1; c < w - 1; ++c) {
          int m = (1 << (r * w + c)) | (1 << ((r - 1) * w + c)) | (1 << ((r + 1) * w + c)) |
                  (1 << (r * w + c - 1)) | (1 << (r * w + c + 1));
          auto old = unions;
          for (int v : old) {
            unions.insert(v | m);
          }
        }
      }
      for (int t = 0; t < 80; ++t) {
        int m = gen() & ((1 << n) - 1);
        if (t % 2 == 0) {
          m = *std::next(unions.begin(), rnd(unions.size()));
        }
        Bits b(h, std::string(w, '0'));
        for (int i = 0; i < n; ++i) {
          b[i / w][i % w] += m >> i & 1;
        }
        auto p = plus_silhouette_cover(b);
        ck(bool(p) == unions.contains(m));
        if (p) {
          int cover = 0;
          for (auto [v, d] : *p) {
            for (int k = -d; k <= d; ++k) {
              cover |= 1 << (v.r * w + v.c + k);
              cover |= 1 << ((v.r + k) * w + v.c);
            }
          }
          ck(cover == m);
        }
      }
    }
  }
  for (int it = 0; it < 380; ++it) {
    int h = 1 + rnd(7), w = 1 + rnd(7);
    Bits b(h, std::string(w, '0'));
    Points left;
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        if (rnd(4) == 0) {
          b[i][j] = '1';
          left.emplace(i, j);
        }
      }
    }
    auto a = dihedral_star_clusters(b);
    std::vector<Points> groups;
    while (!left.empty()) {
      Points c{*left.begin()};
      left.erase(left.begin());
      for (;;) {
        auto old = c;
        for (auto [r, x] : old) {
          for (int y = r - 1; y <= r + 1; ++y) {
            for (int j = x - 1; j <= x + 1; ++j) {
              if (left.erase({y, j})) {
                c.emplace(y, j);
              }
            }
          }
        }
        if (c == old) {
          break;
        }
      }
      int id = 1;
      for (; id <= int(groups.size()); ++id) {
        if (same(groups[id - 1], c)) {
          break;
        }
      }
      if (id > int(groups.size())) {
        groups.push_back(c);
      }
      for (auto [r, x] : c) {
        ck(a[r][x] == id);
      }
    }
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        ck((a[i][j] == 0) == (b[i][j] == '0'));
      }
    }
  }
  std::cout << checks << " independent checks\n";
}
