#include "../daily/algorithm/OneWayPipeTilts.hpp"
#include "../daily/algorithm/FallingMazeShelter.hpp"
#include "../daily/algorithm/OrthogonalPegSolitaire.hpp"
#include "../daily/algorithm/DisjointCrossProduct.hpp"
#include "../daily/algorithm/DescendingTokenCollectors.hpp"
#include "../daily/algorithm/ThreeRectangleSumProduct.hpp"
#include "../daily/algorithm/ColorClusterGravityChains.hpp"
#include "../daily/algorithm/WeightedElbowPacking.hpp"
#include "../daily/algorithm/DistinctAlphabetWalk.hpp"
#include "../daily/algorithm/PriorityScentWalkers.hpp"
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
std::mt19937 gen(188835);
int rnd(int n) { return gen() % n; }
Bits bin(int h, int w, unsigned mask) {
  Bits a(h, std::string(w, '0'));
  for (int i = 0; i < h * w; ++i) {
    a[i / w][i % w] += mask >> i & 1u;
  }
  return a;
}
int pipe(const Bits &a) {
  int h = a.size(), w = a[0].size();
  if (w < 2 || a[0].substr(0, 2) != "00") {
    return 0;
  }
  auto f = [&](auto &&self, int r, int c, int pr, int pc) -> int {
    if (r == h - 1 && c == w - 1) {
      return 1;
    }
    int cnt = 0;
    for (auto [u, v] : {std::pair{0, 1}, std::pair{1, 0}, std::pair{1, 1}}) {
      if ((u == 0 && pc == c) || (v == 0 && pr == r)) {
        continue;
      }
      int y = r + u, x = c + v;
      if (y < h && x < w && a[y][x] == '0' && (!u || !v || (a[y][c] == '0' && a[r][x] == '0'))) {
        cnt += self(self, y, x, r, c);
      }
    }
    return cnt;
  };
  return f(f, 0, 1, 0, 0);
}
bool fall(Bits a, Cell s, Cell t) {
  int h = a.size(), w = a[0].size();
  if (a[s.r][s.c] == '1') {
    return false;
  }
  std::set<std::pair<int, int>> cur{{s.r, s.c}};
  for (int tick = 0; tick < h; ++tick) {
    if (cur.contains({t.r, t.c})) {
      return true;
    }
    std::set<std::pair<int, int>> next;
    for (auto [r, c] : cur) {
      for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
          if (std::max(std::abs(i - r), std::abs(j - c)) <= 1 && a[i][j] == '0') {
            next.insert({i, j});
          }
        }
      }
    }
    a.pop_back();
    a.insert(a.begin(), std::string(w, '0'));
    cur.clear();
    for (auto [r, c] : next) {
      if (a[r][c] == '0') {
        cur.insert({r, c});
      }
    }
  }
  return !cur.empty();
}
int peg(const Bits &init) {
  int h = init.size(), w = init[0].size();
  std::set<Bits> front{init};
  int answer = 999;
  while (!front.empty()) {
    std::set<Bits> next;
    for (auto a : front) {
      int cnt = 0;
      for (auto &row : a) {
        cnt += std::count(row.begin(), row.end(), 'o');
      }
      answer = std::min(answer, cnt);
      for (int i = 0; i < h * w; ++i) {
        if (a[i / w][i % w] == 'o') {
          for (int j = 0; j < h * w; ++j) {
            if (a[j / w][j % w] == '.' && ((std::abs(i / w - j / w) == 2 && i % w == j % w) ||
                                           (std::abs(i % w - j % w) == 2 && i / w == j / w))) {
              int m = (i + j) / 2;
              if (a[m / w][m % w] == 'o') {
                auto b = a;
                b[i / w][i % w] = b[m / w][m % w] = '.';
                b[j / w][j % w] = 'o';
                next.insert(b);
              }
            }
          }
        }
      }
    }
    front.swap(next);
  }
  return answer;
}
int crosses(const Bits &a) {
  int h = a.size(), w = a[0].size(), s = h * w, best = 0;
  std::vector<int> xs;
  for (int i = 0; i < s; ++i) {
    for (int k = 0; k <= 3; ++k) {
      int mask = 0;
      for (int j = 0; j < s; ++j) {
        if ((i / w == j / w || i % w == j % w) &&
            std::abs(i / w - j / w) + std::abs(i % w - j % w) <= k && a[j / w][j % w] == '1') {
          mask |= 1 << j;
        }
      }
      if (std::popcount(unsigned(mask)) == 4 * k + 1) {
        xs.push_back(mask);
      }
    }
  }
  for (int x : xs) {
    for (int y : xs) {
      if (!(x & y)) {
        best = std::max(best, std::popcount(unsigned(x)) * std::popcount(unsigned(y)));
      }
    }
  }
  return best;
}
int collect(Bits a, std::array<int, 3> cs, int lim) {
  int h = a.size(), w = a[0].size(), ans = 0;
  for (int t = 0; t < h; ++t) {
    std::set<std::pair<int, int>> take;
    for (int b : cs) {
      std::vector<std::tuple<int, int, int>> choices;
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
          if (a[r][c] == '1' && h - r + std::abs(c - b) <= lim) {
            choices.emplace_back(h - r + std::abs(c - b), c, r);
          }
        }
      }
      if (!choices.empty()) {
        auto [d, c, r] = *std::min_element(choices.begin(), choices.end());
        (void)d;
        take.emplace(r, c);
      }
    }
    for (auto [r, c] : take) {
      a[r][c] = '0';
    }
    ans += take.size();
    a.pop_back();
    a.insert(a.begin(), std::string(w, '0'));
  }
  return ans;
}
int thirds(const Bits &a) {
  int h = a.size(), w = a[0].size(), n = h * w, ans = -1;
  std::vector<std::pair<int, int>> rects;
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      for (int k = i; k < h; ++k) {
        for (int l = j; l < w; ++l) {
          int mask = 0, sum = 0;
          for (int r = i; r <= k; ++r) {
            for (int c = j; c <= l; ++c) {
              mask |= 1 << (r * w + c);
              sum += a[r][c] - '0';
            }
          }
          rects.emplace_back(mask, sum);
        }
      }
    }
  }
  for (auto [x, a1] : rects) {
    for (auto [y, a2] : rects) {
      if (!(x & y)) {
        for (auto [z, a3] : rects) {
          if ((x | y | z) == (1 << n) - 1 && !((x | y) & z)) {
            ans = std::max(ans, a1 * a2 * a3);
          }
        }
      }
    }
  }
  return ans;
}
std::pair<int, Bits> pop(Bits b, int k) {
  int h = b.size(), w = b[0].size(), n = h * w, rounds = 0;
  for (;;) {
    std::set<int> gone;
    for (int i = 0; i < n; ++i) {
      if (b[i / w][i % w] != '.') {
        std::set<int> reach{i};
        for (int t = 0; t < n; ++t) {
          auto old = reach;
          for (int j : old) {
            for (int u = 0; u < n; ++u) {
              if (std::abs(u / w - j / w) + std::abs(u % w - j % w) == 1 &&
                  b[u / w][u % w] == b[i / w][i % w]) {
                reach.insert(u);
              }
            }
          }
          if (old == reach) {
            break;
          }
        }
        if (int(reach.size()) >= k) {
          gone.insert(reach.begin(), reach.end());
        }
      }
    }
    if (gone.empty()) {
      return {rounds, b};
    }
    ++rounds;
    for (int v : gone) {
      b[v / w][v % w] = '.';
    }
    for (int t = 0; t < h; ++t) {
      for (int r = h - 1; r > 0; --r) {
        for (int c = 0; c < w; ++c) {
          if (b[r][c] == '.') {
            std::swap(b[r][c], b[r - 1][c]);
          }
        }
      }
    }
  }
}
int elbow(const Matrix &a) {
  int h = a.size(), w = a[0].size(), n = h * w;
  std::vector<std::pair<int, int>> pieces;
  for (int r = 0; r + 1 < h; ++r) {
    for (int c = 0; c + 1 < w; ++c) {
      std::array<int, 4> v{r * w + c, r * w + c + 1, (r + 1) * w + c, (r + 1) * w + c + 1};
      for (int leave = 0; leave < 4; ++leave) {
        int score = 0, mask = 0;
        for (int x = 0; x < 4; ++x) {
          if (x != leave) {
            score += (x == (leave ^ 3) ? 2 : 1) * a[v[x] / w][v[x] % w];
            mask |= 1 << v[x];
          }
        }
        pieces.emplace_back(mask, score);
      }
    }
  }
  std::vector<int> dp(1 << n, -99999);
  dp[0] = 0;
  for (int m = 0; m < 1 << n; ++m) {
    if (dp[m] != -99999) {
      for (auto [p, v] : pieces) {
        if (!(m & p)) {
          dp[m | p] = std::max(dp[m | p], dp[m] + v);
        }
      }
    }
  }
  return *std::max_element(dp.begin(), dp.end());
}
int alpha(const Bits &b, Cell s) {
  int h = b.size(), w = b[0].size(), best = 0;
  auto f = [&](auto &&self, int i, std::string path) -> void {
    char x = b[i / w][i % w];
    if (path.find(x) != std::string::npos) {
      return;
    }
    path += x;
    best = std::max(best, int(path.size()));
    for (int j = 0; j < h * w; ++j) {
      if (std::abs(i / w - j / w) + std::abs(i % w - j % w) == 1) {
        self(self, j, path);
      }
    }
  };
  f(f, s.r * w + s.c, "");
  return best;
}
int walkers(int h, int w, const std::vector<ScentWalker> &spec, int k, int cap) {
  int m = spec.size();
  std::vector<std::tuple<int, int, int, int>> live;
  using Mark = std::pair<int, int>;
  std::map<std::pair<int, int>, Mark> scent;
  for (int j = 0; j < m; ++j) {
    auto [p, d, o] = spec[j];
    (void)o;
    live.emplace_back(j, p.r, p.c, d);
    scent[{p.r, p.c}] = {j, k};
  }
  for (int t = 0;; ++t) {
    if (live.size() == 1) {
      return t;
    }
    if (t == cap) {
      return -1;
    }
    std::map<std::pair<int, int>, std::pair<int, int>> dest;
    for (auto [id, r, c, d] : live) {
      using T = std::tuple<int, int, int, int, int>;
      std::vector<T> options;
      for (int a = 0; a < h; ++a) {
        for (int b = 0; b < w; ++b) {
          if (std::abs(a - r) + std::abs(b - c) == 1) {
            auto key = std::pair{a, b};
            auto it = scent.find(key);
            if (it != scent.end() && it->second.first != id) {
              continue;
            }
            int dir = a < r ? 0 : b > c ? 1 : a > r ? 2 : 3;
            auto &p = spec[id].order[d];
            int ord = std::find(p.begin(), p.end(), dir) - p.begin();
            options.emplace_back(it != scent.end(), ord, a, b, dir);
          }
        }
      }
      if (!options.empty()) {
        auto [f, o, a, b, dir] = *std::min_element(options.begin(), options.end());
        (void)f;
        (void)o;
        r = a;
        c = b;
        d = dir;
      }
      auto key = std::pair{r, c};
      auto val = std::pair{id, d};
      if (!dest.contains(key) || val < dest[key]) {
        dest[key] = val;
      }
    }
    std::map<std::pair<int, int>, Mark> newmarks;
    for (auto [cell, v] : scent) {
      if (v.second > 1) {
        newmarks[cell] = {v.first, v.second - 1};
      }
    }
    scent.swap(newmarks);
    live.clear();
    for (auto [cell, z] : dest) {
      auto [id, d] = z;
      auto [r, c] = cell;
      scent[cell] = {id, k};
      live.emplace_back(id, r, c, d);
    }
  }
}
} // namespace
int main() {
  for (int t = 0; t < 800; ++t) {
    int h = 1 + rnd(5), w = 1 + rnd(5);
    auto a = bin(h, w, gen());
    ck(one_way_pipe_tilts(a) == unsigned(pipe(a)));
    Cell s{rnd(h), rnd(w)}, g{rnd(h), rnd(w)};
    ck(falling_maze_shelter(a, s, g) == fall(a, s, g));
  }
  for (int m = 0; m < 512; ++m) {
    auto b = bin(3, 3, m);
    for (auto &row : b) {
      for (auto &c : row) {
        c = c == '0' ? '.' : 'o';
      }
    }
    ck(orthogonal_peg_solitaire(b).first == peg(b));
  }
  for (int m = 0; m < 4096; ++m) {
    auto g = bin(3, 4, m);
    ck(disjoint_cross_product(g) == crosses(g));
  }
  for (int j = 0; j < 250; ++j) {
    int h = 1 + rnd(4), w = 3 + rnd(3), d = rnd(7);
    auto a = bin(h, w, gen());
    auto choose = descending_token_collectors(a, d);
    int best = -1;
    for (int mask = 0; mask < 1 << w; ++mask) {
      if (std::popcount(unsigned(mask)) == 3) {
        std::array<int, 3> c{};
        int k = 0;
        for (int i = 0; i < w; ++i) {
          if (mask >> i & 1) {
            c[k++] = i;
          }
        }
        best = std::max(best, collect(a, c, d));
      }
    }
    ck(choose.count == best && collect(a, choose.columns, d) == best);
  }
  for (int i = 0; i < 300; ++i) {
    int h = 1 + rnd(3), w = 1 + rnd(4);
    Bits a(h, std::string(w, '0'));
    for (auto &row : a) {
      for (char &x : row) {
        x += rnd(10);
      }
    }
    auto z = three_rectangle_sum_product(a);
    ck(z.value_or(-1) == thirds(a));
  }
  for (int i = 0; i < 420; ++i) {
    int h = 1 + rnd(5), w = 1 + rnd(4), k = 1 + rnd(5);
    Bits a(h, std::string(w, '.'));
    for (auto &row : a) {
      for (char &x : row) {
        x = ".ABC"[rnd(4)];
      }
    }
    ck(color_cluster_gravity_chains(a, k) == pop(a, k));
  }
  for (int i = 0; i < 480; ++i) {
    int h = 1 + rnd(3), w = 1 + rnd(4);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &x : row) {
        x = rnd(19) - 9;
      }
    }
    ck(weighted_elbow_packing(a) == elbow(a));
    Bits b(h, std::string(w, 'A'));
    for (auto &row : b) {
      for (char &x : row) {
        x += rnd(8);
      }
    }
    Cell s{rnd(h), rnd(w)};
    ck(distinct_alphabet_walk(b, s) == alpha(b, s));
  }
  for (int i = 0; i < 750; ++i) {
    int h = 2 + rnd(3), w = 2 + rnd(3), n = h * w, m = 1 + rnd(n), k = 1 + rnd(4), t = rnd(20);
    std::vector<int> cells(n);
    std::iota(cells.begin(), cells.end(), 0);
    std::shuffle(cells.begin(), cells.end(), gen);
    std::vector<ScentWalker> a(m);
    for (int j = 0; j < m; ++j) {
      a[j].cell = {cells[j] / w, cells[j] % w};
      a[j].facing = rnd(4);
      for (auto &row : a[j].order) {
        row = {0, 1, 2, 3};
        std::shuffle(row.begin(), row.end(), gen);
      }
    }
    ck(priority_scent_walkers(h, w, a, k, t) == walkers(h, w, a, k, t));
  }
  std::cout << checks << " independent checks\n";
}
