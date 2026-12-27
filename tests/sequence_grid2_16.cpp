#include "../daily/algorithm/NorthWestMexGrid.hpp"
#include "../daily/algorithm/FourColorGridDerangement.hpp"
#include "../daily/algorithm/GuillotineSquareCuts.hpp"
#include "../daily/algorithm/SparseTrapMonotonePaths.hpp"
#include "../daily/algorithm/DisjointLetterPermutationCompletions.hpp"
#include "../daily/algorithm/QuadrantKnightDistance.hpp"
#include "../daily/algorithm/KnightCircuitEight.hpp"
#include "../daily/algorithm/IndependentRobotVacancies.hpp"
#include "../daily/algorithm/NonattackingBishopCounts.hpp"
#include "../daily/algorithm/SquareColorSymmetryClasses.hpp"
#include <array>
#include <cmath>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <set>
#include <tuple>
using namespace eez::daily::board;
namespace {
int checks = 0;
void ck(bool x) {
  ++checks;
  if (!x) {
    throw std::runtime_error("check " + std::to_string(checks));
  }
}
std::mt19937 gen(88626);
int rnd(int n) { return gen() % n; }
int cuts(int h, int w) {
  std::map<std::pair<int, int>, int> memo;
  auto rec = [&](auto &&self, int a, int b) -> int {
    if (a == b) {
      return 0;
    }
    if (a > b) {
      std::swap(a, b);
    }
    auto it = memo.find({a, b});
    if (it != memo.end()) {
      return it->second;
    }
    int x = a * b;
    for (int t = 1; t < a; ++t) {
      x = std::min(x, 1 + self(self, t, b) + self(self, a - t, b));
    }
    for (int t = 1; t < b; ++t) {
      x = std::min(x, 1 + self(self, a, t) + self(self, a, b - t));
    }
    memo[{a, b}] = x;
    return x;
  };
  return rec(rec, h, w);
}
int letters(const Bits &g) {
  int n = g.size();
  std::vector<int> a(n), b(n);
  std::iota(a.begin(), a.end(), 0);
  std::iota(b.begin(), b.end(), 0);
  int ans = 0;
  do {
    do {
      bool ok = true;
      for (int r = 0; r < n; ++r) {
        if (a[r] == b[r]) {
          ok = false;
        }
        for (int c = 0; c < n; ++c) {
          if ((g[r][c] == 'A' && a[r] != c) || (g[r][c] == 'B' && b[r] != c)) {
            ok = false;
          }
        }
      }
      ans += ok;
    } while (std::next_permutation(b.begin(), b.end()));
  } while (std::next_permutation(a.begin(), a.end()));
  return ans;
}
std::pair<int, int> colors(int n, int q) {
  int S = n * n, total = 1;
  for (int i = 0; i < S; ++i) {
    total *= q;
  }
  std::set<std::vector<int>> rot, all;
  for (int raw = 0; raw < total; ++raw) {
    std::vector<int> a(S);
    int v = raw;
    for (auto &x : a) {
      x = v % q;
      v /= q;
    }
    auto br = a, bd = a;
    for (int refl = 0; refl <= 1; ++refl) {
      auto z = a;
      if (refl) {
        for (int r = 0; r < n; ++r) {
          std::reverse(z.begin() + r * n, z.begin() + (r + 1) * n);
        }
      }
      for (int k = 0; k < 4; ++k) {
        if (!refl) {
          br = std::min(br, z);
        }
        bd = std::min(bd, z);
        auto b = z;
        for (int r = 0; r < n; ++r) {
          for (int c = 0; c < n; ++c) {
            b[c * n + n - 1 - r] = z[r * n + c];
          }
        }
        z = b;
      }
    }
    rot.insert(br);
    all.insert(bd);
  }
  return {static_cast<int>(rot.size()), static_cast<int>(all.size())};
}
} // namespace
int main() {
  constexpr int size = 40;
  Matrix m(size, std::vector<std::int32_t>(size));
  for (int r = 0; r < size; ++r) {
    for (int c = 0; c < size; ++c) {
      std::set<int> seen;
      for (int i = 0; i < r; ++i) {
        seen.insert(m[i][c]);
      }
      for (int j = 0; j < c; ++j) {
        seen.insert(m[r][j]);
      }
      int k = 0;
      while (seen.contains(k)) {
        ++k;
      }
      m[r][c] = k;
      ck(north_west_mex_cell(r, c) == static_cast<unsigned>(k));
    }
  }
  auto win = north_west_mex_window(17, 9, 5, 13);
  for (int i = 0; i < 5; ++i) {
    for (int j = 0; j < 13; ++j) {
      ck(win[i][j] == static_cast<unsigned>(m[17 + i][9 + j]));
    }
  }
  for (int t = 0; t < 400; ++t) {
    int h = 1 + rnd(6), w = 1 + rnd(6);
    Bits g(h, std::string(w, 'A'));
    for (auto &row : g) {
      for (auto &c : row) {
        c += rnd(4);
      }
    }
    auto z = four_color_grid_derangement(g);
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        char x = z[r][c];
        ck(x >= 'A' && x <= 'D' && x != g[r][c] && (!r || z[r - 1][c] != x) &&
           (!c || z[r][c - 1] != x));
      }
    }
  }
  for (int h = 1; h <= 18; ++h) {
    for (int w = 1; w <= 18; ++w) {
      auto p = guillotine_square_cuts(h, w);
      ck((int)p.size() == cuts(h, w));
      using R = std::array<int, 4>;
      std::set<R> parts{{0, 0, h, w}};
      for (auto [r, c, a, b, hor, v] : p) {
        ck(parts.erase({r, c, a, b}) != 0);
        ck(v > 0 && v < (hor ? a : b));
        if (hor) {
          parts.insert({r, c, v, b});
          parts.insert({r + v, c, a - v, b});
        } else {
          parts.insert({r, c, a, v});
          parts.insert({r, c + v, a, b - v});
        }
      }
      for (auto rect : parts) {
        ck(rect[2] == rect[3]);
      }
    }
  }
  for (int t = 0; t < 700; ++t) {
    int h = 1 + rnd(6), w = 1 + rnd(6);
    std::vector<Cell> traps;
    std::set<std::pair<int, int>> blocks;
    for (int i = rnd(15); i; --i) {
      Cell p{rnd(h), rnd(w)};
      traps.push_back(p);
      blocks.emplace(p.r, p.c);
    }
    Matrix x(h, std::vector<std::int32_t>(w));
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        if (blocks.contains({r, c})) {
          continue;
        }
        x[r][c] = (r == 0 && c == 0) + (r ? x[r - 1][c] : 0) + (c ? x[r][c - 1] : 0);
      }
    }
    ck(sparse_trap_monotone_paths(h, w, traps) == x.back().back());
  }
  for (int code = 0; code < 81; ++code) {
    Bits a(2, std::string(2, '.'));
    int x = code;
    for (auto &row : a) {
      for (auto &y : row) {
        y = std::string(".AB")[x % 3];
        x /= 3;
      }
    }
    ck(disjoint_letter_permutation_completions(a) == letters(a));
  }
  for (int t = 0; t < 350; ++t) {
    int n = 1 + rnd(5);
    Bits a(n, std::string(n, '.'));
    for (int k = rnd(n * n + 1); k; --k) {
      a[rnd(n)][rnd(n)] = rnd(2) ? 'A' : 'B';
    }
    ck(disjoint_letter_permutation_completions(a) == letters(a));
  }
  constexpr int S = 71;
  std::vector<int> dist(S * S, -1), q{0};
  dist[0] = 0;
  for (std::size_t i = 0; i < q.size(); ++i) {
    int v = q[i];
    for (int a : {-2, -1, 1, 2}) {
      for (int b : {-2, -1, 1, 2}) {
        int r = v / S + a, c = v % S + b;
        if (a * a + b * b == 5 && r >= 0 && r < S && c >= 0 && c < S && dist[r * S + c] < 0) {
          dist[r * S + c] = dist[v] + 1;
          q.push_back(r * S + c);
        }
      }
    }
  }
  for (int r = 0; r < 35; ++r) {
    for (int c = 0; c < 35; ++c) {
      ck(quadrant_knight_distance(r, c) == dist[r * S + c]);
    }
  }
  for (int i = 0; i < 64; ++i) {
    Cell s{i / 8, i % 8};
    auto x = knight_circuit_eight(s);
    std::set<std::pair<int, int>> seen;
    ck(x[0] == s);
    for (int k = 0; k < 64; ++k) {
      auto a = x[k], b = x[(k + 1) % 64];
      int y = std::abs(b.r - a.r), z = std::abs(b.c - a.c);
      ck(a.r >= 0 && a.r < 8 && a.c >= 0 && a.c < 8 && seen.emplace(a.r, a.c).second &&
         std::min(y, z) == 1 && std::max(y, z) == 2);
    }
  }
  for (int h = 1; h <= 2; ++h) {
    for (int w = 1; w <= 2; ++w) {
      for (int turns = 0; turns <= 3; ++turns) {
        int n = h * w;
        std::vector<std::vector<long double>> probs(n, std::vector<long double>(n));
        for (int s = 0; s < n; ++s) {
          auto rec = [&](auto &&self, int v, int k, long double prob) -> void {
            if (!k) {
              probs[s][v] += prob;
              return;
            }
            std::vector<int> adj;
            for (int j = 0; j < n; ++j) {
              if (std::abs(v / w - j / w) + std::abs(v % w - j % w) == 1) {
                adj.push_back(j);
              }
            }
            if (adj.empty()) {
              adj.push_back(v);
            }
            for (int u : adj) {
              self(self, u, k - 1, prob / adj.size());
            }
          };
          rec(rec, s, turns, 1);
        }
        long double exp = 0;
        auto joint = [&](auto &&self, int i, unsigned occupied, long double p) -> void {
          if (i == n) {
            exp += p * (n - std::popcount(occupied));
            return;
          }
          for (int v = 0; v < n; ++v) {
            self(self, i + 1, occupied | (1u << v), p * probs[i][v]);
          }
        };
        joint(joint, 0, 0, 1);
        auto ans = independent_robot_vacancies(h, w, turns);
        ck(std::abs(ans.expected - exp) < 1e-12L);
      }
    }
  }
  for (int n = 1; n <= 4; ++n) {
    std::vector<int> count(n * n + 1);
    for (unsigned mask = 0; mask < (1u << (n * n)); ++mask) {
      bool ok = true;
      std::set<int> pos, neg;
      for (int i = 0; i < n * n; ++i) {
        if (mask >> i & 1) {
          ok &= pos.insert(i / n + i % n).second;
          ok &= neg.insert(i / n - i % n).second;
        }
      }
      if (ok) {
        ++count[std::popcount(mask)];
      }
    }
    for (int k = 0; k <= n * n; ++k) {
      for (auto mod : {1u, 63u, 1000000007u, 4294967295u}) {
        ck(nonattacking_bishop_counts(n, k, mod) == count[k] % mod);
      }
    }
  }
  for (int n = 1; n <= 3; ++n) {
    for (int k = 0; k <= 3; ++k) {
      auto [r, d] = colors(n, k);
      auto z = square_color_symmetry_classes(n, k);
      ck(z.rotations == static_cast<unsigned>(r) && z.dihedral == static_cast<unsigned>(d));
    }
  }
  std::cout << checks << " checks\n";
}
