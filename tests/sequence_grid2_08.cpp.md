---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ArrowBeltFates.hpp
    title: "\u683C\u5B50\u306E\u65B9\u5411\u4ED8\u304D\u6A5F\u80FD\u30B0\u30E9\u30D5\
      \u306E\u5230\u9054\u51FA\u53E3\u30FB\u9589\u8DEF\u60C5\u5831"
  - icon: ':warning:'
    path: daily/algorithm/BrokenMineralCave.hpp
    title: "\u884C\u65B9\u5411\u306E\u5148\u982D\u30BB\u30EB\u524A\u9664\u3068\u975E\
      \u652F\u6301\u56DB\u9023\u7D50\u6210\u5206\u306E\u843D\u4E0B"
  - icon: ':warning:'
    path: daily/algorithm/CappedStraightStrokeRoute.hpp
    title: "\u58C1\u3092\u8D8A\u3048\u305A\u4E00\u624B\u3067 K \u30DE\u30B9\u307E\u3067\
      \u76F4\u9032\u3059\u308B\u6700\u77ED\u7D4C\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/CornerProductTrailingZeros.hpp
    title: "\u9AD8\u3005\u4E00\u5EA6\u6298\u308C\u308B\u7D4C\u8DEF\u306E\u7A4D\u306E\
      \u672B\u5C3E\u30BC\u30ED\u6570\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/GardenBoundarySections.hpp
    title: "\u540C\u5024\u56DB\u9023\u7D50\u6210\u5206\u3054\u3068\u306E\u9762\u7A4D\
      \u30FB\u5468\u9577\u30FB\u5883\u754C\u76F4\u7DDA\u533A\u9593\u6570"
  - icon: ':warning:'
    path: daily/algorithm/IceBlockFirestorm.hpp
    title: "\u4E8C\u51AA\u30B5\u30A4\u30BA\u90E8\u5206\u6B63\u65B9\u5F62\u306E\u56DE\
      \u8EE2\u3068\u6B63\u8FD1\u508D\u6570\u306B\u3088\u308B\u6E1B\u7B97\u53CD\u5FA9"
  - icon: ':warning:'
    path: daily/algorithm/IcebergSplitYear.hpp
    title: "\u6B63\u30BB\u30EB\u306E\u5024\u3092\u96F6\u8FD1\u508D\u6570\u3060\u3051\
      \u6E1B\u3089\u3059\u53CD\u5FA9\u306E\u521D\u56DE\u6210\u5206\u5206\u88C2\u6642\
      \u523B"
  - icon: ':warning:'
    path: daily/algorithm/MountableMirrorRoute.hpp
    title: "\u9650\u5B9A\u30BB\u30EB\u3067\u306E\u307F 90 \u5EA6\u65B9\u5411\u8EE2\
      \u63DB\u3067\u304D\u308B\u6700\u5C11\u8EE2\u63DB\u6570\u306E\u683C\u5B50\u7D4C\
      \u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/StayOrStepRewardTour.hpp
    title: "K \u6B69\u306E\u79FB\u52D5\u307E\u305F\u306F\u5F85\u6A5F\u306B\u3088\u308B\
      \u683C\u5B50\u4E0A\u306E\u6700\u5927\u91CD\u307F\u548C"
  - icon: ':warning:'
    path: daily/algorithm/TranslatedMaskOverlap.hpp
    title: "\u4E8C\u3064\u306E\u56F3\u5F62\u3092\u5E73\u884C\u79FB\u52D5\u3067\u91CD\
      \u306D\u3066\u6700\u5927\u4E00\u81F4\u6570\u3092\u6C42\u3081\u308B"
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
    \ daily/algorithm/TranslatedMaskOverlap.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/TranslatedMaskOverlap.hpp\"\n#include \"../daily/algorithm/ArrowBeltFates.hpp\"\
    \n#include \"../daily/algorithm/GardenBoundarySections.hpp\"\n#include \"../daily/algorithm/CornerProductTrailingZeros.hpp\"\
    \n#include \"../daily/algorithm/StayOrStepRewardTour.hpp\"\n#include \"../daily/algorithm/MountableMirrorRoute.hpp\"\
    \n#include \"../daily/algorithm/CappedStraightStrokeRoute.hpp\"\n#include \"../daily/algorithm/IcebergSplitYear.hpp\"\
    \n#include \"../daily/algorithm/BrokenMineralCave.hpp\"\n#include \"../daily/algorithm/IceBlockFirestorm.hpp\"\
    \n#include <iostream>\n#include <random>\n#include <set>\nusing namespace eez::daily::board;\n\
    namespace {\nint checks = 0;\nvoid ck(bool ok) {\n  ++checks;\n  if (!ok) {\n\
    \    std::cerr << \"failed check \" << checks << '\\n';\n    std::abort();\n \
    \ }\n}\nconstexpr int dr[] = {-1, 0, 1, 0}, dc[] = {0, 1, 0, -1};\nbool near(int\
    \ u, int v, int w) { return abs(u / w - v / w) + abs(u % w - v % w) == 1; }\n\
    void patterns() {\n  std::mt19937 rng(362936);\n  auto ri = [&](int k) { return\
    \ static_cast<int>(rng() % k); };\n  for (int rep = 0; rep < 950; ++rep) {\n \
    \   int h = 1 + ri(4), w = 1 + ri(4), n = h * w;\n    auto inside = [&](int r,\
    \ int c) { return r >= 0 && r < h && c >= 0 && c < w; };\n    Bits a(h, std::string(w,\
    \ '0')), belt = a, garden = a, b(1 + ri(4), std::string(1 + ri(4), '0'));\n  \
    \  Matrix val(h, std::vector<std::int32_t>(w)), gain = val;\n    for (int u =\
    \ 0; u < n; ++u) {\n      a[u / w][u % w] = \"01\"[ri(2)];\n      belt[u / w][u\
    \ % w] = \"URDL\"[ri(4)];\n      garden[u / w][u % w] = \"ABC\"[ri(3)];\n    \
    \  val[u / w][u % w] = 1 + ri(125);\n      gain[u / w][u % w] = ri(21) - 10;\n\
    \    }\n    for (auto &row : b) {\n      for (auto &c : row) {\n        c = \"\
    01\"[ri(2)];\n      }\n    }\n    auto mv = translated_mask_overlap(a, b);\n \
    \   int best = 0;\n    Cell v{0, 0};\n    for (int r = -h; r <= int(b.size());\
    \ ++r) {\n      for (int c = -w; c <= int(b[0].size()); ++c) {\n        int hits\
    \ = 0;\n        for (int i = 0; i < h; ++i) {\n          for (int j = 0; j < w;\
    \ ++j) {\n            if (a[i][j] == '1' && r + i >= 0 && r + i < int(b.size())\
    \ && c + j >= 0 &&\n                c + j < int(b[0].size()) && b[r + i][c + j]\
    \ == '1') {\n              ++hits;\n            }\n          }\n        }\n  \
    \      if (hits > best) {\n          best = hits;\n          v = {r, c};\n   \
    \     }\n      }\n    }\n    ck(mv.overlap == best && mv.translation == v);\n\
    \    auto fates = arrow_belt_fates(belt);\n    for (int u = 0; u < n; ++u) {\n\
    \      std::vector<int> seen(n, -1);\n      int cur = u, time = 0;\n      Cell\
    \ anchor{};\n      int period, distance;\n      for (;;) {\n        int r = cur\
    \ / w, c = cur % w;\n        if (seen[cur] >= 0) {\n          anchor = {r, c};\n\
    \          distance = seen[cur];\n          period = time - distance;\n      \
    \    break;\n        }\n        seen[cur] = time;\n        int d = int(std::string_view(\"\
    URDL\").find(belt[r][c]));\n        int i = r + dr[d], j = c + dc[d];\n      \
    \  if (!inside(i, j)) {\n          anchor = {r, c};\n          distance = time;\n\
    \          period = 0;\n          break;\n        }\n        ++time;\n       \
    \ cur = i * w + j;\n      }\n      auto x = fates[u / w][u % w];\n      ck(x.anchor\
    \ == anchor && x.distance == distance && x.period == period);\n    }\n    auto\
    \ gardens = garden_boundary_sections(garden);\n    std::vector<bool> claimed(n);\n\
    \    int index = 0;\n    for (int u = 0; u < n; ++u) {\n      if (!claimed[u])\
    \ {\n        char c = garden[u / w][u % w];\n        std::set<int> cells{u};\n\
    \        for (int it = 0; it < n; ++it) {\n          for (int j = 0; j < n; ++j)\
    \ {\n            if (garden[j / w][j % w] == c) {\n              for (int k =\
    \ 0; k < n; ++k) {\n                if (cells.contains(k) && near(j, k, w)) {\n\
    \                  cells.insert(j);\n                }\n              }\n    \
    \        }\n          }\n        }\n        std::set<std::tuple<int, int, int>>\
    \ edges;\n        for (int p : cells) {\n          claimed[p] = true;\n      \
    \    int i = p / w, j = p % w;\n          for (int d = 0; d < 4; ++d) {\n    \
    \        int r = i + dr[d], y = j + dc[d];\n            if (!inside(r, y) || !cells.contains(r\
    \ * w + y)) {\n              edges.insert({i, j, d});\n            }\n       \
    \   }\n        }\n        int sides = 0;\n        for (auto [i, j, d] : edges)\
    \ {\n          auto previous = d % 2 ? std::tuple{i - 1, j, d} : std::tuple{i,\
    \ j - 1, d};\n          sides += !edges.contains(previous);\n        }\n     \
    \   ck(index < int(gardens.size()));\n        auto x = gardens[index++];\n   \
    \     ck(x.first == Cell{u / w, u % w} && x.label == c && x.area == int(cells.size())\
    \ &&\n           x.perimeter == int(edges.size()) && x.sides == sides);\n    \
    \  }\n    }\n    ck(index == int(gardens.size()));\n    auto route = corner_product_trailing_zeros(val);\n\
    \    auto zeros = [&](Cell a1, Cell bend, Cell b1) {\n      int two = 0, five\
    \ = 0;\n      auto add = [&](int y, int x) {\n        int k = val[y][x];\n   \
    \     while (k % 2 == 0) {\n          ++two;\n          k /= 2;\n        }\n \
    \       while (k % 5 == 0) {\n          ++five;\n          k /= 5;\n        }\n\
    \      };\n      for (int c = std::min(a1.c, bend.c); c <= std::max(a1.c, bend.c);\
    \ ++c) {\n        add(bend.r, c);\n      }\n      for (int r = std::min(b1.r,\
    \ bend.r); r <= std::max(b1.r, bend.r); ++r) {\n        if (r != bend.r) {\n \
    \         add(r, bend.c);\n        }\n      }\n      return std::min(two, five);\n\
    \    };\n    int maximum = 0;\n    for (int i = 0; i < h; ++i) {\n      for (int\
    \ j = 0; j < w; ++j) {\n        for (int y = 0; y < h; ++y) {\n          for (int\
    \ x = 0; x < w; ++x) {\n            maximum = std::max(maximum, zeros({i, x},\
    \ {i, j}, {y, j}));\n          }\n        }\n      }\n    }\n    ck(route.zeros\
    \ == maximum && route.start.r == route.corner.r &&\n       route.finish.c == route.corner.c\
    \ &&\n       zeros(route.start, route.corner, route.finish) == maximum);\n   \
    \ int start = ri(n), steps = ri(25);\n    std::vector<int> values(n, -9999);\n\
    \    values[start] = 0;\n    for (int t = 0; t < steps; ++t) {\n      std::vector<int>\
    \ next(n, -9999);\n      for (int i = 0; i < n; ++i) {\n        if (values[i]\
    \ > -9999) {\n          for (int j = 0; j < n; ++j) {\n            if (i == j\
    \ || near(i, j, w)) {\n              next[j] = std::max(next[j], values[i] + gain[j\
    \ / w][j % w]);\n            }\n          }\n        }\n      }\n      values\
    \ = std::move(next);\n    }\n    ck(stay_or_step_reward_tour(gain, {start / w,\
    \ start % w}, steps) ==\n       *std::max_element(values.begin(), values.end()));\n\
    \    int s = ri(n), t = ri(n), k = 1 + ri(5);\n    Bits maze(h, std::string(w,\
    \ '.'));\n    for (auto &row : maze) {\n      for (char &x : row) {\n        x\
    \ = \"#..!\"[ri(4)];\n      }\n    }\n    maze[s / w][s % w] = maze[t / w][t %\
    \ w] = '.';\n    Cell ss{s / w, s % w}, tt{t / w, t % w};\n    auto reflect =\
    \ mountable_mirror_route(maze, ss, tt);\n    const int inf = 9999;\n    std::vector<int>\
    \ dist(4 * n, inf);\n    for (int d = 0; d < 4; ++d) {\n      dist[4 * s + d]\
    \ = 0;\n    }\n    for (int iter = 0; iter < 4 * n; ++iter) {\n      for (int\
    \ i = 0; i < n; ++i) {\n        for (int d = 0; d < 4; ++d) {\n          if (dist[4\
    \ * i + d] < inf) {\n            for (int nd = 0; nd < 4; ++nd) {\n          \
    \    if (nd != d && (maze[i / w][i % w] != '!' || nd == (d + 2) % 4)) {\n    \
    \            continue;\n              }\n              int r = i / w + dr[nd],\
    \ c = i % w + dc[nd];\n              if (!inside(r, c) || maze[r][c] == '#') {\n\
    \                continue;\n              }\n              int &di = dist[4 *\
    \ (r * w + c) + nd];\n              di = std::min(di, dist[4 * i + d] + (nd !=\
    \ d));\n            }\n          }\n        }\n      }\n    }\n    int minmir\
    \ = *std::min_element(dist.begin() + 4 * t, dist.begin() + 4 * t + 4);\n    ck(bool(reflect)\
    \ == (minmir < inf));\n    auto straight = [&](Cell from, Cell to) {\n      if\
    \ (from.r != to.r && from.c != to.c) {\n        return false;\n      }\n     \
    \ int y = (to.r > from.r) - (to.r < from.r), x = (to.c > from.c) - (to.c < from.c);\n\
    \      while (from != to) {\n        from.r += y;\n        from.c += x;\n    \
    \    if (maze[from.r][from.c] == '#') {\n          return false;\n        }\n\
    \      }\n      return true;\n    };\n    if (reflect) {\n      ck(int(reflect->size())\
    \ == minmir);\n      Cell p = ss;\n      for (Cell m : *reflect) {\n        ck(maze[m.r][m.c]\
    \ == '!' && straight(p, m));\n        p = m;\n      }\n      ck(straight(p, tt));\n\
    \    }\n    for (auto &row : maze) {\n      for (char &x : row) {\n        if\
    \ (x == '!') {\n          x = '.';\n        }\n      }\n    }\n    auto stops\
    \ = capped_straight_stroke_route(maze, ss, tt, k);\n    std::vector<int> bestdist(n,\
    \ inf);\n    bestdist[s] = 0;\n    std::queue<int> tasks;\n    tasks.push(s);\n\
    \    while (!tasks.empty()) {\n      int i = tasks.front();\n      tasks.pop();\n\
    \      for (int d = 0; d < 4; ++d) {\n        for (int l = 1; l <= k; ++l) {\n\
    \          int r = i / w + dr[d] * l, c = i % w + dc[d] * l;\n          if (!inside(r,\
    \ c) || maze[r][c] == '#') {\n            break;\n          }\n          int j\
    \ = r * w + c;\n          if (bestdist[j] == inf) {\n            bestdist[j] =\
    \ bestdist[i] + 1;\n            tasks.push(j);\n          }\n        }\n     \
    \ }\n    }\n    ck(bool(stops) == (bestdist[t] < inf));\n    if (stops) {\n  \
    \    ck(int(stops->size()) == bestdist[t] + 1 && stops->front() == ss && stops->back()\
    \ == tt);\n      for (std::size_t i = 1; i < stops->size(); ++i) {\n        auto\
    \ [y, x] = (*stops)[i];\n        auto p = (*stops)[i - 1];\n        ck((abs(y\
    \ - p.r) + abs(x - p.c) <= k) && straight(p, {y, x}));\n      }\n    }\n  }\n\
    }\nvoid simulations() {\n  std::mt19937 rng(251399);\n  auto ri = [&](int k) {\
    \ return static_cast<int>(rng() % k); };\n  for (int rep = 0; rep < 900; ++rep)\
    \ {\n    int h = 1 + ri(5), w = 1 + ri(5), n = h * w;\n    Matrix ice(h, std::vector<std::int32_t>(w));\n\
    \    for (auto &row : ice) {\n      for (auto &x : row) {\n        x = ri(4) ?\
    \ ri(11) : 0;\n      }\n    }\n    auto actual = iceberg_split_year(ice);\n  \
    \  std::optional<std::int64_t> expected;\n    for (int t = 0;; ++t) {\n      std::vector<bool>\
    \ seen(n);\n      int comps = 0;\n      for (int i = 0; i < n; ++i) {\n      \
    \  if (ice[i / w][i % w] && !seen[i]) {\n          std::vector<int> group{i};\n\
    \          ++comps;\n          seen[i] = true;\n          while (!group.empty())\
    \ {\n            int u = group.back();\n            group.pop_back();\n      \
    \      for (int j = 0; j < n; ++j) {\n              if (ice[j / w][j % w] && !seen[j]\
    \ && near(u, j, w)) {\n                seen[j] = true;\n                group.push_back(j);\n\
    \              }\n            }\n          }\n        }\n      }\n      if (!comps)\
    \ {\n        break;\n      }\n      if (comps > 1) {\n        expected = t;\n\
    \        break;\n      }\n      Matrix next = ice;\n      for (int i = 0; i <\
    \ h; ++i) {\n        for (int j = 0; j < w; ++j) {\n          if (ice[i][j]) {\n\
    \            int water = 4;\n            for (int p = 0; p < n; ++p) {\n     \
    \         if (ice[p / w][p % w] && near(p, i * w + j, w)) {\n                --water;\n\
    \              }\n            }\n            next[i][j] = std::max(0, ice[i][j]\
    \ - water);\n          }\n        }\n      }\n      ice = std::move(next);\n \
    \   }\n    ck(actual == expected);\n    Bits cave(h, std::string(w, '0'));\n \
    \   for (int j = 0; j < w; ++j) {\n      int height = ri(h + 1);\n      for (int\
    \ i = h - height; i < h; ++i) {\n        cave[i][j] = '1';\n      }\n    }\n \
    \   std::vector<int> shot;\n    for (int i = ri(8); i > 0; --i) {\n      shot.push_back(ri(h));\n\
    \    }\n    Bits board = cave;\n    bool left = true, valid = true;\n    for (int\
    \ y : shot) {\n      int x = -1;\n      for (int t = 0; t < w; ++t) {\n      \
    \  int j = left ? t : w - 1 - t;\n        if (board[y][j] == '1') {\n        \
    \  x = j;\n          break;\n        }\n      }\n      left = !left;\n      if\
    \ (x < 0) {\n        continue;\n      }\n      board[y][x] = '0';\n      std::vector<bool>\
    \ seen(n);\n      std::vector<std::vector<int>> floating;\n      for (int u =\
    \ 0; u < n; ++u) {\n        if (board[u / w][u % w] == '1' && !seen[u]) {\n  \
    \        std::vector<int> group{u};\n          seen[u] = true;\n          bool\
    \ floor = false;\n          for (std::size_t k = 0; k < group.size(); ++k) {\n\
    \            int v = group[k];\n            floor |= v / w == h - 1;\n       \
    \     for (int j = 0; j < n; ++j) {\n              if (!seen[j] && near(v, j,\
    \ w) && board[j / w][j % w] == '1') {\n                seen[j] = true;\n     \
    \           group.push_back(j);\n              }\n            }\n          }\n\
    \          if (!floor) {\n            floating.push_back(group);\n          }\n\
    \        }\n      }\n      if (floating.size() > 1) {\n        valid = false;\n\
    \        break;\n      }\n      if (floating.empty()) {\n        continue;\n \
    \     }\n      auto cells = floating[0];\n      for (auto v : cells) {\n     \
    \   board[v / w][v % w] = '0';\n      }\n      for (;;) {\n        bool free =\
    \ true;\n        for (auto u : cells) {\n          if (u / w + 1 >= h || board[u\
    \ / w + 1][u % w] == '1') {\n            free = false;\n          }\n        }\n\
    \        if (!free) {\n          break;\n        }\n        for (int &u : cells)\
    \ {\n          u += w;\n        }\n      }\n      for (auto v : cells) {\n   \
    \     board[v / w][v % w] = '1';\n      }\n    }\n    bool rejected = false;\n\
    \    try {\n      auto result = broken_mineral_cave(cave, shot);\n      ck(valid\
    \ && board == result);\n    } catch (const std::invalid_argument &) {\n      rejected\
    \ = true;\n    }\n    ck(rejected != valid);\n    int power = ri(4), side = 1\
    \ << power;\n    Matrix initial(side, std::vector<std::int32_t>(side));\n    for\
    \ (auto &row : initial) {\n      for (auto &x : row) {\n        x = ri(5);\n \
    \     }\n    }\n    std::vector<int> sequence;\n    for (int i = ri(5); i > 0;\
    \ --i) {\n      sequence.push_back(ri(power + 1));\n    }\n    auto form = ice_block_firestorm(initial,\
    \ sequence);\n    auto brute = initial;\n    for (int lev : sequence) {\n    \
    \  int b = 1 << lev;\n      for (int r = 0; r < side; r += b) {\n        for (int\
    \ c = 0; c < side; c += b) {\n          for (int i = 0; i < b; ++i) {\n      \
    \      for (int j = i + 1; j < b; ++j) {\n              std::swap(brute[r + i][c\
    \ + j], brute[r + j][c + i]);\n            }\n          }\n          for (int\
    \ i = 0; i < b; ++i) {\n            std::reverse(brute[r + i].begin() + c, brute[r\
    \ + i].begin() + c + b);\n          }\n        }\n      }\n      auto old = brute;\n\
    \      for (int i = 0; i < side; ++i) {\n        for (int j = 0; j < side; ++j)\
    \ {\n          if (old[i][j] > 0) {\n            int count = 0;\n            for\
    \ (int v = 0; v < side * side; ++v) {\n              if (near(v, i * side + j,\
    \ side) && old[v / side][v % side] > 0) {\n                ++count;\n        \
    \      }\n            }\n            if (count < 3) {\n              --brute[i][j];\n\
    \            }\n          }\n        }\n      }\n    }\n    std::int64_t sum =\
    \ 0;\n    for (auto &row : brute) {\n      for (int x : row) {\n        sum +=\
    \ x;\n      }\n    }\n    ck(form.board == brute && form.total == sum);\n    int\
    \ largest = 0;\n    std::vector<bool> marked(side * side);\n    for (int i = 0;\
    \ i < side * side; ++i) {\n      if (!marked[i] && brute[i / side][i % side])\
    \ {\n        std::vector<int> cells{i};\n        marked[i] = true;\n        for\
    \ (std::size_t j = 0; j < cells.size(); ++j) {\n          for (int k = 0; k <\
    \ side * side; ++k) {\n            if (!marked[k] && brute[k / side][k % side]\
    \ && near(k, cells[j], side)) {\n              marked[k] = true;\n           \
    \   cells.push_back(k);\n            }\n          }\n        }\n        largest\
    \ = std::max(largest, int(cells.size()));\n      }\n    }\n    ck(form.largest\
    \ == largest);\n  }\n  ck(iceberg_split_year({{2147483647, 200000000, 2147483647}})\
    \ == 100000000);\n}\n} // namespace\nint main() {\n  patterns();\n  simulations();\n\
    \  std::cout << checks << \" checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/TranslatedMaskOverlap.hpp
  - daily/algorithm/ArrowBeltFates.hpp
  - daily/algorithm/GardenBoundarySections.hpp
  - daily/algorithm/CornerProductTrailingZeros.hpp
  - daily/algorithm/StayOrStepRewardTour.hpp
  - daily/algorithm/MountableMirrorRoute.hpp
  - daily/algorithm/CappedStraightStrokeRoute.hpp
  - daily/algorithm/IcebergSplitYear.hpp
  - daily/algorithm/BrokenMineralCave.hpp
  - daily/algorithm/IceBlockFirestorm.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_08.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_08.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_08.cpp
- /library/tests/sequence_grid2_08.cpp.html
title: tests/sequence_grid2_08.cpp
---
