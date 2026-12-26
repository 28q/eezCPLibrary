#include "../daily/algorithm/SignedDifferenceMonotonePath.hpp"
#include "../daily/algorithm/RectangleMinimumSumProduct.hpp"
#include "../daily/algorithm/MonotoneWageJourney.hpp"
#include "../daily/algorithm/StrideLabelGridDistance.hpp"
#include "../daily/algorithm/AreaCappedRectangleLedger.hpp"
#include "../daily/algorithm/ExactSubboardOccurrences.hpp"
#include "../daily/algorithm/AllLampSubsetIllumination.hpp"
#include "../daily/algorithm/RectangleTokenAssignments.hpp"
#include "../daily/algorithm/MaximumZebraNeighbors.hpp"
#include "../daily/algorithm/ManhattanStationPair.hpp"
#include <iostream>
#include <numeric>
#include <random>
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
std::mt19937 gen(233108);
int rnd(int n) { return gen() % n; }
int balance(const Matrix &a, const Matrix &b) {
  int h = a.size(), w = a[0].size(), ans = 1 << 27;
  std::vector<int> v;
  auto f = [&](auto &&self, int i, int j) -> void {
    v.push_back(a[i][j] - b[i][j]);
    if (i == h - 1 && j == w - 1) {
      for (unsigned mask = 0; mask < (1u << v.size()); ++mask) {
        int z = 0;
        for (unsigned k = 0; k < v.size(); ++k) {
          z += (mask >> k & 1) ? v[k] : -v[k];
        }
        ans = std::min(ans, std::abs(z));
      }
    } else {
      if (i + 1 < h) {
        self(self, i + 1, j);
      }
      if (j + 1 < w) {
        self(self, i, j + 1);
      }
    }
    v.pop_back();
  };
  f(f, 0, 0);
  return ans;
}
int wages(const Matrix &p, const Matrix &right, const Matrix &down) {
  int h = p.size(), w = p[0].size(), budget = 10 * (h + w);
  using T = std::tuple<int, int, int>;
  std::set<T> cur{{0, 0, 0}}, seen = cur;
  for (int t = 0;; ++t) {
    std::set<T> next;
    for (auto [r, c, m] : cur) {
      if (r == h - 1 && c == w - 1) {
        return t;
      }
      auto push = [&](T z) {
        if (seen.insert(z).second) {
          next.insert(z);
        }
      };
      if (m < budget) {
        push(T{r, c, std::min(budget, m + p[r][c])});
      }
      if (r + 1 < h && m >= down[r][c]) {
        push(T{r + 1, c, m - down[r][c]});
      }
      if (c + 1 < w && m >= right[r][c]) {
        push(T{r, c + 1, m - right[r][c]});
      }
    }
    if (next.empty()) {
      throw std::logic_error("oracle");
    }
    cur.swap(next);
  }
}
int lamp(const Bits &b, int mod) {
  int h = b.size(), w = b[0].size();
  std::vector<int> free;
  for (int i = 0; i < h * w; ++i) {
    if (b[i / w][i % w] == '0') {
      free.push_back(i);
    }
  }
  unsigned S = free.size();
  int sum = 0;
  for (unsigned mask = 0; mask < 1u << S; ++mask) {
    std::set<int> lit;
    for (unsigned j = 0; j < S; ++j) {
      if (mask >> j & 1) {
        int x = free[j] / w, y = free[j] % w;
        for (int d = 0; d < 4; ++d) {
          int r = x, c = y;
          while (r >= 0 && r < h && c >= 0 && c < w && b[r][c] == '0') {
            lit.insert(r * w + c);
            r += (d == 0) - (d == 2);
            c += (d == 1) - (d == 3);
          }
        }
      }
    }
    sum = (sum + lit.size()) % mod;
  }
  return sum;
}
int assign(const std::vector<std::array<int, 4>> &rect) {
  auto f = [&](auto &&self, int at, int usedrows, int usedcols) -> int {
    if (at == int(rect.size())) {
      return 0;
    }
    auto [t, l, b, r] = rect[at];
    int best = self(self, at + 1, usedrows, usedcols);
    for (int y = t; y < b; ++y) {
      for (int x = l; x < r; ++x) {
        if (!(usedrows >> y & 1) && !(usedcols >> x & 1)) {
          best = std::max(best, 1 + self(self, at + 1, usedrows | (1 << y), usedcols | (1 << x)));
        }
      }
    }
    return best;
  };
  return f(f, 0, 0, 0);
}
int zebra(const Bits &b) {
  int h = b.size(), w = b[0].size(), k = 0;
  std::vector<int> u;
  for (int i = 0; i < h * w; ++i) {
    if (b[i / w][i % w] == '?') {
      u.push_back(i);
    }
  }
  auto a = b;
  for (unsigned z = 0; z < (1u << u.size()); ++z) {
    for (unsigned j = 0; j < u.size(); ++j) {
      a[u[j] / w][u[j] % w] = (z >> j & 1) ? 'W' : 'B';
    }
    int sc = 0;
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        if (j) {
          sc += a[i][j - 1] != a[i][j];
        }
        if (i) {
          sc += a[i - 1][j] != a[i][j];
        }
      }
    }
    k = std::max(k, sc);
  }
  return k;
}
} // namespace
int main() {
  for (int it = 0; it < 720; ++it) {
    int h = 1 + rnd(4), w = 1 + rnd(4);
    Matrix a(h, std::vector<std::int32_t>(w)), b = a;
    for (auto &row : a) {
      for (auto &v : row) {
        v = rnd(220) - 110;
      }
    }
    for (auto &row : b) {
      for (auto &v : row) {
        v = rnd(256) - 128;
      }
    }
    ck(signed_difference_monotone_path(a, b) == balance(a, b));
  }
  for (int it = 0; it < 560; ++it) {
    int h = 1 + rnd(5), w = 1 + rnd(5);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &x : row) {
        x = rnd(18);
      }
    }
    std::int64_t best = 0;
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        for (int b = r; b < h; ++b) {
          for (int e = c; e < w; ++e) {
            int low = 999, sum = 0;
            for (int i = r; i <= b; ++i) {
              for (int j = c; j <= e; ++j) {
                low = std::min(low, a[i][j]);
                sum += a[i][j];
              }
            }
            best = std::max(best, std::int64_t(low) * sum);
          }
        }
      }
    }
    ck(rectangle_minimum_sum_product(a) == best);
  }
  for (int it = 0; it < 480; ++it) {
    int h = 1 + rnd(4), w = 1 + rnd(4);
    Matrix p(h, std::vector<std::int32_t>(w)), r(h, std::vector<std::int32_t>(w - 1)),
        d(h - 1, std::vector<std::int32_t>(w));
    for (auto &row : p) {
      for (auto &x : row) {
        x = 1 + rnd(9);
      }
    }
    for (auto *a : {&r, &d}) {
      for (auto &row : *a) {
        for (auto &x : row) {
          x = rnd(9);
        }
      }
    }
    ck(monotone_wage_journey(p, r, d) == wages(p, r, d));
  }
  for (int it = 0; it < 200; ++it) {
    int h = 1 + rnd(6), w = 1 + rnd(6), n = h * w, k = 1 + rnd(n + 2);
    std::vector<int> perm(n);
    std::iota(perm.begin(), perm.end(), 0);
    std::shuffle(perm.begin(), perm.end(), gen);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (int i = 0; i < n; ++i) {
      a[perm[i] / w][perm[i] % w] = i + 1;
    }
    StrideLabelGridDistance s(a, k);
    for (int l = 0; l < n; ++l) {
      int z = 0;
      for (int r = l; r < n; r += k) {
        if (r > l) {
          z += std::abs(perm[r] / w - perm[r - k] / w) + std::abs(perm[r] % w - perm[r - k] % w);
        }
        ck(s.distance(l + 1, r + 1) == z);
      }
    }
  }
  for (int it = 0; it < 350; ++it) {
    int h = 1 + rnd(4), w = 1 + rnd(5);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (int &x : row) {
        x = rnd(22) - 12;
      }
    }
    AreaCappedRectangleLedger s(a);
    for (int k = 0; k <= h * w + 1; ++k) {
      int best = -99999;
      for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
          for (int u = y; u < h; ++u) {
            for (int v = x; v < w; ++v) {
              if ((u - y + 1) * (v - x + 1) <= k) {
                int z = 0;
                for (int r = y; r <= u; ++r) {
                  for (int c = x; c <= v; ++c) {
                    z += a[r][c];
                  }
                }
                best = std::max(best, z);
              }
            }
          }
        }
      }
      ck(s.best(k).value_or(-99999) == best);
    }
  }
  for (int it = 0; it < 1100; ++it) {
    int h = 1 + rnd(5), w = 1 + rnd(5), p = 1 + rnd(4), q = 1 + rnd(4);
    Bits a(h, std::string(w, 0)), b(p, std::string(q, 0));
    for (auto *g : {&a, &b}) {
      for (auto &row : *g) {
        for (char &c : row) {
          c = char(rnd(3) * 102);
        }
      }
    }
    std::vector<Cell> hits;
    for (int i = 0; i + p <= h; ++i) {
      for (int j = 0; j + q <= w; ++j) {
        bool yes = true;
        for (int r = 0; r < p; ++r) {
          yes &= a[i + r].substr(j, q) == b[r];
        }
        if (yes) {
          hits.push_back({i, j});
        }
      }
    }
    ck(exact_subboard_occurrences(a, b) == hits);
  }
  for (int mask = 0; mask < 512; ++mask) {
    Bits a(3, std::string(3, '0'));
    for (int i = 0; i < 9; ++i) {
      a[i / 3][i % 3] += (mask >> i) & 1;
    }
    int mod = 1 + rnd(998);
    ck(all_lamp_subset_illumination(a, mod) == unsigned(lamp(a, mod)));
  }
  for (int it = 0; it < 600; ++it) {
    int h = 1 + rnd(4), w = 1 + rnd(4), n = rnd(7);
    std::vector<std::array<int, 4>> rect;
    for (int j = 0; j < n; ++j) {
      int a = rnd(h + 1), b = rnd(h + 1), c = rnd(w + 1), d = rnd(w + 1);
      rect.push_back({std::min(a, b), std::min(c, d), std::max(a, b), std::max(c, d)});
    }
    auto a = rectangle_token_assignments(h, w, rect);
    std::set<int> rows, cols;
    for (int i = 0; i < n; ++i) {
      if (a[i]) {
        auto [r, c] = *a[i];
        auto [t, l, b, d] = rect[i];
        ck(t <= r && r < b && l <= c && c < d && rows.insert(r).second && cols.insert(c).second);
      }
    }
    ck(int(rows.size()) == assign(rect));
  }
  for (int it = 0; it < 600; ++it) {
    int h = 1 + rnd(3), w = 1 + rnd(4);
    Bits a(h, std::string(w, '?'));
    for (auto &row : a) {
      for (auto &c : row) {
        c = "?BW"[rnd(3)];
      }
    }
    auto [b, g] = maximum_zebra_neighbors(a);
    ck(b == zebra(a) && b == zebra(g));
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        ck(g[r][c] != '?' && (a[r][c] == '?' || g[r][c] == a[r][c]));
      }
    }
  }
  for (int it = 0; it < 700; ++it) {
    int h = 1 + rnd(6), w = 1 + rnd(6), unit = rnd(8);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (int &v : row) {
        v = rnd(50) - 25;
      }
    }
    auto cost = [&](int i, int j) {
      return a[i / w][i % w] + a[j / w][j % w] +
             unit * (std::abs(i / w - j / w) + std::abs(i % w - j % w));
    };
    auto p = manhattan_station_pair(a, unit);
    if (h * w < 2) {
      ck(!p);
      continue;
    }
    int ans = 999;
    for (int i = 0; i < h * w; ++i) {
      for (int j = 0; j < i; ++j) {
        ans = std::min(ans, cost(i, j));
      }
    }
    ck(p && p->cost == ans && p->first != p->second &&
       cost(p->first.r * w + p->first.c, p->second.r * w + p->second.c) == ans);
  }
  std::cout << checks << " independent checks\n";
}
