---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ColumnMajorStarPacking.hpp
    title: "\u4E8C\u5024\u30BB\u30EB\u53CD\u8EE2\u30AF\u30A8\u30EA\u3068\u5217\u512A\
      \u5148\u63A5\u982D\u8F9E\u3078\u306E\u6700\u5C11\u4EFB\u610F\u4EA4\u63DB\u56DE\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/CubeNetFolding.hpp
    title: "6\u679A\u306E\u6B63\u65B9\u5F62\u3092\u6298\u308A\u4E0A\u3052\u3066\u7ACB\
      \u65B9\u4F53\u306E\u5C55\u958B\u56F3\u304B\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/DragonCurveUnitSquares.hpp
    title: "\u30C9\u30E9\u30B4\u30F3\u66F2\u7DDA\u306E\u9802\u70B9\u3067\u56F2\u307E\
      \u308C\u308B\u5358\u4F4D\u6B63\u65B9\u5F62\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ForcedOpeningTimesWalk.hpp
    title: "\u30BB\u30EB\u306E\u901A\u904E\u53EF\u5426\u958B\u59CB\u6642\u523B\u4ED8\
      \u304D\u683C\u5B50\u306E\u5F85\u6A5F\u4E0D\u53EF\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/GrowingFishHunt.hpp
    title: "\u73FE\u5728\u5024\u3088\u308A\u5C0F\u3055\u3044\u6700\u5BC4\u308A\u30BB\
      \u30EB\u306E\u524A\u9664\u3068\u6BB5\u968E\u7684\u306A\u95BE\u5024\u5897\u52A0"
  - icon: ':warning:'
    path: daily/algorithm/MaxClearanceGridRoute.hpp
    title: "\u6307\u5B9A\u70B9\u96C6\u5408\u304B\u3089\u306E\u6700\u5C0F\u8DDD\u96E2\
      \u3092\u6700\u5927\u5316\u3059\u308B\u683C\u5B50\u7D4C\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/MixedApartmentLights.hpp
    title: "\u4E8C\u5024\u5217\u3092\u5358\u72EC\u30BB\u30EB\u3068 K \u500B\u306E\u96A3\
      \u63A5\u30DA\u30A2\u306B\u5206\u3051\u308B\u975E\u96F6\u7D44\u6570\u306E\u6700\
      \u5C0F\u30FB\u6700\u5927"
  - icon: ':warning:'
    path: daily/algorithm/ReflectingLakeHarvest.hpp
    title: "\u53CD\u5C04\u4ED8\u304D\u70B9\u306E\u79FB\u52D5\u30FB\u885D\u7A81\u6642\
      \u306E\u6700\u5927\u5024\u6B8B\u5B58\u30FB\u5217\u5225\u5148\u982D\u524A\u9664"
  - icon: ':warning:'
    path: daily/algorithm/ScoredThreeInRow.hpp
    title: "\u4E09\u76EE\u4E26\u3079\u304C\u5F15\u5206\u306A\u3089\u7372\u5F97\u30DE\
      \u30B9\u306E\u5408\u8A08\u3067\u52DD\u8005\u3092\u6C7A\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SeparatedLTrominoes.hpp
    title: "\u9685\u3067\u3082\u63A5\u3057\u306A\u3044L\u578B\u30C8\u30ED\u30DF\u30CE\
      \u306B\u5370\u3092\u5206\u89E3\u3059\u308B"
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
    \ daily/algorithm/CubeNetFolding.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/CubeNetFolding.hpp\"\n#include \"../daily/algorithm/DragonCurveUnitSquares.hpp\"\
    \n#include \"../daily/algorithm/GrowingFishHunt.hpp\"\n#include \"../daily/algorithm/ReflectingLakeHarvest.hpp\"\
    \n#include \"../daily/algorithm/ForcedOpeningTimesWalk.hpp\"\n#include \"../daily/algorithm/MaxClearanceGridRoute.hpp\"\
    \n#include \"../daily/algorithm/MixedApartmentLights.hpp\"\n#include \"../daily/algorithm/ColumnMajorStarPacking.hpp\"\
    \n#include \"../daily/algorithm/SeparatedLTrominoes.hpp\"\n#include \"../daily/algorithm/ScoredThreeInRow.hpp\"\
    \n#include <array>\n#include <iostream>\n#include <random>\n#include <set>\nusing\
    \ namespace eez::daily::board;\nnamespace {\nint checks = 0;\nvoid check(bool\
    \ b) {\n  ++checks;\n  if (!b) {\n    std::cerr << \"failed check \" << checks\
    \ << '\\n';\n    std::abort();\n  }\n}\nusing Pt = std::pair<int, int>;\nusing\
    \ Poly = std::set<Pt>;\nconstexpr std::array<int, 4> dy = {-1, 0, 1, 0}, dx =\
    \ {0, 1, 0, -1};\nPoly norm(const Poly &p) {\n  int i = p.begin()->first, j =\
    \ p.begin()->second;\n  for (auto [r, c] : p) {\n    j = std::min(j, c);\n  }\n\
    \  Poly q;\n  for (auto [r, c] : p) {\n    q.insert({r - i, c - j});\n  }\n  return\
    \ q;\n}\nPoly free_key(Poly p) {\n  Poly best = norm(p);\n  for (int reflect =\
    \ 0; reflect < 2; ++reflect) {\n    for (int rot = 0; rot < 4; ++rot) {\n    \
    \  Poly q;\n      for (auto [r, c] : p) {\n        q.insert({c, -r});\n      }\n\
    \      p = norm(q);\n      best = std::min(best, p);\n    }\n    Poly q;\n   \
    \ for (auto [r, c] : p) {\n      q.insert({r, -c});\n    }\n    p = norm(q);\n\
    \  }\n  return best;\n}\n// Instead of propagating 3D orientations, match oriented\
    \ corners to the\n// vertices 0..7 of a literal cube, using each physical face\
    \ exactly once.\nbool face_matching(const Poly &p) {\n  constexpr int faces[][4]\
    \ = {{0, 4, 6, 2}, {1, 3, 7, 5}, {0, 1, 5, 4},\n                             \
    \ {2, 6, 7, 3}, {0, 2, 3, 1}, {4, 5, 7, 6}};\n  std::vector<Pt> order{*p.begin()};\n\
    \  for (std::size_t i = 0; i < order.size(); ++i) {\n    for (int d = 0; d < 4;\
    \ ++d) {\n      Pt x = {order[i].first + dy[d], order[i].second + dx[d]};\n  \
    \    if (p.contains(x) && std::find(order.begin(), order.end(), x) == order.end())\
    \ {\n        order.push_back(x);\n      }\n    }\n  }\n  std::array<std::array<int,\
    \ 4>, 6> corners{};\n  auto dfs = [&](auto &&self, int i, int used) -> bool {\n\
    \    if (i == 6) {\n      return true;\n    }\n    for (int f = 0; f < (i == 0\
    \ ? 1 : 6); ++f) {\n      if (!(used >> f & 1)) {\n        for (int s = 0; s <\
    \ (i == 0 ? 1 : 4); ++s) {\n          for (int k = 0; k < 4; ++k) {\n        \
    \    corners[i][k] = faces[f][(k + s) % 4];\n          }\n          bool ok =\
    \ true;\n          for (int d = 0; d < 4; ++d) {\n            Pt q = {order[i].first\
    \ + dy[d], order[i].second + dx[d]};\n            auto it = std::find(order.begin(),\
    \ order.begin() + i, q);\n            if (it != order.begin() + i) {\n       \
    \       int j = static_cast<int>(it - order.begin());\n              ok &= corners[i][d]\
    \ == corners[j][(d + 3) % 4] &&\n                    corners[i][(d + 1) % 4] ==\
    \ corners[j][(d + 2) % 4];\n            }\n          }\n          if (ok && self(self,\
    \ i + 1, used | (1 << f))) {\n            return true;\n          }\n        }\n\
    \      }\n    }\n    return false;\n  };\n  return dfs(dfs, 0, 0);\n}\nvoid cube()\
    \ {\n  std::set<Poly> shapes{{{0, 0}}};\n  for (int size = 1; size < 6; ++size)\
    \ {\n    std::set<Poly> out;\n    for (auto &p : shapes) {\n      for (auto [r,\
    \ c] : p) {\n        for (int d = 0; d < 4; ++d) {\n          Pt q{r + dy[d],\
    \ c + dx[d]};\n          if (p.contains(q)) {\n            continue;\n       \
    \   }\n          Poly t = p;\n          t.insert(q);\n          out.insert(norm(t));\n\
    \        }\n      }\n    }\n    shapes = std::move(out);\n  }\n  std::set<Poly>\
    \ good, all;\n  for (auto &p : shapes) {\n    Bits g(6, std::string(6, '0'));\n\
    \    for (auto [r, c] : p) {\n      g[r][c] = '1';\n    }\n    bool answer = cube_net_folding(g);\n\
    \    check(answer == face_matching(p));\n    all.insert(free_key(p));\n    if\
    \ (answer) {\n      good.insert(free_key(p));\n    }\n  }\n  check(all.size()\
    \ == 35 && good.size() == 11);\n}\nint reference_score(std::array<int, 9> &board,\
    \ const std::array<std::int32_t, 9> &weights, int turn,\n                    int\
    \ played) {\n  for (int s = -1; s <= 1; s += 2) {\n    for (int j = 0; j < 3;\
    \ ++j) {\n      if ((board[3 * j] == s && board[3 * j + 1] == s && board[3 * j\
    \ + 2] == s) ||\n          (board[j] == s && board[j + 3] == s && board[j + 6]\
    \ == s)) {\n        return s;\n      }\n    }\n    if (board[4] == s && ((board[0]\
    \ == s && board[8] == s) || (board[2] == s && board[6] == s))) {\n      return\
    \ s;\n    }\n  }\n  if (played == 9) {\n    std::int64_t sum = 0;\n    for (int\
    \ j = 0; j < 9; ++j) {\n      sum += std::int64_t(board[j]) * weights[j];\n  \
    \  }\n    return (sum > 0) - (sum < 0);\n  }\n  int best = -2;\n  for (int j =\
    \ 0; j < 9; ++j) {\n    if (!board[j]) {\n      board[j] = turn;\n      best =\
    \ std::max(best, turn * reference_score(board, weights, -turn, played + 1));\n\
    \      board[j] = 0;\n      if (best == 1) {\n        break;\n      }\n    }\n\
    \  }\n  return turn * best;\n}\nvoid ttt(std::mt19937 &rng) {\n  for (int rep\
    \ = 0; rep < 40; ++rep) {\n    std::array<std::int32_t, 9> weights{};\n    for\
    \ (auto &v : weights) {\n      v = static_cast<std::int32_t>(rng() % 201) - 100;\n\
    \    }\n    std::array<int, 9> board{};\n    auto result = scored_three_in_row(weights);\n\
    \    int best = -2;\n    std::vector<Cell> first;\n    for (int j = 0; j < 9;\
    \ ++j) {\n      board[j] = 1;\n      int val = reference_score(board, weights,\
    \ -1, 1);\n      board[j] = 0;\n      if (val > best) {\n        best = val;\n\
    \        first.clear();\n      }\n      if (val == best) {\n        first.push_back({j\
    \ / 3, j % 3});\n      }\n    }\n    check(result.outcome == best && result.first\
    \ == first);\n  }\n}\nvoid apartments() {\n  for (int w = 1; w <= 12; ++w) {\n\
    \    for (int mask = 0; mask < (1 << w); ++mask) {\n      for (int k = 0; k <=\
    \ w / 4; ++k) {\n        std::string row(w, '0');\n        for (int i = 0; i <\
    \ w; ++i) {\n          if (mask >> i & 1) {\n            row[i] = '1';\n     \
    \     }\n        }\n        int lo = 20, hi = -1;\n        auto dfs = [&](auto\
    \ &&self, int i, int left, int sum) -> void {\n          if (i == w) {\n     \
    \       if (left == 0) {\n              lo = std::min(lo, sum);\n            \
    \  hi = std::max(hi, sum);\n            }\n            return;\n          }\n\
    \          self(self, i + 1, left, sum + (row[i] == '1'));\n          if (left\
    \ && i + 1 < w) {\n            self(self, i + 2, left - 1, sum + (row[i] == '1'\
    \ || row[i + 1] == '1'));\n          }\n        };\n        dfs(dfs, 0, k, 0);\n\
    \        check(mixed_apartment_lights({row}, k) == std::pair{lo, hi});\n     \
    \ }\n    }\n  }\n}\nvoid trominoes() {\n  int h = 3, w = 4;\n  std::vector<std::pair<int,\
    \ int>> tiles;\n  for (int r = 0; r + 1 < h; ++r) {\n    for (int c = 0; c + 1\
    \ < w; ++c) {\n      for (int skip = 0; skip < 4; ++skip) {\n        int tile\
    \ = 0, halo = 0;\n        for (int k = 0; k < 4; ++k) {\n          if (k != skip)\
    \ {\n            int i = r + k / 2, j = c + k % 2;\n            tile |= 1 << (i\
    \ * w + j);\n            for (int y = 0; y < h; ++y) {\n              for (int\
    \ x = 0; x < w; ++x) {\n                if (std::max(abs(i - y), abs(j - x)) <=\
    \ 1) {\n                  halo |= 1 << (y * w + x);\n                }\n     \
    \         }\n            }\n          }\n        }\n        tiles.push_back({tile,\
    \ halo});\n      }\n    }\n  }\n  std::vector<bool> valid(1 << (h * w));\n  auto\
    \ visit = [&](auto &&self, int from, int used, int forbidden) -> void {\n    valid[used]\
    \ = true;\n    for (int k = from; k < int(tiles.size()); ++k) {\n      auto [m,\
    \ halo] = tiles[k];\n      if (!(m & forbidden)) {\n        self(self, k + 1,\
    \ used | m, forbidden | halo);\n      }\n    }\n  };\n  visit(visit, 0, 0, 0);\n\
    \  for (int mask = 0; mask < (1 << (h * w)); ++mask) {\n    Bits g(h, std::string(w,\
    \ '0'));\n    for (int j = 0; j < h * w; ++j) {\n      if (mask >> j & 1) {\n\
    \        g[j / w][j % w] = '1';\n      }\n    }\n    auto out = separated_l_trominoes(g);\n\
    \    check(out.has_value() == valid[mask]);\n    if (out) {\n      int seen =\
    \ 0;\n      for (auto tile : *out) {\n        int code = 0;\n        for (auto\
    \ [r, c] : tile) {\n          code |= 1 << (r * w + c);\n        }\n        check(std::any_of(tiles.begin(),\
    \ tiles.end(), [&](auto t) { return t.first == code; }) &&\n              !(seen\
    \ & code));\n        seen |= code;\n      }\n      check(seen == mask);\n    }\n\
    \  }\n}\nvoid random_boards(std::mt19937 &rng) {\n  auto ri = [&](int k) { return\
    \ static_cast<int>(rng() % k); };\n  for (int rep = 0; rep < 1300; ++rep) {\n\
    \    int h = 1 + ri(4), w = 1 + ri(4), n = h * w;\n    auto neighbor = [&](int\
    \ i, int j) { return abs(i / w - j / w) + abs(i % w - j % w) == 1; };\n    Matrix\
    \ a(h, std::vector<std::int32_t>(w)), open = a;\n    Bits danger(h, std::string(w,\
    \ '0')), g = danger;\n    for (int v = 0; v < n; ++v) {\n      a[v / w][v % w]\
    \ = ri(5);\n      open[v / w][v % w] = ri(12);\n      g[v / w][v % w] = ri(2)\
    \ ? '1' : '0';\n      if (ri(4) == 0) {\n        danger[v / w][v % w] = '1';\n\
    \      }\n    }\n    int base = ri(n);\n    danger[base / w][base % w] = '1';\n\
    \    open[0][0] = 0;\n    std::vector<int> now(n);\n    now[0] = 1;\n    std::optional<std::int64_t>\
    \ earliest;\n    for (int t = 0; t <= 30; ++t) {\n      if (now[n - 1]) {\n  \
    \      earliest = t;\n        break;\n      }\n      std::vector<int> next(n);\n\
    \      for (int u = 0; u < n; ++u) {\n        if (now[u]) {\n          for (int\
    \ v = 0; v < n; ++v) {\n            if (neighbor(u, v) && open[v / w][v % w] <=\
    \ t + 1) {\n              next[v] = 1;\n            }\n          }\n        }\n\
    \      }\n      now = std::move(next);\n    }\n    check(forced_opening_times_walk(open)\
    \ == earliest);\n    std::vector<int> distance(n, n);\n    for (int v = 0; v <\
    \ n; ++v) {\n      for (int u = 0; u < n; ++u) {\n        if (danger[u / w][u\
    \ % w] == '1') {\n          distance[v] = std::min(distance[v], abs(u / w - v\
    \ / w) + abs(u % w - v % w));\n        }\n      }\n    }\n    auto route = max_clearance_grid_route(danger);\n\
    \    int best = -1, length = 0;\n    for (int d = 0; d <= distance[0]; ++d) {\n\
    \      std::vector<int> dist(n, 999);\n      dist[0] = 0;\n      for (int it =\
    \ 0; it < n; ++it) {\n        for (int u = 0; u < n; ++u) {\n          for (int\
    \ v = 0; v < n; ++v) {\n            if (neighbor(u, v) && distance[v] >= d) {\n\
    \              dist[v] = std::min(dist[v], dist[u] + 1);\n            }\n    \
    \      }\n        }\n      }\n      if (dist.back() < 999) {\n        best = d;\n\
    \        length = dist.back();\n      }\n    }\n    check(route.clearance == best\
    \ && int(route.path.size()) == 1 + length &&\n          route.path.front() ==\
    \ Cell{0, 0} && route.path.back() == Cell{h - 1, w - 1});\n    int prev = -1;\n\
    \    for (auto [r, c] : route.path) {\n      int v = r * w + c;\n      check(r\
    \ >= 0 && r < h && c >= 0 && c < w && distance[v] >= best &&\n            (prev\
    \ < 0 || neighbor(v, prev)));\n      prev = v;\n    }\n    std::vector<Cell> changes;\n\
    \    for (int j = 0; j < 16; ++j) {\n      int v = ri(n);\n      changes.push_back({v\
    \ / w, v % w});\n    }\n    auto holes = column_major_star_packing(g, changes);\n\
    \    std::vector<int> expected;\n    for (auto [r, c] : changes) {\n      g[r][c]\
    \ = g[r][c] == '1' ? '0' : '1';\n      std::string flat;\n      for (int x = 0;\
    \ x < w; ++x) {\n        for (int y = 0; y < h; ++y) {\n          flat += g[y][x];\n\
    \        }\n      }\n      auto packed = flat;\n      std::sort(packed.rbegin(),\
    \ packed.rend());\n      int swaps = 0;\n      for (int i = 0; i < n; ++i) {\n\
    \        if (flat[i] == packed[i]) {\n          continue;\n        }\n       \
    \ int j = i + 1;\n        while (j < n && (flat[j] == packed[j] || flat[j] !=\
    \ packed[i])) {\n          ++j;\n        }\n        check(j < n);\n        std::swap(flat[i],\
    \ flat[j]);\n        ++swaps;\n      }\n      expected.push_back(swaps);\n   \
    \ }\n    check(holes == expected);\n    int start = ri(n);\n    a[start / w][start\
    \ % w] = 0;\n    auto hunt = growing_fish_hunt(a, {start / w, start % w});\n \
    \   std::vector<Cell> meals;\n    int size = 2, ate = 0;\n    long long time =\
    \ 0;\n    for (;;) {\n      Matrix dd(n, std::vector<std::int32_t>(n, 999));\n\
    \      for (int u = 0; u < n; ++u) {\n        dd[u][u] = 0;\n        for (int\
    \ v = 0; v < n; ++v) {\n          if (neighbor(u, v) && a[u / w][u % w] <= size\
    \ && a[v / w][v % w] <= size) {\n            dd[u][v] = 1;\n          }\n    \
    \    }\n      }\n      for (int p = 0; p < n; ++p) {\n        for (int u = 0;\
    \ u < n; ++u) {\n          for (int v = 0; v < n; ++v) {\n            dd[u][v]\
    \ = std::min(dd[u][v], dd[u][p] + dd[p][v]);\n          }\n        }\n      }\n\
    \      std::pair<int, int> choice{999, -1};\n      for (int v = 0; v < n; ++v)\
    \ {\n        if (a[v / w][v % w] > 0 && a[v / w][v % w] < size) {\n          choice\
    \ = std::min(choice, std::pair{dd[start][v], v});\n        }\n      }\n      auto\
    \ [dt, u] = choice;\n      if (dt == 999) {\n        break;\n      }\n      time\
    \ += dt;\n      start = u;\n      meals.push_back({u / w, u % w});\n      a[u\
    \ / w][u % w] = 0;\n      if (++ate == size) {\n        ++size;\n        ate =\
    \ 0;\n      }\n    }\n    check(hunt.size == size && hunt.time == time && hunt.meals\
    \ == meals);\n    std::vector<LakeFish> fish;\n    for (int v = 0; v < n; ++v)\
    \ {\n      if (ri(3) == 0) {\n        fish.push_back({{v / w, v % w}, ri(4), static_cast<unsigned>(ri(19)),\
    \ v + 1});\n      }\n    }\n    auto score = reflecting_lake_harvest(h, w, fish);\n\
    \    int result = 0;\n    for (int j = 0; j < w; ++j) {\n      int hook = -1;\n\
    \      for (int k = 0; k < int(fish.size()); ++k) {\n        if (fish[k].position.c\
    \ == j && (hook < 0 || fish[k].position.r < fish[hook].position.r)) {\n      \
    \    hook = k;\n        }\n      }\n      if (hook >= 0) {\n        result +=\
    \ fish[hook].size;\n        fish.erase(fish.begin() + hook);\n      }\n      std::map<Pt,\
    \ LakeFish> survivors;\n      for (auto f : fish) {\n        for (std::uint64_t\
    \ s = 0; s < f.speed; ++s) {\n          auto [r, c] = f.position;\n          int\
    \ d = f.direction;\n          auto outside = [&](int q) {\n            return\
    \ r + dy[q] < 0 || r + dy[q] >= h || c + dx[q] < 0 || c + dx[q] >= w;\n      \
    \    };\n          if (outside(d)) {\n            d = (d + 2) % 4;\n         \
    \ }\n          if (!outside(d)) {\n            f.position = {r + dy[d], c + dx[d]};\n\
    \          }\n          f.direction = d;\n        }\n        Pt p{f.position.r,\
    \ f.position.c};\n        if (!survivors.contains(p) || survivors[p].size < f.size)\
    \ {\n          survivors[p] = f;\n        }\n      }\n      fish.clear();\n  \
    \    for (auto [p, f] : survivors) {\n        (void)p;\n        fish.push_back(f);\n\
    \      }\n    }\n    check(result == score);\n    std::vector<DragonStroke> curves;\n\
    \    Poly dots;\n    for (int z = ri(5); z > 0; --z) {\n      Cell s{ri(5) - 2,\
    \ ri(5) - 2};\n      int d = ri(4), steps = ri(5);\n      curves.push_back({s,\
    \ d, steps});\n      Pt p0{s.r, s.c}, p1{s.r - dx[d], s.c - dy[d]}; // right,\
    \ up, left, down\n      std::vector<Pt> stroke{p0, p1};\n      for (int step =\
    \ 0; step < steps; ++step) {\n        auto [y, x] = stroke.back();\n        int\
    \ len = static_cast<int>(stroke.size());\n        for (int b = len - 2; b >= 0;\
    \ --b) {\n          auto [yr, xc] = stroke[b];\n          stroke.push_back({y\
    \ + xc - x, x - yr + y});\n        }\n      }\n      dots.insert(stroke.begin(),\
    \ stroke.end());\n    }\n    std::size_t sq = 0;\n    for (int y = -16; y <= 16;\
    \ ++y) {\n      for (int x = -16; x <= 16; ++x) {\n        if (dots.contains({y,\
    \ x}) && dots.contains({y + 1, x}) && dots.contains({y, x + 1}) &&\n         \
    \   dots.contains({y + 1, x + 1})) {\n          ++sq;\n        }\n      }\n  \
    \  }\n    check(dragon_curve_unit_squares(curves) == sq);\n  }\n}\n} // namespace\n\
    int main() {\n  std::mt19937 rng(5153817);\n  cube();\n  ttt(rng);\n  apartments();\n\
    \  trominoes();\n  random_boards(rng);\n  std::cout << checks << \" checks\\n\"\
    ;\n}\n"
  dependsOn:
  - daily/algorithm/CubeNetFolding.hpp
  - daily/algorithm/DragonCurveUnitSquares.hpp
  - daily/algorithm/GrowingFishHunt.hpp
  - daily/algorithm/ReflectingLakeHarvest.hpp
  - daily/algorithm/ForcedOpeningTimesWalk.hpp
  - daily/algorithm/MaxClearanceGridRoute.hpp
  - daily/algorithm/MixedApartmentLights.hpp
  - daily/algorithm/ColumnMajorStarPacking.hpp
  - daily/algorithm/SeparatedLTrominoes.hpp
  - daily/algorithm/ScoredThreeInRow.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_05.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_05.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_05.cpp
- /library/tests/sequence_grid2_05.cpp.html
title: tests/sequence_grid2_05.cpp
---
