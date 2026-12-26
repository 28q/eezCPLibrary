#include "../daily/algorithm/StackedFiveMaze.hpp"
#include "../daily/algorithm/FiveDistrictBalance.hpp"
#include "../daily/algorithm/RotatingSandStencil.hpp"
#include "../daily/algorithm/NearestFareTaxi.hpp"
#include "../daily/algorithm/PreferenceClassSeating.hpp"
#include "../daily/algorithm/ChooseBroadcastSites.hpp"
#include "../daily/algorithm/SingleWallOpeningSizes.hpp"
#include "../daily/algorithm/StockedSquareCover.hpp"
#include "../daily/algorithm/TimedBulbGarden.hpp"
#include "../daily/algorithm/ScentedIceMaze.hpp"
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int checks = 0;
void check(bool b) {
  ++checks;
  if (!b) {
    throw std::runtime_error("check " + std::to_string(checks));
  }
}
std::mt19937 gen(51493);
int rnd(int n) { return gen() % n; }
const int dy[] = {-1, 0, 1, 0}, dx[] = {0, 1, 0, -1};
std::array<long long, 5> districts(const Matrix &a, int r, int c, int l, int b) {
  int n = a.size();
  std::set<std::pair<int, int>> edge;
  for (int i = 0; i <= l; ++i) {
    edge.emplace(r + i, c - i);
    edge.emplace(r + b + i, c + b - i);
  }
  for (int i = 0; i <= b; ++i) {
    edge.emplace(r + i, c + i);
    edge.emplace(r + l + i, c - l + i);
  }
  std::array<long long, 5> res{};
  for (int y = 0; y < n; ++y) {
    int low = n, high = -1;
    for (auto [u, v] : edge) {
      if (u == y) {
        low = std::min(low, v);
        high = std::max(high, v);
      }
    }
    for (int x = 0; x < n; ++x) {
      int k;
      if (x >= low && x <= high) {
        k = 4;
      } else if (y < r + l && x <= c) {
        k = 0;
      } else if (y <= r + b && x > c) {
        k = 1;
      } else if (y >= r + l && x < c - l + b) {
        k = 2;
      } else {
        k = 3;
      }
      res[k] += a[y][x];
    }
  }
  return res;
}
StencilSand sand_ref(const Matrix &a) {
  int n = a.size(), mid = n / 2;
  StencilSand out;
  for (auto row : a) {
    out.sand.emplace_back(row.begin(), row.end());
  }
  std::vector<Cell> path;
  for (int s = 1; s <= mid; ++s) {
    int y = mid - s + 1, x = mid - s;
    for (; y < mid + s; ++y) {
      path.push_back({y, x});
    }
    for (; x < mid + s; ++x) {
      path.push_back({y, x});
    }
    for (; y > mid - s; --y) {
      path.push_back({y, x});
    }
    for (; x >= mid - s; --x) {
      path.push_back({y, x});
    }
  }
  Cell last{mid, mid};
  for (auto at : path) {
    int d = -1;
    for (int i = 0; i < 4; ++i) {
      if (Cell{last.r + dy[i], last.c + dx[i]} == at) {
        d = i;
      }
    }
    std::array<std::array<int, 3>, 9> base{{{-1, 1, 1},
                                            {1, 1, 1},
                                            {-1, 0, 7},
                                            {1, 0, 7},
                                            {-2, 0, 2},
                                            {2, 0, 2},
                                            {-1, -1, 10},
                                            {1, -1, 10},
                                            {0, -2, 5}}};
    auto init = out.sand[at.r][at.c];
    out.sand[at.r][at.c] = 0;
    auto rest = init;
    auto give = [&](int y, int x, long long v) {
      for (int i = 0; i < (d + 1) % 4; ++i) {
        int old = y;
        y = x;
        x = -old;
      }
      y += at.r;
      x += at.c;
      if (y >= 0 && y < n && x >= 0 && x < n) {
        out.sand[y][x] += v;
      } else {
        out.lost += v;
      }
    };
    for (auto [y, x, p] : base) {
      auto v = init * p / 100;
      give(y, x, v);
      rest -= v;
    }
    give(0, -1, rest);
    last = at;
  }
  return out;
}
std::optional<TaxiDelivery> taxi(const Bits &g, Cell at, int fuel,
                                 const std::vector<std::pair<Cell, Cell>> &trips) {
  int h = g.size(), w = g[0].size(), n = h * w, inf = 30000;
  std::vector<std::vector<int>> d(n, std::vector<int>(n, inf));
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      if (g[i / w][i % w] == '0' && g[j / w][j % w] == '0') {
        int dist = std::abs(i / w - j / w) + std::abs(i % w - j % w);
        if (dist <= 1) {
          d[i][j] = dist;
        }
      }
    }
  }
  for (int k = 0; k < n; ++k) {
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);
      }
    }
  }
  TaxiDelivery out{fuel, {}};
  std::set<int> todo;
  for (int i = 0; i < (int)trips.size(); ++i) {
    todo.insert(i);
  }
  while (!todo.empty()) {
    std::vector<std::pair<std::tuple<int, int, int>, int>> keys;
    for (int i : todo) {
      auto p = trips[i].first;
      keys.push_back({{d[at.r * w + at.c][p.r * w + p.c], p.r, p.c}, i});
    }
    std::sort(keys.begin(), keys.end());
    auto [z, i] = keys[0];
    auto [s, t] = trips[i];
    int pickup = std::get<0>(z), ride = d[s.r * w + s.c][t.r * w + t.c];
    if (pickup >= inf || ride >= inf || out.fuel < pickup + ride) {
      return std::nullopt;
    }
    out.fuel = out.fuel - pickup - ride + 2 * ride;
    out.order.push_back(i);
    at = t;
    todo.erase(i);
  }
  return out;
}
int activation(const Matrix &a, const std::vector<Cell> &src) {
  int h = a.size(), w = a[0].size();
  std::set<std::pair<int, int>> lit;
  for (auto p : src) {
    lit.emplace(p.r, p.c);
  }
  for (int t = 0;; ++t) {
    bool ready = true;
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        if (a[r][c] == 0 && !lit.contains({r, c})) {
          ready = false;
        }
      }
    }
    if (ready) {
      return t;
    }
    auto next = lit;
    for (auto [r, c] : lit) {
      for (int d = 0; d < 4; ++d) {
        int y = r + dy[d], x = c + dx[d];
        if (y >= 0 && y < h && x >= 0 && x < w && a[y][x] != 1) {
          next.emplace(y, x);
        }
      }
    }
    if (next == lit) {
      return -1;
    }
    lit.swap(next);
  }
}
int stocked(const Bits &g, std::array<int, 5> supply) {
  int h = g.size(), w = g[0].size(), mask = 0;
  std::vector<std::pair<int, int>> shapes;
  for (int i = 0; i < h * w; ++i) {
    if (g[i / w][i % w] == '1') {
      mask |= 1 << i;
    }
  }
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      for (int k = 1; k <= 5 && r + k <= h && c + k <= w; ++k) {
        int m = 0;
        for (int i = 0; i < k; ++i) {
          for (int j = 0; j < k; ++j) {
            m |= 1 << ((r + i) * w + c + j);
          }
        }
        if ((m & mask) == m) {
          shapes.push_back({m, k});
        }
      }
    }
  }
  auto solve = [&](auto &&self, int left) -> int {
    if (!left) {
      return 0;
    }
    int bit = 1 << (std::bit_width(static_cast<unsigned>(left)) - 1);
    int v = 99;
    for (auto [m, k] : shapes) {
      if ((m & bit) && (left & m) == m && supply[k - 1]) {
        --supply[k - 1];
        v = std::min(v, 1 + self(self, left ^ m));
        ++supply[k - 1];
      }
    }
    return v;
  };
  return solve(solve, mask);
}
std::optional<int> dream(const Matrix &a) {
  int h = a.size(), w = a[0].size(), n = h * w, inf = 10000;
  std::vector<int> d(2 * n, inf);
  using E = std::pair<int, int>;
  std::priority_queue<E, std::vector<E>, std::greater<E>> pq;
  d[0] = 0;
  pq.emplace(0, 0);
  while (!pq.empty()) {
    auto [cost, s] = pq.top();
    pq.pop();
    if (d[s] != cost) {
      continue;
    }
    if (s / 2 == n - 1) {
      return cost;
    }
    for (int k = 0; k < 4; ++k) {
      int r = s / 2 / w, c = s / 2 % w, smell = s % 2, move = 0;
      do {
        int y = r + dy[k], x = c + dx[k];
        if (y < 0 || x < 0 || y >= h || x >= w || !a[y][x] || (a[y][x] == 3 && !smell)) {
          break;
        }
        r = y;
        c = x;
        ++move;
        if (a[r][c] == 2) {
          smell = 1;
        }
        if (a[r][c] == 4) {
          smell = 0;
        }
      } while (a[r][c] == 4);
      if (move) {
        int u = 2 * (r * w + c) + smell;
        if (cost + move < d[u]) {
          d[u] = cost + move;
          pq.emplace(d[u], u);
        }
      }
    }
  }
  return std::nullopt;
}
int layout_distance(const std::vector<Bits> &g, FiveMazeLayout p) {
  std::set<std::array<int, 3>> free;
  for (int z = 0; z < 5; ++z) {
    for (int i = 0; i < 5; ++i) {
      for (int j = 0; j < 5; ++j) {
        if (g[p.layers[z]][i][j] == '1') {
          int r = i, c = j;
          for (int k = 0; k < p.turns[z]; ++k) {
            int v = r;
            r = c;
            c = 4 - v;
          }
          free.insert({z, r, c});
        }
      }
    }
  }
  if (!free.contains({0, 0, 0})) {
    return -1;
  }
  std::set<std::array<int, 3>> vis{{0, 0, 0}}, layer = vis;
  for (int d = 0; !layer.empty(); ++d) {
    std::set<std::array<int, 3>> next;
    for (auto at : layer) {
      if (at == std::array{4, 4, 4}) {
        return d;
      }
      for (int k = 0; k < 3; ++k) {
        for (int s : {-1, 1}) {
          auto t = at;
          t[k] += s;
          if (free.contains(t) && vis.insert(t).second) {
            next.insert(t);
          }
        }
      }
    }
    layer.swap(next);
  }
  return -1;
}
} // namespace
int main() {
  for (int t = 0; t < 220; ++t) {
    int n = 3 + rnd(5);
    Matrix a(n, std::vector<std::int32_t>(n));
    for (auto &row : a) {
      for (auto &x : row) {
        x = rnd(40);
      }
    }
    auto found = five_district_balance(a);
    long long best = 100000000;
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        for (int u = 1; u <= j; ++u) {
          for (int v = 1; j + v < n && i + u + v < n; ++v) {
            auto sums = districts(a, i, j, u, v);
            auto b = std::minmax_element(sums.begin(), sums.end());
            best = std::min(best, *b.second - *b.first);
          }
        }
      }
    }
    check(found.gap == best);
    auto b = districts(a, found.top.r, found.top.c, found.d1, found.d2);
    for (int i = 0; i < 5; ++i) {
      check(b[i] == found.sum[i]);
    }
  }
  for (int t = 0; t < 380; ++t) {
    int n = 1 + 2 * rnd(4);
    Matrix a(n, std::vector<std::int32_t>(n));
    for (auto &row : a) {
      for (auto &x : row) {
        x = rnd(1000);
      }
    }
    auto aa = rotating_sand_stencil(a), bb = sand_ref(a);
    check(aa.sand == bb.sand && aa.lost == bb.lost);
  }
  for (int t = 0; t < 380; ++t) {
    int h = 1 + rnd(4), w = 1 + rnd(4), n = h * w;
    Bits g(h, std::string(w, '0'));
    std::vector<int> floor;
    for (int i = 0; i < n; ++i) {
      if (rnd(3) == 0 && i != 0) {
        g[i / w][i % w] = '1';
      } else {
        floor.push_back(i);
      }
    }
    std::shuffle(floor.begin(), floor.end(), gen);
    int p = rnd(floor.size() + 1), f = rnd(22), s = floor[rnd(floor.size())];
    std::vector<std::pair<Cell, Cell>> trips;
    for (int i = 0; i < p; ++i) {
      int a = floor[i], b = floor[rnd(floor.size())];
      trips.push_back({{a / w, a % w}, {b / w, b % w}});
    }
    auto z = nearest_fare_taxi(g, {s / w, s % w}, f, trips), b = taxi(g, {s / w, s % w}, f, trips);
    check(z.has_value() == b.has_value());
    if (z) {
      check(z->order == b->order && z->fuel == b->fuel);
    }
    auto oo = single_wall_opening_sizes(g);
    for (int v = 0; v < n; ++v) {
      if (g[v / w][v % w] == '0') {
        check(oo[v / w][v % w] == 0);
        continue;
      }
      std::set<int> seen{v};
      for (;;) {
        auto next = seen;
        for (int a : seen) {
          for (int z = 0; z < n; ++z) {
            if (g[z / w][z % w] == '0' && std::abs(a / w - z / w) + std::abs(a % w - z % w) == 1) {
              next.insert(z);
            }
          }
        }
        if (next == seen) {
          break;
        }
        seen.swap(next);
      }
      check(oo[v / w][v % w] == static_cast<int>(seen.size()));
    }
    std::array<int, 5> stock;
    for (auto &v : stock) {
      v = rnd(4);
    }
    auto ss = stocked_square_cover(g, stock);
    int exact = stocked(g, stock);
    check((ss ? int(ss->size()) : 99) == exact);
    if (ss) {
      auto target = g;
      for (auto [at, k] : *ss) {
        check(--stock[k - 1] >= 0);
        for (int y = 0; y < k; ++y) {
          for (int x = 0; x < k; ++x) {
            check(target[at.r + y][at.c + x] == '1');
            target[at.r + y][at.c + x] = '0';
          }
        }
      }
      for (auto row : target) {
        check(row.find('1') == std::string::npos);
      }
    }
  }
  for (int t = 0; t < 300; ++t) {
    int n = 1 + rnd(4), N = n * n;
    std::vector<int> order(N);
    std::iota(order.begin(), order.end(), 0);
    std::shuffle(order.begin(), order.end(), gen);
    std::vector<std::vector<int>> liked(N);
    for (int i = 0; i < N; ++i) {
      auto vals = order;
      std::shuffle(vals.begin(), vals.end(), gen);
      vals.resize(rnd(std::min(4, N) + 1));
      liked[i] = vals;
    }
    auto z = preference_class_seating(n, order, liked);
    Matrix board(n, std::vector<std::int32_t>(n, -1));
    auto count = [&](int who, int p) {
      int friends = 0, free = 0;
      for (int q = 0; q < N; ++q) {
        if (std::abs(q / n - p / n) + std::abs(q % n - p % n) == 1) {
          int u = board[q / n][q % n];
          free += u < 0;
          friends += std::find(liked[who].begin(), liked[who].end(), u) != liked[who].end();
        }
      }
      return std::pair{friends, free};
    };
    for (int who : order) {
      std::vector<std::pair<std::pair<int, int>, int>> ranks;
      for (int i = 0; i < N; ++i) {
        if (board[i / n][i % n] < 0) {
          ranks.push_back({count(who, i), -i});
        }
      }
      int p = -std::max_element(ranks.begin(), ranks.end())->second;
      board[p / n][p % n] = who;
    }
    check(board == z.seats);
    int score = 0;
    for (int i = 0; i < N; ++i) {
      int a = count(board[i / n][i % n], i).first, val = 1;
      for (int k = 1; k < a; ++k) {
        val *= 10;
      }
      score += a ? val : 0;
    }
    check(score == z.score);
  }
  for (int t = 0; t < 450; ++t) {
    int h = 1 + rnd(4), w = 1 + rnd(4);
    Matrix a(h, std::vector<std::int32_t>(w));
    std::vector<Cell> sites;
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        int v = rnd(4);
        a[r][c] = v == 2 && sites.size() < 7 ? 2 : v == 1 ? 1 : 0;
        if (a[r][c] == 2) {
          sites.push_back({r, c});
        }
      }
    }
    int m = rnd(sites.size() + 1), best = 100;
    for (unsigned b = 0; b < (1u << sites.size()); ++b) {
      if (std::popcount(b) != m) {
        continue;
      }
      std::vector<Cell> cand;
      for (int j = 0; j < (int)sites.size(); ++j) {
        if (b >> j & 1) {
          cand.push_back(sites[j]);
        }
      }
      int v = activation(a, cand);
      if (v >= 0) {
        best = std::min(best, v);
      }
    }
    auto x = choose_broadcast_sites(a, m);
    check((x ? x->time : 100) == best);
    if (x) {
      check((int)x->active.size() == m && activation(a, x->active) == x->time);
    }
  }
  for (int m = 0; m < 64; ++m) {
    int h = 2, w = 3;
    Bits g(h, std::string(w, '0'));
    std::vector<int> deadline(h * w, -1);
    for (int i = 0; i < h * w; ++i) {
      if (m >> i & 1) {
        g[i / w][i % w] = '1';
        deadline[i] = 3;
      }
    }
    for (int t = 1; t <= 14; ++t) {
      if (t > 1 && !(t % 2)) {
        for (auto &v : deadline) {
          if (v < 0) {
            v = t + 3;
          }
        }
      } else if (t > 1) {
        auto a = deadline;
        for (int i = 0; i < h * w; ++i) {
          if (a[i] == t) {
            for (int j = 0; j < h * w; ++j) {
              if (std::abs(i / w - j / w) + std::abs(i % w - j % w) <= 1) {
                deadline[j] = -1;
              }
            }
          }
        }
      }
      auto b = timed_bulb_garden(g, t);
      for (int i = 0; i < h * w; ++i) {
        check((b[i / w][i % w] == '1') == (deadline[i] >= 0));
      }
    }
  }
  for (int t = 0; t < 600; ++t) {
    int h = 1 + rnd(5), w = 1 + rnd(5);
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &x : row) {
        x = rnd(5);
      }
    }
    a[0][0] = 1;
    a.back().back() = 1;
    check(scented_ice_maze(a) == dream(a));
  }
  for (int t = 0; t < 20; ++t) {
    std::vector<Bits> layers(5, Bits(5, std::string(5, '1')));
    for (auto &g : layers) {
      for (auto &row : g) {
        for (auto &x : row) {
          if (rnd(9) == 0) {
            x = '0';
          }
        }
      }
    }
    auto a = stacked_five_maze(layers);
    check(a.has_value());
    check(a->distance >= 12 && a->distance == layout_distance(layers, *a));
  }
  std::vector<Bits> symmetric(5, Bits(5, std::string(5, '0')));
  check(!stacked_five_maze(symmetric));
  std::cout << checks << " checks\n";
}
