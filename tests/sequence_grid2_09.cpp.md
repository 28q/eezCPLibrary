---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BinaryImageQuadtree.hpp
    title: "\u4E8C\u5024\u306E\u6B63\u65B9\u5F62\u753B\u50CF\u3092\u4E00\u69D8\u56DB\
      \u5206\u6728\u306B\u5727\u7E2E\u30FB\u5C55\u958B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CheckerPatchRepaints.hpp
    title: "\u6307\u5B9A\u5BF8\u6CD5\u306E\u4E00\u9818\u57DF\u3092\u5E02\u677E\u6A21\
      \u69D8\u306B\u3059\u308B\u6700\u5C11\u5857\u308A\u66FF\u3048"
  - icon: ':warning:'
    path: daily/algorithm/ComfortableCowClosure.hpp
    title: "\u56DB\u8FD1\u508D\u306B\u3061\u3087\u3046\u30693\u70B9\u3092\u6301\u3064\
      \u70B9\u306E\u6B20\u640D\u8FD1\u508D\u3092\u53CD\u5FA9\u8FFD\u52A0\u3059\u308B\
      \u9589\u5305"
  - icon: ':warning:'
    path: daily/algorithm/DisjointPaintCoatGains.hpp
    title: "\u91CD\u306A\u3089\u306A\u3044\u9577\u65B9\u5F62\u3092\u9AD8\u3005\u4E8C\
      \u3064\u91CD\u306D\u5857\u308A\u3057\u3066\u3061\u3087\u3046\u3069 K \u5C64\u3092\
      \u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PopulationBorderAveraging.hpp
    title: "\u8FBA\u9078\u629E\u6761\u4EF6\u4ED8\u304D\u9023\u7D50\u6210\u5206\u306E\
      \u5E8A\u5E73\u5747\u7F6E\u63DB\u306E\u53CD\u5FA9"
  - icon: ':warning:'
    path: daily/algorithm/SharedDoorsForTwo.hpp
    title: "\u4E8C\u59CB\u70B9\u304B\u3089\u76E4\u5916\u3078\u306E\u7D4C\u8DEF\u306E\
      \u5171\u6709\u6709\u6599\u30BB\u30EB\u6570\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/SkiWaypointThreshold.hpp
    title: "\u6307\u5B9A\u9802\u70B9\u96C6\u5408\u3092\u9023\u7D50\u3059\u308B\u96A3\
      \u63A5\u7D76\u5BFE\u5DEE\u306E\u6700\u5C0F\u95BE\u5024"
  - icon: ':warning:'
    path: daily/algorithm/SkylineHeightIncreases.hpp
    title: "\u884C\u30FB\u5217\u3054\u3068\u306E\u6700\u5927\u5024\u3092\u4FDD\u3064\
      \u884C\u5217\u306E\u7DCF\u5897\u5206\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/TerritoryExpansionTurns.hpp
    title: "\u901F\u5EA6\u5236\u7D04\u306E\u3042\u308B\u5DE1\u56DE\u591A\u59CB\u70B9\
      BFS\u306B\u3088\u308B\u6700\u7D42\u9818\u57DF\u5272\u5F53"
  - icon: ':warning:'
    path: daily/algorithm/TwoRowClearingDuel.hpp
    title: "\u4E8C\u884C\u683C\u5B50\u306E\u5358\u8ABF\u8DEF\u6D88\u53BB\u30B2\u30FC\
      \u30E0\u306E minimax \u91CD\u307F\u548C"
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
    \ daily/algorithm/BinaryImageQuadtree.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/BinaryImageQuadtree.hpp\"\n#include \"../daily/algorithm/CheckerPatchRepaints.hpp\"\
    \n#include \"../daily/algorithm/SkiWaypointThreshold.hpp\"\n#include \"../daily/algorithm/SharedDoorsForTwo.hpp\"\
    \n#include \"../daily/algorithm/TerritoryExpansionTurns.hpp\"\n#include \"../daily/algorithm/TwoRowClearingDuel.hpp\"\
    \n#include \"../daily/algorithm/SkylineHeightIncreases.hpp\"\n#include \"../daily/algorithm/PopulationBorderAveraging.hpp\"\
    \n#include \"../daily/algorithm/DisjointPaintCoatGains.hpp\"\n#include \"../daily/algorithm/ComfortableCowClosure.hpp\"\
    \n#include <iostream>\n#include <random>\n#include <set>\nusing namespace eez::daily::board;\n\
    namespace {\nint checks = 0;\nvoid ck(bool b) {\n  ++checks;\n  if (!b) {\n  \
    \  std::cerr << \"failed check \" << checks << '\\n';\n    std::abort();\n  }\n\
    }\nbool adj(int u, int v, int w) { return std::abs(u / w - v / w) + std::abs(u\
    \ % w - v % w) == 1; }\nvoid test() {\n  std::mt19937 rng(115823);\n  auto ri\
    \ = [&](int k) { return static_cast<int>(rng() % k); };\n  for (int rep = 0; rep\
    \ < 950; ++rep) {\n    int h = 1 + ri(3), w = 1 + ri(3), n = h * w;\n    Matrix\
    \ scores(h, std::vector<std::int32_t>(w));\n    Bits g(h, std::string(w, '0')),\
    \ doors(h, std::string(w, '.'));\n    for (int v = 0; v < n; ++v) {\n      scores[v\
    \ / w][v % w] = ri(8);\n      g[v / w][v % w] = \"01\"[ri(2)];\n      doors[v\
    \ / w][v % w] = \".*##\"[ri(4)];\n    }\n    int side = 1 << ri(4);\n    Bits\
    \ image(side, std::string(side, '0'));\n    for (auto &r : image) {\n      for\
    \ (auto &x : r) {\n        x = \"01\"[ri(2)];\n      }\n    }\n    auto encode\
    \ = [&](auto &&self, int i, int j, int size) -> std::string {\n      bool homogeneous\
    \ = true;\n      for (int r = i; r < i + size; ++r) {\n        for (int c = j;\
    \ c < j + size; ++c) {\n          if (image[r][c] != image[i][j]) {\n        \
    \    homogeneous = false;\n          }\n        }\n      }\n      if (homogeneous)\
    \ {\n        return std::string(1, image[i][j]);\n      }\n      int k = size\
    \ / 2;\n      return \"(\" + self(self, i, j, k) + self(self, i, j + k, k) + self(self,\
    \ i + k, j, k) +\n             self(self, i + k, j + k, k) + \")\";\n    };\n\
    \    auto code = binary_image_quadtree(image);\n    ck(code == encode(encode,\
    \ 0, 0, side) && expand_binary_image_quadtree(side, code) == image);\n    int\
    \ a = 1 + ri(h), b = 1 + ri(w);\n    auto edit = checker_patch_repaints(g, a,\
    \ b);\n    int best = 100;\n    bool witness = false;\n    for (int i = 0; i <=\
    \ h - a; ++i) {\n      for (int j = 0; j <= w - b; ++j) {\n        for (int color\
    \ = 0; color < 2; ++color) {\n          int cost = 0;\n          for (int r =\
    \ 0; r < a; ++r) {\n            for (int c = 0; c < b; ++c) {\n              cost\
    \ += (g[i + r][j + c] - '0') != ((r + c + color) % 2);\n            }\n      \
    \    }\n          best = std::min(best, cost);\n          if (edit.upper_left\
    \ == Cell{i, j} && edit.first_color - '0' == color &&\n              edit.edits\
    \ == cost) {\n            witness = true;\n          }\n        }\n      }\n \
    \   }\n    ck(witness && edit.edits == best);\n    std::vector<Cell> waypoints;\n\
    \    for (int j = 0; j < n; ++j) {\n      if (ri(3) == 0) {\n        waypoints.push_back({j\
    \ / w, j % w});\n      }\n    }\n    if (!waypoints.empty()) {\n      waypoints.push_back(waypoints[0]);\n\
    \    }\n    int bound = 0;\n    for (; bound < 8; ++bound) {\n      if (waypoints.empty())\
    \ {\n        break;\n      }\n      std::vector<bool> reach(n);\n      reach[waypoints[0].r\
    \ * w + waypoints[0].c] = true;\n      for (int z = 0; z < n; ++z) {\n       \
    \ for (int u = 0; u < n; ++u) {\n          if (reach[u]) {\n            for (int\
    \ v = 0; v < n; ++v) {\n              if (adj(u, v, w) && abs(scores[u / w][u\
    \ % w] - scores[v / w][v % w]) <= bound) {\n                reach[v] = true;\n\
    \              }\n            }\n          }\n        }\n      }\n      if (std::all_of(waypoints.begin(),\
    \ waypoints.end(),\n                      [&](Cell p) { return reach[p.r * w +\
    \ p.c]; })) {\n        break;\n      }\n    }\n    ck(ski_waypoint_threshold(scores,\
    \ waypoints) == bound);\n    int one = ri(n), two = ri(n);\n    doors[one / w][one\
    \ % w] = doors[two / w][two % w] = '.';\n    std::vector<int> ds;\n    for (int\
    \ v = 0; v < n; ++v) {\n      if (doors[v / w][v % w] == '#') {\n        ds.push_back(v);\n\
    \      }\n    }\n    std::optional<int> least;\n    for (int mask = 0; mask <\
    \ (1 << int(ds.size())); ++mask) {\n      auto q = doors;\n      for (int v =\
    \ 0; v < int(ds.size()); ++v) {\n        if (mask >> v & 1) {\n          q[ds[v]\
    \ / w][ds[v] % w] = '.';\n        }\n      }\n      std::vector<bool> can(n);\n\
    \      for (int i = 0; i < n; ++i) {\n        if (q[i / w][i % w] == '.' &&\n\
    \            (i / w == 0 || i / w == h - 1 || i % w == 0 || i % w == w - 1)) {\n\
    \          can[i] = true;\n        }\n      }\n      for (int it = 0; it < n;\
    \ ++it) {\n        for (int u = 0; u < n; ++u) {\n          if (can[u]) {\n  \
    \          for (int v = 0; v < n; ++v) {\n              if (adj(u, v, w) && q[v\
    \ / w][v % w] == '.') {\n                can[v] = true;\n              }\n   \
    \         }\n          }\n        }\n      }\n      int cost = std::popcount(unsigned(mask));\n\
    \      if (can[one] && can[two] && (!least || cost < *least)) {\n        least\
    \ = cost;\n      }\n    }\n    ck(shared_doors_for_two(doors, {one / w, one %\
    \ w}, {two / w, two % w}) == least);\n    int p = 1 + ri(4);\n    std::vector<int>\
    \ speeds(p);\n    for (auto &s : speeds) {\n      s = 1 + ri(5);\n    }\n    Matrix\
    \ owners(h, std::vector<std::int32_t>(w));\n    for (auto &r : owners) {\n   \
    \   for (auto &v : r) {\n        v = ri(8) < 2 ? ri(p) : ri(3) ? -1 : -2;\n  \
    \    }\n    }\n    auto owned = territory_expansion_turns(owners, speeds);\n \
    \   for (int turn = 0; turn < n; ++turn) {\n      bool any = false;\n      for\
    \ (int who = 0; who < p; ++who) {\n        for (int z = 0; z < speeds[who]; ++z)\
    \ {\n          auto old = owners;\n          for (int v = 0; v < n; ++v) {\n \
    \           if (old[v / w][v % w] == -1) {\n              for (int u = 0; u <\
    \ n; ++u) {\n                if (adj(u, v, w) && old[u / w][u % w] == who) {\n\
    \                  owners[v / w][v % w] = who;\n                  any = true;\n\
    \                  break;\n                }\n              }\n            }\n\
    \          }\n        }\n      }\n      if (!any) {\n        break;\n      }\n\
    \    }\n    std::vector<int> counts(p);\n    for (auto &r : owners) {\n      for\
    \ (int v : r) {\n        if (v >= 0) {\n          ++counts[v];\n        }\n  \
    \    }\n    }\n    ck(owned.owner == owners && owned.counts == counts);\n    int\
    \ m = 1 + ri(9);\n    Matrix two_rows(2, std::vector<std::int32_t>(m));\n    for\
    \ (auto &r : two_rows) {\n      for (auto &x : r) {\n        x = ri(10);\n   \
    \   }\n    }\n    auto game = two_row_clearing_duel(two_rows);\n    int minimax\
    \ = 999, attained = -1, second = -1;\n    for (int u = 0; u < m; ++u) {\n    \
    \  int maximum = -1;\n      for (int v = 0; v < m; ++v) {\n        int val = 0;\n\
    \        for (int j = 0; j <= v; ++j) {\n          if (j > u) {\n            val\
    \ += two_rows[0][j];\n          }\n        }\n        for (int j = v; j < m; ++j)\
    \ {\n          if (j < u) {\n            val += two_rows[1][j];\n          }\n\
    \        }\n        maximum = std::max(maximum, val);\n        if (u == game.first_down\
    \ && v == game.second_down) {\n          second = val;\n        }\n      }\n \
    \     minimax = std::min(minimax, maximum);\n      if (u == game.first_down) {\n\
    \        attained = maximum;\n      }\n    }\n    ck(minimax == attained && attained\
    \ == second && second == game.second_score);\n    auto skyline = skyline_height_increases(scores);\n\
    \    auto signature = [&](const Matrix &mat) {\n      std::vector<int> row(h,\
    \ -20), col(w, -20);\n      for (int i = 0; i < h; ++i) {\n        for (int j\
    \ = 0; j < w; ++j) {\n          row[i] = std::max(row[i], mat[i][j]);\n      \
    \    col[j] = std::max(col[j], mat[i][j]);\n        }\n      }\n      return std::pair{row,\
    \ col};\n    };\n    auto sig = signature(scores);\n    int rise = 0;\n    for\
    \ (int i = 0; i < h; ++i) {\n      for (int j = 0; j < w; ++j) {\n        auto\
    \ mat = scores;\n        while (true) {\n          ++mat[i][j];\n          if\
    \ (signature(mat) != sig) {\n            break;\n          }\n        }\n    \
    \    --mat[i][j];\n        rise += mat[i][j] - scores[i][j];\n        ck(mat[i][j]\
    \ == skyline.board[i][j]);\n      }\n    }\n    ck(skyline.total_increase == rise\
    \ && signature(skyline.board) == sig);\n    int low = 1 + ri(7), high = low +\
    \ ri(5);\n    auto population = population_border_averaging(scores, low, high);\n\
    \    auto city = scores;\n    int days = 0;\n    for (;; ++days) {\n      std::vector<std::vector<bool>>\
    \ edge(n, std::vector<bool>(n));\n      for (int i = 0; i < n; ++i) {\n      \
    \  for (int j = 0; j < n; ++j) {\n          int d = std::abs(city[i / w][i % w]\
    \ - city[j / w][j % w]);\n          edge[i][j] = i == j || (adj(i, j, w) && low\
    \ <= d && d <= high);\n        }\n      }\n      for (int k = 0; k < n; ++k) {\n\
    \        for (int i = 0; i < n; ++i) {\n          for (int j = 0; j < n; ++j)\
    \ {\n            edge[i][j] = edge[i][j] || (edge[i][k] && edge[k][j]);\n    \
    \      }\n        }\n      }\n      auto next = city;\n      for (int v = 0; v\
    \ < n; ++v) {\n        int sum = 0, qty = 0;\n        for (int u = 0; u < n; ++u)\
    \ {\n          if (edge[v][u]) {\n            sum += city[u / w][u % w];\n   \
    \         ++qty;\n          }\n        }\n        next[v / w][v % w] = sum / qty;\n\
    \      }\n      if (next == city) {\n        break;\n      }\n      city = std::move(next);\n\
    \    }\n    ck(population.days == days && population.board == city);\n    int\
    \ want = ri(5);\n    std::vector<int> boxes{0};\n    for (int y = 0; y < h; ++y)\
    \ {\n      for (int yy = y + 1; yy <= h; ++yy) {\n        for (int x = 0; x <\
    \ w; ++x) {\n          for (int xx = x + 1; xx <= w; ++xx) {\n            int\
    \ mask = 0;\n            for (int i = y; i < yy; ++i) {\n              for (int\
    \ j = x; j < xx; ++j) {\n                mask |= 1 << (i * w + j);\n         \
    \     }\n            }\n            boxes.push_back(mask);\n          }\n    \
    \    }\n      }\n    }\n    auto amount = [&](int mask) {\n      int exact = 0;\n\
    \      for (int i = 0; i < n; ++i) {\n        exact += scores[i / w][i % w] +\
    \ ((mask >> i) & 1) == want;\n      }\n      return exact;\n    };\n    auto painted\
    \ = disjoint_paint_coat_gains(scores, want);\n    int maximum = 0;\n    for (int\
    \ i : boxes) {\n      for (int j : boxes) {\n        if (!(i & j)) {\n       \
    \   maximum = std::max(maximum, amount(i | j));\n        }\n      }\n    }\n \
    \   int covered = 0;\n    for (auto r : painted.rectangles) {\n      ck(r.top\
    \ >= 0 && r.left >= 0 && r.bottom <= h && r.right <= w && r.top < r.bottom &&\n\
    \         r.left < r.right);\n      for (int i = r.top; i < r.bottom; ++i) {\n\
    \        for (int j = r.left; j < r.right; ++j) {\n          ck(!(covered >> (i\
    \ * w + j) & 1));\n          covered |= 1 << (i * w + j);\n        }\n      }\n\
    \    }\n    ck(painted.rectangles.size() <= 2 && maximum == painted.exact_cells\
    \ &&\n       amount(covered) == maximum);\n    std::vector<Cell> request;\n  \
    \  for (int j = 1 + ri(15); j > 0; --j) {\n      request.push_back({ri(5) - 2,\
    \ ri(5) - 2});\n    }\n    auto extra = comfortable_cow_closure(request);\n  \
    \  using Pt = std::pair<int, int>;\n    std::set<Pt> seeds;\n    std::size_t idx\
    \ = 0;\n    for (auto [r, c] : request) {\n      seeds.insert({r, c});\n     \
    \ auto cows = seeds;\n      while (true) {\n        auto prev = cows;\n      \
    \  for (auto [i, j] : prev) {\n          std::set<Pt> free;\n          for (Pt\
    \ p : {Pt{i + 1, j}, Pt{i - 1, j}, Pt{i, j + 1}, Pt{i, j - 1}}) {\n          \
    \  if (!prev.contains(p)) {\n              free.insert(p);\n            }\n  \
    \        }\n          if (free.size() == 1) {\n            cows.insert(*free.begin());\n\
    \          }\n        }\n        if (cows == prev) {\n          break;\n     \
    \   }\n      }\n      ck(cows.size() - seeds.size() == extra[idx++]);\n    }\n\
    \  }\n  {\n    bool error = false;\n    try {\n      (void)expand_binary_image_quadtree(2,\
    \ \"(00)\");\n    } catch (const std::invalid_argument &) {\n      error = true;\n\
    \    }\n    ck(error);\n  }\n  ck(expand_binary_image_quadtree(2, \"(0000)\")\
    \ == Bits({\"00\", \"00\"}));\n}\n} // namespace\nint main() {\n  test();\n  std::cout\
    \ << checks << \" checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/BinaryImageQuadtree.hpp
  - daily/algorithm/CheckerPatchRepaints.hpp
  - daily/algorithm/SkiWaypointThreshold.hpp
  - daily/algorithm/SharedDoorsForTwo.hpp
  - daily/algorithm/TerritoryExpansionTurns.hpp
  - daily/algorithm/TwoRowClearingDuel.hpp
  - daily/algorithm/SkylineHeightIncreases.hpp
  - daily/algorithm/PopulationBorderAveraging.hpp
  - daily/algorithm/DisjointPaintCoatGains.hpp
  - daily/algorithm/ComfortableCowClosure.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_09.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_09.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_09.cpp
- /library/tests/sequence_grid2_09.cpp.html
title: tests/sequence_grid2_09.cpp
---
