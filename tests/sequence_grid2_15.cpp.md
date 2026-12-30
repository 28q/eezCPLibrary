---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ChooseBroadcastSites.hpp
    title: "\u5019\u88DC\u304B\u3089 M \u59CB\u70B9\u3092\u9078\u3076\u591A\u59CB\u70B9\
      \u5230\u9054\u6642\u523B\u6700\u5927\u5024\u306E\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/FiveDistrictBalance.hpp
    title: "\u659C\u3081\u5E73\u884C\u56DB\u8FBA\u5F62\u3068\u5916\u50744\u533A\u753B\
      \u3078\u306E\u91CD\u307F\u683C\u5B50\u5206\u5272\u306E\u6700\u5927\u6700\u5C0F\
      \u5DEE\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/NearestFareTaxi.hpp
    title: "\u6700\u5BC4\u308A\u59CB\u70B9\u3092\u9078\u3076\u6307\u5B9A\u70B9\u5BFE\
      \u8A2A\u554F\u306E\u6B8B\u91CF\u5236\u7D04\u4ED8\u304D\u30B7\u30DF\u30E5\u30EC\
      \u30FC\u30B7\u30E7\u30F3"
  - icon: ':warning:'
    path: daily/algorithm/PreferenceClassSeating.hpp
    title: "\u96A3\u63A5\u6307\u5B9A\u8981\u7D20\u6570\u30FB\u7A7A\u304D\u8FD1\u508D\
      \u6570\u30FB\u5EA7\u6A19\u9806\u3067\u6C7A\u3081\u308B\u9010\u6B21\u683C\u5B50\
      \u914D\u7F6E"
  - icon: ':warning:'
    path: daily/algorithm/RotatingSandStencil.hpp
    title: "\u87BA\u65CB\u79FB\u52D5\u306B\u6CBF\u3046\u56DE\u8EE2\u4ED8\u304D\u5C40\
      \u6240\u6574\u6570\u5206\u914D\u306E\u76E4\u5916\u7DCF\u548C"
  - icon: ':warning:'
    path: daily/algorithm/ScentedIceMaze.hpp
    title: "\u72B6\u614B\u30D3\u30C3\u30C8\u306E\u4ED8\u4E0E\u30FB\u89E3\u9664\u30FB\
      \u9032\u5165\u6761\u4EF6\u3068\u65B9\u5411\u5236\u7D04\u4ED8\u304D\u683C\u5B50\
      \u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/SingleWallOpeningSizes.hpp
    title: "\u5404\u58C1\u30BB\u30EB\u3092\u72EC\u7ACB\u306B\u901A\u904E\u53EF\u80FD\
      \u306B\u3057\u305F\u5F8C\u306E\u56DB\u9023\u7D50\u6210\u5206\u30B5\u30A4\u30BA"
  - icon: ':warning:'
    path: daily/algorithm/StackedFiveMaze.hpp
    title: "5\u5C64\u3092\u4E26\u3079\u66FF\u3048\u30FB\u56DE\u8EE2\u3057\u3066\u7ACB\
      \u65B9\u8FF7\u8DEF\u306E\u5BFE\u89D2\u9593\u8DDD\u96E2\u3092\u6700\u5C0F\u5316\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StockedSquareCover.hpp
    title: "\u500B\u6570\u4E0A\u9650\u4ED8\u304D\u6B63\u65B9\u5F62\u306B\u3088\u308B\
      \u4E8C\u50241\u30BB\u30EB\u306E\u975E\u91CD\u8907\u5B8C\u5168\u88AB\u8986\u306E\
      \u6700\u5C11\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/TimedBulbGarden.hpp
    title: "\u5468\u671F\u7684\u5168\u88DC\u5B8C\u3068\u904E\u53BB\u8FFD\u52A0\u30BB\
      \u30EB\u306E\u5341\u5B57\u8FD1\u508D\u524A\u9664\u306B\u3088\u308B\u4E8C\u5024\
      \u76E4\u306E\u9577\u6642\u9593\u66F4\u65B0"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/StackedFiveMaze.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/StackedFiveMaze.hpp\"\n#include \"../daily/algorithm/FiveDistrictBalance.hpp\"\
    \n#include \"../daily/algorithm/RotatingSandStencil.hpp\"\n#include \"../daily/algorithm/NearestFareTaxi.hpp\"\
    \n#include \"../daily/algorithm/PreferenceClassSeating.hpp\"\n#include \"../daily/algorithm/ChooseBroadcastSites.hpp\"\
    \n#include \"../daily/algorithm/SingleWallOpeningSizes.hpp\"\n#include \"../daily/algorithm/StockedSquareCover.hpp\"\
    \n#include \"../daily/algorithm/TimedBulbGarden.hpp\"\n#include \"../daily/algorithm/ScentedIceMaze.hpp\"\
    \n#include <iostream>\n#include <numeric>\n#include <random>\n#include <set>\n\
    using namespace eez::daily::board;\nnamespace {\nint checks = 0;\nvoid check(bool\
    \ b) {\n  ++checks;\n  if (!b) {\n    throw std::runtime_error(\"check \" + std::to_string(checks));\n\
    \  }\n}\nstd::mt19937 gen(51493);\nint rnd(int n) { return gen() % n; }\nconst\
    \ int dy[] = {-1, 0, 1, 0}, dx[] = {0, 1, 0, -1};\nstd::array<long long, 5> districts(const\
    \ Matrix &a, int r, int c, int l, int b) {\n  int n = a.size();\n  std::set<std::pair<int,\
    \ int>> edge;\n  for (int i = 0; i <= l; ++i) {\n    edge.emplace(r + i, c - i);\n\
    \    edge.emplace(r + b + i, c + b - i);\n  }\n  for (int i = 0; i <= b; ++i)\
    \ {\n    edge.emplace(r + i, c + i);\n    edge.emplace(r + l + i, c - l + i);\n\
    \  }\n  std::array<long long, 5> res{};\n  for (int y = 0; y < n; ++y) {\n   \
    \ int low = n, high = -1;\n    for (auto [u, v] : edge) {\n      if (u == y) {\n\
    \        low = std::min(low, v);\n        high = std::max(high, v);\n      }\n\
    \    }\n    for (int x = 0; x < n; ++x) {\n      int k;\n      if (x >= low &&\
    \ x <= high) {\n        k = 4;\n      } else if (y < r + l && x <= c) {\n    \
    \    k = 0;\n      } else if (y <= r + b && x > c) {\n        k = 1;\n      }\
    \ else if (y >= r + l && x < c - l + b) {\n        k = 2;\n      } else {\n  \
    \      k = 3;\n      }\n      res[k] += a[y][x];\n    }\n  }\n  return res;\n\
    }\nStencilSand sand_ref(const Matrix &a) {\n  int n = a.size(), mid = n / 2;\n\
    \  StencilSand out;\n  for (auto row : a) {\n    out.sand.emplace_back(row.begin(),\
    \ row.end());\n  }\n  std::vector<Cell> path;\n  for (int s = 1; s <= mid; ++s)\
    \ {\n    int y = mid - s + 1, x = mid - s;\n    for (; y < mid + s; ++y) {\n \
    \     path.push_back({y, x});\n    }\n    for (; x < mid + s; ++x) {\n      path.push_back({y,\
    \ x});\n    }\n    for (; y > mid - s; --y) {\n      path.push_back({y, x});\n\
    \    }\n    for (; x >= mid - s; --x) {\n      path.push_back({y, x});\n    }\n\
    \  }\n  Cell last{mid, mid};\n  for (auto at : path) {\n    int d = -1;\n    for\
    \ (int i = 0; i < 4; ++i) {\n      if (Cell{last.r + dy[i], last.c + dx[i]} ==\
    \ at) {\n        d = i;\n      }\n    }\n    std::array<std::array<int, 3>, 9>\
    \ base{{{-1, 1, 1},\n                                            {1, 1, 1},\n\
    \                                            {-1, 0, 7},\n                   \
    \                         {1, 0, 7},\n                                       \
    \     {-2, 0, 2},\n                                            {2, 0, 2},\n  \
    \                                          {-1, -1, 10},\n                   \
    \                         {1, -1, 10},\n                                     \
    \       {0, -2, 5}}};\n    auto init = out.sand[at.r][at.c];\n    out.sand[at.r][at.c]\
    \ = 0;\n    auto rest = init;\n    auto give = [&](int y, int x, long long v)\
    \ {\n      for (int i = 0; i < (d + 1) % 4; ++i) {\n        int old = y;\n   \
    \     y = x;\n        x = -old;\n      }\n      y += at.r;\n      x += at.c;\n\
    \      if (y >= 0 && y < n && x >= 0 && x < n) {\n        out.sand[y][x] += v;\n\
    \      } else {\n        out.lost += v;\n      }\n    };\n    for (auto [y, x,\
    \ p] : base) {\n      auto v = init * p / 100;\n      give(y, x, v);\n      rest\
    \ -= v;\n    }\n    give(0, -1, rest);\n    last = at;\n  }\n  return out;\n}\n\
    std::optional<TaxiDelivery> taxi(const Bits &g, Cell at, int fuel,\n         \
    \                        const std::vector<std::pair<Cell, Cell>> &trips) {\n\
    \  int h = g.size(), w = g[0].size(), n = h * w, inf = 30000;\n  std::vector<std::vector<int>>\
    \ d(n, std::vector<int>(n, inf));\n  for (int i = 0; i < n; ++i) {\n    for (int\
    \ j = 0; j < n; ++j) {\n      if (g[i / w][i % w] == '0' && g[j / w][j % w] ==\
    \ '0') {\n        int dist = std::abs(i / w - j / w) + std::abs(i % w - j % w);\n\
    \        if (dist <= 1) {\n          d[i][j] = dist;\n        }\n      }\n   \
    \ }\n  }\n  for (int k = 0; k < n; ++k) {\n    for (int i = 0; i < n; ++i) {\n\
    \      for (int j = 0; j < n; ++j) {\n        d[i][j] = std::min(d[i][j], d[i][k]\
    \ + d[k][j]);\n      }\n    }\n  }\n  TaxiDelivery out{fuel, {}};\n  std::set<int>\
    \ todo;\n  for (int i = 0; i < (int)trips.size(); ++i) {\n    todo.insert(i);\n\
    \  }\n  while (!todo.empty()) {\n    std::vector<std::pair<std::tuple<int, int,\
    \ int>, int>> keys;\n    for (int i : todo) {\n      auto p = trips[i].first;\n\
    \      keys.push_back({{d[at.r * w + at.c][p.r * w + p.c], p.r, p.c}, i});\n \
    \   }\n    std::sort(keys.begin(), keys.end());\n    auto [z, i] = keys[0];\n\
    \    auto [s, t] = trips[i];\n    int pickup = std::get<0>(z), ride = d[s.r *\
    \ w + s.c][t.r * w + t.c];\n    if (pickup >= inf || ride >= inf || out.fuel <\
    \ pickup + ride) {\n      return std::nullopt;\n    }\n    out.fuel = out.fuel\
    \ - pickup - ride + 2 * ride;\n    out.order.push_back(i);\n    at = t;\n    todo.erase(i);\n\
    \  }\n  return out;\n}\nint activation(const Matrix &a, const std::vector<Cell>\
    \ &src) {\n  int h = a.size(), w = a[0].size();\n  std::set<std::pair<int, int>>\
    \ lit;\n  for (auto p : src) {\n    lit.emplace(p.r, p.c);\n  }\n  for (int t\
    \ = 0;; ++t) {\n    bool ready = true;\n    for (int r = 0; r < h; ++r) {\n  \
    \    for (int c = 0; c < w; ++c) {\n        if (a[r][c] == 0 && !lit.contains({r,\
    \ c})) {\n          ready = false;\n        }\n      }\n    }\n    if (ready)\
    \ {\n      return t;\n    }\n    auto next = lit;\n    for (auto [r, c] : lit)\
    \ {\n      for (int d = 0; d < 4; ++d) {\n        int y = r + dy[d], x = c + dx[d];\n\
    \        if (y >= 0 && y < h && x >= 0 && x < w && a[y][x] != 1) {\n         \
    \ next.emplace(y, x);\n        }\n      }\n    }\n    if (next == lit) {\n   \
    \   return -1;\n    }\n    lit.swap(next);\n  }\n}\nint stocked(const Bits &g,\
    \ std::array<int, 5> supply) {\n  int h = g.size(), w = g[0].size(), mask = 0;\n\
    \  std::vector<std::pair<int, int>> shapes;\n  for (int i = 0; i < h * w; ++i)\
    \ {\n    if (g[i / w][i % w] == '1') {\n      mask |= 1 << i;\n    }\n  }\n  for\
    \ (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      for (int\
    \ k = 1; k <= 5 && r + k <= h && c + k <= w; ++k) {\n        int m = 0;\n    \
    \    for (int i = 0; i < k; ++i) {\n          for (int j = 0; j < k; ++j) {\n\
    \            m |= 1 << ((r + i) * w + c + j);\n          }\n        }\n      \
    \  if ((m & mask) == m) {\n          shapes.push_back({m, k});\n        }\n  \
    \    }\n    }\n  }\n  auto solve = [&](auto &&self, int left) -> int {\n    if\
    \ (!left) {\n      return 0;\n    }\n    int bit = 1 << (std::bit_width(static_cast<unsigned>(left))\
    \ - 1);\n    int v = 99;\n    for (auto [m, k] : shapes) {\n      if ((m & bit)\
    \ && (left & m) == m && supply[k - 1]) {\n        --supply[k - 1];\n        v\
    \ = std::min(v, 1 + self(self, left ^ m));\n        ++supply[k - 1];\n      }\n\
    \    }\n    return v;\n  };\n  return solve(solve, mask);\n}\nstd::optional<int>\
    \ dream(const Matrix &a) {\n  int h = a.size(), w = a[0].size(), n = h * w, inf\
    \ = 10000;\n  std::vector<int> d(2 * n, inf);\n  using E = std::pair<int, int>;\n\
    \  std::priority_queue<E, std::vector<E>, std::greater<E>> pq;\n  d[0] = 0;\n\
    \  pq.emplace(0, 0);\n  while (!pq.empty()) {\n    auto [cost, s] = pq.top();\n\
    \    pq.pop();\n    if (d[s] != cost) {\n      continue;\n    }\n    if (s / 2\
    \ == n - 1) {\n      return cost;\n    }\n    for (int k = 0; k < 4; ++k) {\n\
    \      int r = s / 2 / w, c = s / 2 % w, smell = s % 2, move = 0;\n      do {\n\
    \        int y = r + dy[k], x = c + dx[k];\n        if (y < 0 || x < 0 || y >=\
    \ h || x >= w || !a[y][x] || (a[y][x] == 3 && !smell)) {\n          break;\n \
    \       }\n        r = y;\n        c = x;\n        ++move;\n        if (a[r][c]\
    \ == 2) {\n          smell = 1;\n        }\n        if (a[r][c] == 4) {\n    \
    \      smell = 0;\n        }\n      } while (a[r][c] == 4);\n      if (move) {\n\
    \        int u = 2 * (r * w + c) + smell;\n        if (cost + move < d[u]) {\n\
    \          d[u] = cost + move;\n          pq.emplace(d[u], u);\n        }\n  \
    \    }\n    }\n  }\n  return std::nullopt;\n}\nint layout_distance(const std::vector<Bits>\
    \ &g, FiveMazeLayout p) {\n  std::set<std::array<int, 3>> free;\n  for (int z\
    \ = 0; z < 5; ++z) {\n    for (int i = 0; i < 5; ++i) {\n      for (int j = 0;\
    \ j < 5; ++j) {\n        if (g[p.layers[z]][i][j] == '1') {\n          int r =\
    \ i, c = j;\n          for (int k = 0; k < p.turns[z]; ++k) {\n            int\
    \ v = r;\n            r = c;\n            c = 4 - v;\n          }\n          free.insert({z,\
    \ r, c});\n        }\n      }\n    }\n  }\n  if (!free.contains({0, 0, 0})) {\n\
    \    return -1;\n  }\n  std::set<std::array<int, 3>> vis{{0, 0, 0}}, layer = vis;\n\
    \  for (int d = 0; !layer.empty(); ++d) {\n    std::set<std::array<int, 3>> next;\n\
    \    for (auto at : layer) {\n      if (at == std::array{4, 4, 4}) {\n       \
    \ return d;\n      }\n      for (int k = 0; k < 3; ++k) {\n        for (int s\
    \ : {-1, 1}) {\n          auto t = at;\n          t[k] += s;\n          if (free.contains(t)\
    \ && vis.insert(t).second) {\n            next.insert(t);\n          }\n     \
    \   }\n      }\n    }\n    layer.swap(next);\n  }\n  return -1;\n}\n} // namespace\n\
    int main() {\n  for (int t = 0; t < 220; ++t) {\n    int n = 3 + rnd(5);\n   \
    \ Matrix a(n, std::vector<std::int32_t>(n));\n    for (auto &row : a) {\n    \
    \  for (auto &x : row) {\n        x = rnd(40);\n      }\n    }\n    auto found\
    \ = five_district_balance(a);\n    long long best = 100000000;\n    for (int i\
    \ = 0; i < n; ++i) {\n      for (int j = 0; j < n; ++j) {\n        for (int u\
    \ = 1; u <= j; ++u) {\n          for (int v = 1; j + v < n && i + u + v < n; ++v)\
    \ {\n            auto sums = districts(a, i, j, u, v);\n            auto b = std::minmax_element(sums.begin(),\
    \ sums.end());\n            best = std::min(best, *b.second - *b.first);\n   \
    \       }\n        }\n      }\n    }\n    check(found.gap == best);\n    auto\
    \ b = districts(a, found.top.r, found.top.c, found.d1, found.d2);\n    for (int\
    \ i = 0; i < 5; ++i) {\n      check(b[i] == found.sum[i]);\n    }\n  }\n  for\
    \ (int t = 0; t < 380; ++t) {\n    int n = 1 + 2 * rnd(4);\n    Matrix a(n, std::vector<std::int32_t>(n));\n\
    \    for (auto &row : a) {\n      for (auto &x : row) {\n        x = rnd(1000);\n\
    \      }\n    }\n    auto aa = rotating_sand_stencil(a), bb = sand_ref(a);\n \
    \   check(aa.sand == bb.sand && aa.lost == bb.lost);\n  }\n  for (int t = 0; t\
    \ < 380; ++t) {\n    int h = 1 + rnd(4), w = 1 + rnd(4), n = h * w;\n    Bits\
    \ g(h, std::string(w, '0'));\n    std::vector<int> floor;\n    for (int i = 0;\
    \ i < n; ++i) {\n      if (rnd(3) == 0 && i != 0) {\n        g[i / w][i % w] =\
    \ '1';\n      } else {\n        floor.push_back(i);\n      }\n    }\n    std::shuffle(floor.begin(),\
    \ floor.end(), gen);\n    int p = rnd(floor.size() + 1), f = rnd(22), s = floor[rnd(floor.size())];\n\
    \    std::vector<std::pair<Cell, Cell>> trips;\n    for (int i = 0; i < p; ++i)\
    \ {\n      int a = floor[i], b = floor[rnd(floor.size())];\n      trips.push_back({{a\
    \ / w, a % w}, {b / w, b % w}});\n    }\n    auto z = nearest_fare_taxi(g, {s\
    \ / w, s % w}, f, trips), b = taxi(g, {s / w, s % w}, f, trips);\n    check(z.has_value()\
    \ == b.has_value());\n    if (z) {\n      check(z->order == b->order && z->fuel\
    \ == b->fuel);\n    }\n    auto oo = single_wall_opening_sizes(g);\n    for (int\
    \ v = 0; v < n; ++v) {\n      if (g[v / w][v % w] == '0') {\n        check(oo[v\
    \ / w][v % w] == 0);\n        continue;\n      }\n      std::set<int> seen{v};\n\
    \      for (;;) {\n        auto next = seen;\n        for (int a : seen) {\n \
    \         for (int z = 0; z < n; ++z) {\n            if (g[z / w][z % w] == '0'\
    \ && std::abs(a / w - z / w) + std::abs(a % w - z % w) == 1) {\n             \
    \ next.insert(z);\n            }\n          }\n        }\n        if (next ==\
    \ seen) {\n          break;\n        }\n        seen.swap(next);\n      }\n  \
    \    check(oo[v / w][v % w] == static_cast<int>(seen.size()));\n    }\n    std::array<int,\
    \ 5> stock;\n    for (auto &v : stock) {\n      v = rnd(4);\n    }\n    auto ss\
    \ = stocked_square_cover(g, stock);\n    int exact = stocked(g, stock);\n    check((ss\
    \ ? int(ss->size()) : 99) == exact);\n    if (ss) {\n      auto target = g;\n\
    \      for (auto [at, k] : *ss) {\n        check(--stock[k - 1] >= 0);\n     \
    \   for (int y = 0; y < k; ++y) {\n          for (int x = 0; x < k; ++x) {\n \
    \           check(target[at.r + y][at.c + x] == '1');\n            target[at.r\
    \ + y][at.c + x] = '0';\n          }\n        }\n      }\n      for (auto row\
    \ : target) {\n        check(row.find('1') == std::string::npos);\n      }\n \
    \   }\n  }\n  for (int t = 0; t < 300; ++t) {\n    int n = 1 + rnd(4), N = n *\
    \ n;\n    std::vector<int> order(N);\n    std::iota(order.begin(), order.end(),\
    \ 0);\n    std::shuffle(order.begin(), order.end(), gen);\n    std::vector<std::vector<int>>\
    \ liked(N);\n    for (int i = 0; i < N; ++i) {\n      auto vals = order;\n   \
    \   std::shuffle(vals.begin(), vals.end(), gen);\n      vals.resize(rnd(std::min(4,\
    \ N) + 1));\n      liked[i] = vals;\n    }\n    auto z = preference_class_seating(n,\
    \ order, liked);\n    Matrix board(n, std::vector<std::int32_t>(n, -1));\n   \
    \ auto count = [&](int who, int p) {\n      int friends = 0, free = 0;\n     \
    \ for (int q = 0; q < N; ++q) {\n        if (std::abs(q / n - p / n) + std::abs(q\
    \ % n - p % n) == 1) {\n          int u = board[q / n][q % n];\n          free\
    \ += u < 0;\n          friends += std::find(liked[who].begin(), liked[who].end(),\
    \ u) != liked[who].end();\n        }\n      }\n      return std::pair{friends,\
    \ free};\n    };\n    for (int who : order) {\n      std::vector<std::pair<std::pair<int,\
    \ int>, int>> ranks;\n      for (int i = 0; i < N; ++i) {\n        if (board[i\
    \ / n][i % n] < 0) {\n          ranks.push_back({count(who, i), -i});\n      \
    \  }\n      }\n      int p = -std::max_element(ranks.begin(), ranks.end())->second;\n\
    \      board[p / n][p % n] = who;\n    }\n    check(board == z.seats);\n    int\
    \ score = 0;\n    for (int i = 0; i < N; ++i) {\n      int a = count(board[i /\
    \ n][i % n], i).first, val = 1;\n      for (int k = 1; k < a; ++k) {\n       \
    \ val *= 10;\n      }\n      score += a ? val : 0;\n    }\n    check(score ==\
    \ z.score);\n  }\n  for (int t = 0; t < 450; ++t) {\n    int h = 1 + rnd(4), w\
    \ = 1 + rnd(4);\n    Matrix a(h, std::vector<std::int32_t>(w));\n    std::vector<Cell>\
    \ sites;\n    for (int r = 0; r < h; ++r) {\n      for (int c = 0; c < w; ++c)\
    \ {\n        int v = rnd(4);\n        a[r][c] = v == 2 && sites.size() < 7 ? 2\
    \ : v == 1 ? 1 : 0;\n        if (a[r][c] == 2) {\n          sites.push_back({r,\
    \ c});\n        }\n      }\n    }\n    int m = rnd(sites.size() + 1), best = 100;\n\
    \    for (unsigned b = 0; b < (1u << sites.size()); ++b) {\n      if (std::popcount(b)\
    \ != m) {\n        continue;\n      }\n      std::vector<Cell> cand;\n      for\
    \ (int j = 0; j < (int)sites.size(); ++j) {\n        if (b >> j & 1) {\n     \
    \     cand.push_back(sites[j]);\n        }\n      }\n      int v = activation(a,\
    \ cand);\n      if (v >= 0) {\n        best = std::min(best, v);\n      }\n  \
    \  }\n    auto x = choose_broadcast_sites(a, m);\n    check((x ? x->time : 100)\
    \ == best);\n    if (x) {\n      check((int)x->active.size() == m && activation(a,\
    \ x->active) == x->time);\n    }\n  }\n  for (int m = 0; m < 64; ++m) {\n    int\
    \ h = 2, w = 3;\n    Bits g(h, std::string(w, '0'));\n    std::vector<int> deadline(h\
    \ * w, -1);\n    for (int i = 0; i < h * w; ++i) {\n      if (m >> i & 1) {\n\
    \        g[i / w][i % w] = '1';\n        deadline[i] = 3;\n      }\n    }\n  \
    \  for (int t = 1; t <= 14; ++t) {\n      if (t > 1 && !(t % 2)) {\n        for\
    \ (auto &v : deadline) {\n          if (v < 0) {\n            v = t + 3;\n   \
    \       }\n        }\n      } else if (t > 1) {\n        auto a = deadline;\n\
    \        for (int i = 0; i < h * w; ++i) {\n          if (a[i] == t) {\n     \
    \       for (int j = 0; j < h * w; ++j) {\n              if (std::abs(i / w -\
    \ j / w) + std::abs(i % w - j % w) <= 1) {\n                deadline[j] = -1;\n\
    \              }\n            }\n          }\n        }\n      }\n      auto b\
    \ = timed_bulb_garden(g, t);\n      for (int i = 0; i < h * w; ++i) {\n      \
    \  check((b[i / w][i % w] == '1') == (deadline[i] >= 0));\n      }\n    }\n  }\n\
    \  for (int t = 0; t < 600; ++t) {\n    int h = 1 + rnd(5), w = 1 + rnd(5);\n\
    \    Matrix a(h, std::vector<std::int32_t>(w));\n    for (auto &row : a) {\n \
    \     for (auto &x : row) {\n        x = rnd(5);\n      }\n    }\n    a[0][0]\
    \ = 1;\n    a.back().back() = 1;\n    check(scented_ice_maze(a) == dream(a));\n\
    \  }\n  for (int t = 0; t < 20; ++t) {\n    std::vector<Bits> layers(5, Bits(5,\
    \ std::string(5, '1')));\n    for (auto &g : layers) {\n      for (auto &row :\
    \ g) {\n        for (auto &x : row) {\n          if (rnd(9) == 0) {\n        \
    \    x = '0';\n          }\n        }\n      }\n    }\n    auto a = stacked_five_maze(layers);\n\
    \    check(a.has_value());\n    check(a->distance >= 12 && a->distance == layout_distance(layers,\
    \ *a));\n  }\n  std::vector<Bits> symmetric(5, Bits(5, std::string(5, '0')));\n\
    \  check(!stacked_five_maze(symmetric));\n  std::cout << checks << \" checks\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/StackedFiveMaze.hpp
  - daily/algorithm/FiveDistrictBalance.hpp
  - daily/algorithm/RotatingSandStencil.hpp
  - daily/algorithm/NearestFareTaxi.hpp
  - daily/algorithm/PreferenceClassSeating.hpp
  - daily/algorithm/ChooseBroadcastSites.hpp
  - daily/algorithm/SingleWallOpeningSizes.hpp
  - daily/algorithm/StockedSquareCover.hpp
  - daily/algorithm/TimedBulbGarden.hpp
  - daily/algorithm/ScentedIceMaze.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_15.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_15.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_15.cpp
- /library/tests/sequence_grid2_15.cpp.html
title: tests/sequence_grid2_15.cpp
---
