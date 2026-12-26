#include "../daily/algorithm/FallingBlockLayerTimes.hpp"
#include "../daily/algorithm/BrickFloorTileDistance.hpp"
#include "../daily/algorithm/MarkedLatticeSquares.hpp"
#include "../daily/algorithm/NoRepeatMonotonePaths.hpp"
#include "../daily/algorithm/EarliestBingoDraw.hpp"
#include "../daily/algorithm/ConnectedRedSelections.hpp"
#include "../daily/algorithm/ExpectedMarkedBounds.hpp"
#include "../daily/algorithm/HalfTurnRowColumnOrder.hpp"
#include "../daily/algorithm/TwoRookReachCount.hpp"
#include "../daily/algorithm/ThreeDisjointSquares.hpp"
#include <array>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int ct = 0;
void ck(bool ok) {
  ++ct;
  if (!ok) {
    throw std::runtime_error("check " + std::to_string(ct));
  }
}
std::mt19937 gen(412222);
int rng(int n) { return gen() % n; }
constexpr int dr[] = {-1, 0, 1, 0}, dc[] = {0, 1, 0, -1};
std::vector<std::optional<std::int64_t>>
gravity(int w, const std::vector<std::pair<int, std::int64_t>> &blocks) {
  std::vector<std::optional<std::int64_t>> ans(blocks.size());
  std::vector<std::vector<int>> by(w, std::vector<int>(13, -1));
  for (int i = 0; i < (int)blocks.size(); ++i) {
    by[blocks[i].first][blocks[i].second] = i;
  }
  for (int now = 1; now <= 15; ++now) {
    bool full = true;
    for (auto const &col : by) {
      full &= col[1] >= 0;
    }
    if (full) {
      for (auto &col : by) {
        ans[col[1]] = now;
        col[1] = -1;
      }
    }
    for (auto &col : by) {
      for (int y = 2; y < 13; ++y) {
        if (col[y - 1] < 0) {
          std::swap(col[y - 1], col[y]);
        }
      }
    }
  }
  return ans;
}
int tiling(int x, int y, int t, int u) {
  auto tile = [](int i, int j) { return std::pair{i - ((i + j) % 2 + 2) % 2, j}; };
  auto s = tile(x, y), target = tile(t, u);
  std::set<std::pair<int, int>> vis{s};
  std::vector<std::pair<int, int>> layer{s};
  for (int d = 0;; ++d) {
    if (vis.contains(target)) {
      return d;
    }
    std::vector<std::pair<int, int>> next;
    for (auto [i, j] : layer) {
      for (int b : {0, 1}) {
        for (int e = 0; e < 4; ++e) {
          auto c = tile(i + b + dc[e], j + dr[e]);
          if (vis.insert(c).second) {
            next.push_back(c);
          }
        }
      }
    }
    layer.swap(next);
  }
}
int squares(const Bits &g) {
  std::vector<Cell> p;
  for (int i = 0; i < (int)g.size(); ++i) {
    for (int j = 0; j < (int)g[i].size(); ++j) {
      if (g[i][j] == '1') {
        p.push_back({i, j});
      }
    }
  }
  int ans = 0;
  for (int a = 0; a < (int)p.size(); ++a) {
    for (int b = 0; b < a; ++b) {
      for (int c = 0; c < b; ++c) {
        for (int d = 0; d < c; ++d) {
          std::vector<int> ds;
          std::array<int, 4> idx{a, b, c, d};
          for (int j = 0; j < 4; ++j) {
            for (int k = 0; k < j; ++k) {
              auto A = p[idx[j]], B = p[idx[k]];
              auto r = A.r - B.r, x = A.c - B.c;
              ds.push_back(r * r + x * x);
            }
          }
          std::sort(ds.begin(), ds.end());
          ans += ds[0] == ds[3] && ds[4] == ds[5] && ds[4] == 2 * ds[0];
        }
      }
    }
  }
  return ans;
}
int paths(const Matrix &a) {
  int h = a.size(), w = a[0].size();
  std::string moves(h - 1, 'D');
  moves += std::string(w - 1, 'R');
  int ans = 0;
  do {
    int r = 0, c = 0;
    std::set<int> seen{a[0][0]};
    for (char d : moves) {
      r += d == 'D';
      c += d == 'R';
      seen.insert(a[r][c]);
    }
    ans += static_cast<int>(seen.size()) == h + w - 1;
  } while (std::next_permutation(moves.begin(), moves.end()));
  return ans;
}
std::optional<BingoDraw> bingo(int n, const std::vector<Cell> &ds) {
  Bits g(n, std::string(n, '0'));
  for (std::size_t i = 0; i < ds.size(); ++i) {
    g[ds[i].r][ds[i].c] = '1';
    BingoDraw out{i + 1, {}};
    for (int k = 0; k < n; ++k) {
      bool row = true;
      for (int c = 0; c < n; ++c) {
        row &= g[k][c] == '1';
      }
      if (row) {
        out.lines.emplace_back('R', k);
      }
    }
    for (int k = 0; k < n; ++k) {
      bool col = true;
      for (int r = 0; r < n; ++r) {
        col &= g[r][k] == '1';
      }
      if (col) {
        out.lines.emplace_back('C', k);
      }
    }
    bool d = true, b = true;
    for (int j = 0; j < n; ++j) {
      d &= g[j][j] == '1';
      b &= g[j][n - 1 - j] == '1';
    }
    if (d) {
      out.lines.emplace_back('D', 0);
    }
    if (b) {
      out.lines.emplace_back('A', 0);
    }
    if (!out.lines.empty()) {
      return out;
    }
  }
  return std::nullopt;
}
bool connected(int mask, int h, int w) {
  int start = std::countr_zero(static_cast<unsigned>(mask)), seen = 1 << start;
  for (;;) {
    int next = seen;
    for (int i = 0; i < h * w; ++i) {
      if (seen >> i & 1) {
        for (int j = 0; j < h * w; ++j) {
          if ((mask >> j & 1) && std::abs(i / w - j / w) + std::abs(i % w - j % w) == 1) {
            next |= 1 << j;
          }
        }
      }
    }
    if (next == seen) {
      return seen == mask;
    }
    seen = next;
  }
}
bool sym(const Bits &a, const std::vector<int> &rr, const std::vector<int> &cc) {
  int h = rr.size(), w = cc.size();
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[rr[r]][cc[c]] != a[rr[h - 1 - r]][cc[w - 1 - c]]) {
        return false;
      }
    }
  }
  return true;
}
bool sym_brute(const Bits &a) {
  std::vector<int> rr(a.size()), cc(a[0].size());
  std::iota(rr.begin(), rr.end(), 0);
  std::iota(cc.begin(), cc.end(), 0);
  do {
    do {
      if (sym(a, rr, cc)) {
        return true;
      }
    } while (std::next_permutation(cc.begin(), cc.end()));
  } while (std::next_permutation(rr.begin(), rr.end()));
  return false;
}
int rooks(int h, int w, const std::vector<Cell> &blocked) {
  std::set<std::pair<int, int>> walls, vis{{0, 0}};
  for (auto p : blocked) {
    walls.emplace(p.r, p.c);
  }
  for (int move = 0; move < 2; ++move) {
    auto prev = vis;
    for (auto [i, j] : prev) {
      for (int r = i + 1; r < h && !walls.contains({r, j}); ++r) {
        vis.emplace(r, j);
      }
      for (int c = j + 1; c < w && !walls.contains({i, c}); ++c) {
        vis.emplace(i, c);
      }
    }
  }
  return vis.size();
}
std::optional<long long> best3(const Matrix &a, int k) {
  int h = a.size(), w = a[0].size();
  std::vector<std::pair<std::uint64_t, long long>> choices;
  for (int r = 0; r <= h - k; ++r) {
    for (int c = 0; c <= w - k; ++c) {
      std::uint64_t mask = 0;
      long long v = 0;
      for (int y = 0; y < k; ++y) {
        for (int x = 0; x < k; ++x) {
          mask |= std::uint64_t(1) << ((r + y) * w + c + x);
          v += a[r + y][c + x];
        }
      }
      choices.push_back({mask, v});
    }
  }
  std::optional<long long> ans;
  for (int i = 0; i < (int)choices.size(); ++i) {
    for (int j = 0; j < i; ++j) {
      for (int t = 0; t < j; ++t) {
        auto [a, x] = choices[i];
        auto [b, y] = choices[j];
        auto [c, z] = choices[t];
        if (!(a & b) && !(a & c) && !(b & c)) {
          if (!ans || x + y + z > *ans) {
            ans = x + y + z;
          }
        }
      }
    }
  }
  return ans;
}
} // namespace
int main() {
  for (int t = 0; t < 800; ++t) {
    int w = 1 + rng(5);
    std::vector<std::pair<int, std::int64_t>> b;
    for (int c = 0; c < w; ++c) {
      for (int y = 1; y <= 10; ++y) {
        if (rng(4) == 0) {
          b.emplace_back(c, y);
        }
      }
    }
    std::shuffle(b.begin(), b.end(), gen);
    ck(gravity(w, b) == falling_block_layer_times(w, b));
  }
  for (int y = -3; y <= 3; ++y) {
    for (int x = -3; x <= 3; ++x) {
      for (int v = -3; v <= 3; ++v) {
        for (int u = -3; u <= 3; ++u) {
          ck(brick_floor_tile_distance(x, y, u, v) == tiling(x, y, u, v));
        }
      }
    }
  }
  for (int h = 1; h <= 3; ++h) {
    for (int w = 1; w <= 3; ++w) {
      for (int m = 0; m < (1 << (h * w)); ++m) {
        Bits b(h, std::string(w, '0'));
        for (int i = 0; i < h * w; ++i) {
          b[i / w][i % w] += m >> i & 1;
        }
        ck(marked_lattice_squares(b) == squares(b));
        std::vector<int> count(9);
        for (int sub = m; sub; sub = (sub - 1) & m) {
          int k = std::popcount(static_cast<unsigned>(sub));
          if (k <= 8 && connected(sub, h, w)) {
            ++count[k];
          }
        }
        for (int k = 1; k <= std::min(8, h * w); ++k) {
          ck(connected_red_selections(b, k) == static_cast<std::size_t>(count[k]));
        }
      }
    }
  }
  for (int i = 0; i < 450; ++i) {
    int h = 1 + rng(5), w = 1 + rng(5);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &x : row) {
        x = rng(10);
      }
    }
    ck(no_repeat_monotone_paths(a) == paths(a));
  }
  for (int it = 0; it < 700; ++it) {
    int n = 1 + rng(6);
    std::vector<Cell> v;
    for (int i = rng(3 * n * n); i; --i) {
      v.push_back({rng(n), rng(n)});
    }
    auto x = bingo(n, v), y = earliest_bingo_draw(n, v);
    ck(x.has_value() == y.has_value());
    if (x) {
      ck(x->turn == y->turn && x->lines == y->lines);
    }
  }
  for (int h = 1; h <= 3; ++h) {
    for (int w = 1; w <= 4; ++w) {
      std::vector<std::int64_t> sum(h * w + 1), cnt(h * w + 1);
      for (int m = 1; m < (1 << (h * w)); ++m) {
        int t = h, b = -1, l = w, r = -1;
        for (int i = 0; i < h * w; ++i) {
          if (m >> i & 1) {
            t = std::min(t, i / w);
            b = std::max(b, i / w);
            l = std::min(l, i % w);
            r = std::max(r, i % w);
          }
        }
        int k = std::popcount(static_cast<unsigned>(m));
        sum[k] += (b - t + 1) * (r - l + 1);
        ++cnt[k];
      }
      for (int k = 1; k <= h * w; ++k) {
        ck(cnt[k] * expected_marked_bounds(h, w, k) % 998244353 == sum[k] % 998244353);
      }
    }
  }
  for (int t = 0; t < 700; ++t) {
    int h = 1 + rng(4), w = 1 + rng(4);
    Bits a(h, std::string(w, 'a'));
    for (auto &row : a) {
      for (auto &x : row) {
        x += rng(3);
      }
    }
    auto found = half_turn_row_column_order(a);
    ck(found.has_value() == sym_brute(a));
    if (found) {
      auto [rr, cc] = *found;
      ck(sym(a, rr, cc));
      std::sort(rr.begin(), rr.end());
      std::sort(cc.begin(), cc.end());
      ck(std::unique(rr.begin(), rr.end()) == rr.end() &&
         std::unique(cc.begin(), cc.end()) == cc.end());
    }
  }
  for (int m = 0; m < 1 << 11; ++m) {
    std::vector<Cell> wall;
    for (int v = 1; v < 12; ++v) {
      if (m >> (v - 1) & 1) {
        wall.push_back({v / 4, v % 4});
      }
    }
    ck(two_rook_reach_count(3, 4, wall) == rooks(3, 4, wall));
  }
  for (int t = 0; t < 900; ++t) {
    int h = 1 + rng(6), w = 1 + rng(6), k = 1 + rng(4);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &v : row) {
        v = rng(31) - 15;
      }
    }
    auto x = best3(a, k);
    auto y = three_disjoint_squares(a, k);
    ck(x.has_value() == y.has_value());
    if (y) {
      ck(*x == y->sum);
      std::set<std::pair<int, int>> occupied;
      long long sum = 0;
      for (auto p : y->corners) {
        ck(p.r >= 0 && p.c >= 0 && p.r + k <= h && p.c + k <= w);
        for (int i = 0; i < k; ++i) {
          for (int j = 0; j < k; ++j) {
            ck(occupied.emplace(p.r + i, p.c + j).second);
            sum += a[p.r + i][p.c + j];
          }
        }
      }
      ck(y->sum == sum);
    }
  }
  std::cout << ct << " checks\n";
}
