#include "../daily/algorithm/BoardDictionaryWords.hpp"
#include "../daily/algorithm/VisitEveryFloorPath.hpp"
#include "../daily/algorithm/ThresholdFloodProfile.hpp"
#include "../daily/algorithm/DistinctNeighborDigitColumns.hpp"
#include "../daily/algorithm/MaxSignedPathProduct.hpp"
#include "../daily/algorithm/ThreeCornerFruitTour.hpp"
#include "../daily/algorithm/ClockwiseVPattern.hpp"
#include "../daily/algorithm/BalancedCutWithDiscount.hpp"
#include "../daily/algorithm/RechargeLitterTour.hpp"
#include "../daily/algorithm/TopRhombusBorders.hpp"
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int checks = 0;
void ck(bool x) {
  ++checks;
  if (!x) {
    throw std::runtime_error("check " + std::to_string(checks));
  }
}
std::mt19937 gen(142243);
int rnd(int n) { return gen() % n; }
constexpr int dy[] = {-1, 0, 1, 0}, dx[] = {0, 1, 0, -1};
bool spell(Bits g, std::string word) {
  int h = g.size(), w = g[0].size();
  auto dfs = [&](auto &&self, int r, int c, std::size_t i) -> bool {
    if (r < 0 || c < 0 || r >= h || c >= w || g[r][c] != word[i]) {
      return false;
    }
    if (i + 1 == word.size()) {
      return true;
    }
    g[r][c] = '!';
    bool found = false;
    for (int d = 0; d < 4; ++d) {
      if (self(self, r + dy[d], c + dx[d], i + 1)) {
        found = true;
        break;
      }
    }
    g[r][c] = word[i];
    return found;
  };
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (dfs(dfs, r, c, 0)) {
        return true;
      }
    }
  }
  return false;
}
int all_paths(const Bits &g, Cell s, Cell t) {
  int h = g.size(), w = g[0].size(), start = s.r * w + s.c, end = t.r * w + t.c;
  std::vector<int> mid;
  for (int i = 0; i < h * w; ++i) {
    if (g[i / w][i % w] == '.' && i != start && i != end) {
      mid.push_back(i);
    }
  }
  if (start == end) {
    return mid.empty();
  }
  int count = 0;
  do {
    int at = start;
    bool ok = true;
    for (int v : mid) {
      if (std::abs(at / w - v / w) + std::abs(at % w - v % w) != 1) {
        ok = false;
        break;
      }
      at = v;
    }
    if (ok && std::abs(at / w - end / w) + std::abs(at % w - end % w) == 1) {
      ++count;
    }
  } while (std::next_permutation(mid.begin(), mid.end()));
  return count;
}
int flood(const Matrix &a, int s, int k) {
  int h = a.size(), w = a[0].size();
  if (a[s / w][s % w] >= k) {
    return 0;
  }
  std::set<int> seen{s};
  for (;;) {
    auto prev = seen;
    for (int p : prev) {
      for (int d = 0; d < 4; ++d) {
        int r = p / w + dy[d], c = p % w + dx[d];
        if (r >= 0 && c >= 0 && r < h && c < w && a[r][c] < k) {
          seen.insert(r * w + c);
        }
      }
    }
    if (prev == seen) {
      return seen.size();
    }
  }
}
int digit_plan(const Matrix &a) {
  int h = a.size(), w = a[0].size(), best = h * w;
  auto dfs = [&](auto &&self, int c, int prev, int cost) -> void {
    if (c == w) {
      best = std::min(best, cost);
      return;
    }
    for (int d = 0; d < 10; ++d) {
      if (d == prev) {
        continue;
      }
      int misses = 0;
      for (auto row : a) {
        misses += row[c] != d;
      }
      self(self, c + 1, d, cost + misses);
    }
  };
  dfs(dfs, 0, -1, 0);
  return best;
}
std::optional<long long> prod(const Matrix &a) {
  int h = a.size(), w = a[0].size();
  std::string paths(h - 1, 'D');
  paths += std::string(w - 1, 'R');
  std::optional<long long> b;
  do {
    int r = 0, c = 0;
    long long p = a[0][0];
    for (char x : paths) {
      r += x == 'D';
      c += x == 'R';
      p *= a[r][c];
    }
    if (p >= 0 && (!b || p > *b)) {
      b = p;
    }
  } while (std::next_permutation(paths.begin(), paths.end()));
  return b;
}
long long fruit(const Matrix &a) {
  int n = a.size();
  std::vector<std::set<int>> aa, bb;
  for (int rot : {0, 1}) {
    auto &plans = rot ? bb : aa;
    std::set<int> cells;
    auto visit = [&](auto &&self, int t, int y) -> void {
      if (y < 0 || y >= n) {
        return;
      }
      int id = rot ? y * n + t : t * n + y;
      cells.insert(id);
      if (t == n - 1) {
        if (y == n - 1) {
          plans.push_back(cells);
        }
      } else {
        for (int d = -1; d <= 1; ++d) {
          self(self, t + 1, y + d);
        }
      }
      cells.erase(id);
    };
    visit(visit, 0, n - 1);
  }
  long long best = 0;
  for (auto A : aa) {
    for (auto const &B : bb) {
      auto s = A;
      s.insert(B.begin(), B.end());
      for (int i = 0; i < n; ++i) {
        s.insert(i * n + i);
      }
      long long sum = 0;
      for (int p : s) {
        sum += a[p / n][p % n];
      }
      best = std::max(sum, best);
    }
  }
  return best;
}
int vshape(const Matrix &a) {
  int h = a.size(), w = a[0].size(), best = 0;
  constexpr int r[] = {1, 1, -1, -1}, c[] = {1, -1, -1, 1};
  auto test = [&](int y, int x) { return y >= 0 && x >= 0 && y < h && x < w; };
  for (int y = 0; y < h; ++y) {
    for (int x = 0; x < w; ++x) {
      if (a[y][x] != 1) {
        continue;
      }
      for (int d = 0; d < 4; ++d) {
        for (int turns = 0; turns <= std::min(h, w); ++turns) {
          int length = 1, yy = y, xx = x;
          for (int j = 0;; ++j) {
            int e = j < turns ? d : (d + 1) % 4;
            yy += r[e];
            xx += c[e];
            if (!test(yy, xx) || a[yy][xx] != (j % 2 ? 0 : 2)) {
              break;
            }
            ++length;
          }
          best = std::max(best, length);
        }
      }
    }
  }
  return best;
}
bool discount_ok(const Matrix &a, DiscountCut p) {
  int h = a.size(), w = a[0].size(), D = p.horizontal ? h : w;
  int at = p.boundary;
  if (at < 1 || at >= D) {
    return false;
  }
  std::array<std::set<int>, 2> pts;
  std::array<long long, 2> sums{};
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (p.discount == Cell{r, c}) {
        continue;
      }
      bool z = (p.horizontal ? r : c) >= at;
      pts[z].insert(r * w + c);
      sums[z] += a[r][c];
    }
  }
  if (sums[0] != sums[1] || pts[0].empty() || pts[1].empty()) {
    return false;
  }
  for (auto const &s : pts) {
    std::vector<int> q{*s.begin()};
    std::set<int> seen{q[0]};
    for (std::size_t i = 0; i < q.size(); ++i) {
      int p = q[i];
      for (auto j : s) {
        if (std::abs(j / w - p / w) + std::abs(j % w - p % w) == 1 && seen.insert(j).second) {
          q.push_back(j);
        }
      }
    }
    if (seen.size() != s.size()) {
      return false;
    }
  }
  return true;
}
int litter(const Bits &g, int cap) {
  int h = g.size(), w = g[0].size(), s = 0, full = 0;
  for (int i = 0; i < h * w; ++i) {
    if (g[i / w][i % w] == 'L') {
      full |= 1 << i;
    }
    if (g[i / w][i % w] == 'S') {
      s = i;
    }
  }
  using State = std::tuple<int, int, int>;
  std::set<State> layer{{s, 0, cap}}, seen = layer;
  for (int t = 0; !layer.empty(); ++t) {
    std::set<State> next;
    for (auto [v, m, e] : layer) {
      if (m == full) {
        return t;
      }
      if (!e) {
        continue;
      }
      for (int d = 0; d < 4; ++d) {
        int r = v / w + dy[d], c = v % w + dx[d];
        if (r < 0 || c < 0 || r >= h || c >= w || g[r][c] == 'X') {
          continue;
        }
        int u = r * w + c;
        State x{u, m | (full & (1 << u)), g[r][c] == 'R' ? cap : e - 1};
        if (seen.insert(x).second) {
          next.insert(x);
        }
      }
    }
    layer.swap(next);
  }
  return -1;
}
} // namespace
int main() {
  for (int z = 0; z < 350; ++z) {
    int h = 1 + rnd(3), w = 1 + rnd(3);
    Bits g(h, std::string(w, 'a'));
    for (auto &row : g) {
      for (auto &x : row) {
        x += rnd(3);
      }
    }
    std::vector<std::string> words, expected;
    std::set<std::string> seen;
    for (int k = 0; k < 12; ++k) {
      std::string s(1 + rnd(5), 'a');
      for (auto &x : s) {
        x += rnd(3);
      }
      words.push_back(s);
      if (seen.insert(s).second && spell(g, s)) {
        expected.push_back(s);
      }
    }
    ck(expected == board_dictionary_words(g, words));
  }
  for (int m = 0; m < 64; ++m) {
    Bits g(2, std::string(3, '.'));
    for (int i = 0; i < 6; ++i) {
      if (m >> i & 1) {
        g[i / 3][i % 3] = '#';
      }
    }
    for (int i = 0; i < 6; ++i) {
      for (int j = 0; j < 6; ++j) {
        if (g[i / 3][i % 3] == '.' && g[j / 3][j % 3] == '.') {
          Cell s{i / 3, i % 3}, e{j / 3, j % 3};
          ck(visit_every_floor_path(g, s, e) == static_cast<unsigned>(all_paths(g, s, e)));
        }
      }
    }
  }
  for (int t = 0; t < 550; ++t) {
    int h = 1 + rnd(4), w = 1 + rnd(4), s = rnd(h * w);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &x : row) {
        x = rnd(9) - 4;
      }
    }
    ThresholdFloodProfile p(a, {s / w, s % w});
    for (int x = -5; x <= 6; ++x) {
      ck(p.count_below(x) == flood(a, s, x));
    }
    ck(max_signed_path_product(a) == prod(a));
    for (auto &row : a) {
      for (auto &x : row) {
        x = rnd(4);
      }
    }
    if (t < 120) {
      auto d = distinct_neighbor_digit_columns(a);
      ck(d.changes == digit_plan(a));
      int misses = 0;
      for (int c = 0; c < w; ++c) {
        if (c) {
          ck(d.digits[c] != d.digits[c - 1]);
        }
        for (int r = 0; r < h; ++r) {
          misses += d.digits[c] != a[r][c];
        }
      }
      ck(misses == d.changes);
    }
    for (auto &row : a) {
      for (auto &x : row) {
        x = rnd(3);
      }
    }
    ck(clockwise_v_pattern(a) == vshape(a));
    for (auto &row : a) {
      for (auto &x : row) {
        x = 1 + rnd(8);
      }
    }
    bool possible = false;
    for (bool hor : {true, false}) {
      for (int c = 1; c < (hor ? h : w); ++c) {
        for (int i = -1; i < h * w; ++i) {
          DiscountCut cut{hor, c, {}};
          if (i >= 0) {
            cut.discount = Cell{i / w, i % w};
          }
          possible |= discount_ok(a, cut);
        }
      }
    }
    auto plan = balanced_cut_with_discount(a);
    ck(possible == plan.has_value());
    if (plan) {
      ck(discount_ok(a, *plan));
    }
    for (auto &row : a) {
      for (auto &x : row) {
        x = rnd(20) - 10;
      }
    }
    std::set<long long, std::greater<long long>> sums;
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        for (int k = 0; k <= std::min({r, c, h - 1 - r, w - 1 - c}); ++k) {
          long long sum = 0;
          for (int i = 0; i < h; ++i) {
            for (int j = 0; j < w; ++j) {
              if (std::abs(i - r) + std::abs(j - c) == k) {
                sum += a[i][j];
              }
            }
          }
          sums.insert(sum);
        }
      }
    }
    std::vector<std::int64_t> want;
    for (auto x : sums) {
      if (want.size() < 3) {
        want.push_back(x);
      }
    }
    ck(want == top_rhombus_borders(a));
  }
  for (int t = 0; t < 270; ++t) {
    int n = 1 + rnd(5);
    Matrix a(n, std::vector<std::int32_t>(n));
    for (auto &row : a) {
      for (auto &x : row) {
        x = rnd(12);
      }
    }
    ck(three_corner_fruit_tour(a) == fruit(a));
  }
  for (int t = 0; t < 550; ++t) {
    int h = 1 + rnd(3), w = 1 + rnd(3), c = rnd(5), s = rnd(h * w);
    Bits g(h, std::string(w, '.'));
    for (auto &row : g) {
      for (auto &x : row) {
        x = std::string("..XRL")[rnd(5)];
      }
    }
    g[s / w][s % w] = 'S';
    ck(recharge_litter_tour(g, c).value_or(-1) == litter(g, c));
  }
  std::cout << checks << " checks\n";
}
