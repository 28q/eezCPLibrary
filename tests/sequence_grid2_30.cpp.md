---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ExactExitArrowDesign.hpp
    title: "\u3061\u3087\u3046\u3069K\u500B\u306E\u51FA\u767A\u30DE\u30B9\u304C\u76E4\
      \u5916\u306B\u629C\u3051\u308B\u77E2\u5370\u76E4\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IncreasingSpiralShortcuts.hpp
    title: "\u6642\u8A08\u56DE\u308A\u306E\u87BA\u65CB\u756A\u53F7\u3092\u5897\u52A0\
      \u3055\u305B\u306A\u304C\u3089\u6307\u5B9A\u624B\u6570\u3067\u4E2D\u592E\u3078\
      \u5230\u9054"
  - icon: ':warning:'
    path: daily/algorithm/OneClickMineLayout.hpp
    title: "\u4E00\u5EA6\u306E\u30AF\u30EA\u30C3\u30AF\u3067\u3059\u3079\u3066\u306E\
      \u5B89\u5168\u30DE\u30B9\u304C\u958B\u304F\u76E4\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RecedingCavePaddling.hpp
    title: "\u6C34\u4F4D\u304C\u4E0B\u304C\u308B\u6D1E\u7A9F\u3067\u6F15\u3050\u30FB\
      \u5F15\u304F\u3092\u5207\u308A\u66FF\u3048\u308B\u6700\u77ED\u8131\u51FA\u6642\
      \u9593"
  - icon: ':warning:'
    path: daily/algorithm/RoundedDiskRasterGap.hpp
    title: "\u5186\u76E4\u3092\u8DDD\u96E2\u4E38\u3081\u3068\u5186\u5468\u306E\u91CD\
      \u306D\u63CF\u304D\u3067\u63CF\u3044\u305F\u3068\u304D\u306E\u5DEE\u5206\u753B\
      \u7D20\u6570"
  - icon: ':warning:'
    path: daily/algorithm/ShortestMazeLoot.hpp
    title: "\u51FA\u53E3\u307E\u3067\u306E\u6700\u5C0F\u6B69\u6570\u3092\u4FDD\u3063\
      \u305F\u307E\u307E\u62FE\u3048\u308B\u5831\u916C\u3092\u6700\u5927\u5316\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/StackedFilledTriangles.hpp
    title: "\u571F\u53F0\u306B\u3064\u306A\u304C\u308B\u7DD1\u306E\u4E09\u89D2\u5F62\
      \u3092\u3061\u3087\u3046\u3069K\u6BB5\u7A4D\u3093\u3060\u6700\u5927\u9762\u7A4D"
  - icon: ':warning:'
    path: daily/algorithm/TimedIntersectionCorners.hpp
    title: "\u5404\u4EA4\u5DEE\u70B9\u306E\u56DB\u9685\u3092\u6B69\u9053\u3068\u6642\
      \u5DEE\u4FE1\u53F7\u3067\u7D50\u3076\u6700\u77ED\u5230\u7740\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/TwoByTwoPatternTiling.hpp
    title: "\u6307\u5B9A\u30BB\u30EB\u3092\u91CD\u306A\u3089\u306A\u30442\xD72\u30BF\
      \u30A4\u30EB\u3060\u3051\u3067\u6B63\u78BA\u306B\u8986\u3046"
  - icon: ':warning:'
    path: daily/algorithm/WeightedWordSubgridDensity.hpp
    title: "\u76E4\u4E0A\u306E\u8F9E\u66F8\u8A9E\u306E\u7DCF\u9577\u3092\u534A\u5468\
      \u9577\u3067\u5272\u3063\u305F\u5BC6\u5EA6\u304C\u6700\u5927\u306E\u77E9\u5F62"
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
    \ daily/algorithm/TimedIntersectionCorners.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/TimedIntersectionCorners.hpp\"\n#include \"\
    ../daily/algorithm/RecedingCavePaddling.hpp\"\n#include \"../daily/algorithm/TwoByTwoPatternTiling.hpp\"\
    \n#include \"../daily/algorithm/OneClickMineLayout.hpp\"\n#include \"../daily/algorithm/IncreasingSpiralShortcuts.hpp\"\
    \n#include \"../daily/algorithm/RoundedDiskRasterGap.hpp\"\n#include \"../daily/algorithm/ExactExitArrowDesign.hpp\"\
    \n#include \"../daily/algorithm/ShortestMazeLoot.hpp\"\n#include \"../daily/algorithm/WeightedWordSubgridDensity.hpp\"\
    \n#include \"../daily/algorithm/StackedFilledTriangles.hpp\"\n#include <iostream>\n\
    #include <cmath>\n#include <random>\n#include <set>\nusing namespace eez::daily::board;\n\
    namespace {\nint checks = 0;\nvoid ck(bool b) {\n  if (!b) {\n    throw std::logic_error(\"\
    case \" + std::to_string(checks));\n  }\n  ++checks;\n}\nstd::mt19937 rng(30123);\n\
    int rd(int n) { return rng() % n; }\nvoid timing() {\n  for (int it = 0; it <\
    \ 800; ++it) {\n    int h = 1 + rd(3), w = 1 + rd(3), H = 2 * h, W = 2 * w;\n\
    \    std::vector<std::vector<CornerSignal>> g(h, std::vector<CornerSignal>(w));\n\
    \    for (auto &row : g) {\n      for (auto &s : row) {\n        s = {1 + rd(6),\
    \ 1 + rd(6), rd(20) - 10};\n      }\n    }\n    std::vector<std::vector<bool>>\
    \ reach(150, std::vector<bool>(H * W));\n    reach[0][(H - 1) * W] = true;\n \
    \   int ans = -1;\n    for (int t = 0; t < 147 && ans < 0; ++t) {\n      if (reach[t][W\
    \ - 1]) {\n        ans = t;\n        break;\n      }\n      for (int i = 0; i\
    \ < H * W; ++i) {\n        if (reach[t][i]) {\n          reach[t + 1][i] = true;\n\
    \          int r = i / W, c = i % W;\n          for (int d = 0; d < 4; ++d) {\n\
    \            int y = r + detail::dr[d], x = c + detail::dc[d];\n            if\
    \ (y < 0 || x < 0 || y >= H || x >= W) {\n              continue;\n          \
    \  }\n            int j = y * W + x;\n            if (y / 2 != r / 2 || x / 2\
    \ != c / 2) {\n              reach[t + 2][j] = true;\n              continue;\n\
    \            }\n            auto z = g[r / 2][c / 2];\n            int start =\
    \ z.phase;\n            while (start > t) {\n              start -= z.north_south\
    \ + z.east_west;\n            }\n            while (start + z.north_south + z.east_west\
    \ <= t) {\n              start += z.north_south + z.east_west;\n            }\n\
    \            bool ns = t < start + z.north_south;\n            if (ns == (y !=\
    \ r)) {\n              reach[t + 1][j] = true;\n            }\n          }\n \
    \       }\n      }\n    }\n    ck(ans == timed_intersection_corners(g));\n  }\n\
    \  for (int it = 0; it < 250; ++it) {\n    int h = 1 + rd(3), w = 1 + rd(3), n\
    \ = h * w, water = rd(91);\n    Matrix f(h, std::vector<int>(w)), ceil = f;\n\
    \    for (int i = 0; i < n; ++i) {\n      f[i / w][i % w] = rd(81);\n      ceil[i\
    \ / w][i % w] = f[i / w][i % w] + 50 + rd(101);\n    }\n    ceil[0][0] = std::max(ceil[0][0],\
    \ water + 50);\n    std::vector<std::vector<bool>> reach(1100, std::vector<bool>(n));\n\
    \    reach[0][0] = true;\n    auto legal = [&](int i, int j, int level) {\n  \
    \    return ceil[i / w][i % w] - f[j / w][j % w] >= 50 &&\n             ceil[j\
    \ / w][j % w] - f[i / w][i % w] >= 50 &&\n             ceil[j / w][j % w] - f[j\
    \ / w][j % w] >= 50 && ceil[j / w][j % w] - level >= 50;\n    };\n    auto neighbors\
    \ = [&](int i, auto fn) {\n      for (int j = 0; j < n; ++j) {\n        if (std::abs(i\
    \ / w - j / w) + std::abs(i % w - j % w) == 1) {\n          fn(j);\n        }\n\
    \      }\n    };\n    for (int step = 0; step < n; ++step) {\n      for (int i\
    \ = 0; i < n; ++i) {\n        if (reach[0][i]) {\n          neighbors(i, [&](int\
    \ j) {\n            if (legal(i, j, water)) {\n              reach[0][j] = true;\n\
    \            }\n          });\n        }\n      }\n    }\n    int ans = -1;\n\
    \    for (int t = 0; t < 990; ++t) {\n      if (reach[t][n - 1]) {\n        ans\
    \ = t;\n        break;\n      }\n      for (int i = 0; i < n; ++i) {\n       \
    \ if (reach[t][i]) {\n          reach[t + 1][i] = true;\n          neighbors(i,\
    \ [&](int j) {\n            int level = std::max(0, water - t);\n            if\
    \ (legal(i, j, level)) {\n              reach[t + (level - f[i / w][i % w] >=\
    \ 20 ? 10 : 100)][j] = true;\n            }\n          });\n        }\n      }\n\
    \    }\n    auto got = receding_cave_paddling(water, ceil, f);\n    ck(got.value_or(-1)\
    \ == ans);\n  }\n}\nbool click_grid(const Bits &a, int i) {\n  int h = a.size(),\
    \ w = a[0].size(), n = h * w;\n  unsigned long long seen = 0;\n  std::vector<int>\
    \ q{i};\n  seen |= 1ULL << i;\n  for (std::size_t t = 0; t < q.size(); ++t) {\n\
    \    int x = q[t];\n    std::vector<int> near;\n    bool zero = true;\n    for\
    \ (int j = 0; j < n; ++j) {\n      if (std::max(std::abs(j / w - x / w), std::abs(j\
    \ % w - x % w)) <= 1) {\n        near.push_back(j);\n        if (a[j / w][j %\
    \ w] == '*') {\n          zero = false;\n        }\n      }\n    }\n    if (zero)\
    \ {\n      for (int j : near) {\n        if (!(seen >> j & 1ULL)) {\n        \
    \  seen |= 1ULL << j;\n          q.push_back(j);\n        }\n      }\n    }\n\
    \  }\n  for (int j = 0; j < n; ++j) {\n    if ((a[j / w][j % w] == '*') == bool(seen\
    \ >> j & 1ULL)) {\n      return false;\n    }\n  }\n  return true;\n}\nvoid constructive()\
    \ {\n  for (int h = 1; h <= 4; ++h) {\n    for (int w = 1; w <= 4; ++w) {\n  \
    \    int n = h * w;\n      std::vector<bool> mine(n), tile(1U << n);\n      tile[0]\
    \ = true;\n      for (int r = 0; r + 1 < h; ++r) {\n        for (int c = 0; c\
    \ + 1 < w; ++c) {\n          int mask = (3 | (3 << w)) << (r * w + c);\n     \
    \     for (int u = (1 << n) - 1; u >= 0; --u) {\n            if (tile[u] && !(u\
    \ & mask)) {\n              tile[u | mask] = true;\n            }\n          }\n\
    \        }\n      }\n      for (int m = 0; m < (1 << n); ++m) {\n        Bits\
    \ b(h, std::string(w, '0')), mmap(h, std::string(w, '.'));\n        for (int i\
    \ = 0; i < n; ++i) {\n          if ((m >> i) & 1) {\n            b[i / w][i %\
    \ w] = '1';\n            mmap[i / w][i % w] = '*';\n          }\n        }\n \
    \       auto t = two_by_two_pattern_tiling(b);\n        ck(bool(t) == tile[m]);\n\
    \        if (t) {\n          int used = 0;\n          for (auto [r, c] : *t) {\n\
    \            int f = (3 | (3 << w)) << (r * w + c);\n            ck(!(used & f));\n\
    \            used |= f;\n          }\n          ck(used == m);\n        }\n  \
    \      int num = std::popcount(unsigned(m));\n        if (num < n && !mine[num])\
    \ {\n          for (int i = 0; i < n; ++i) {\n            if (!(m >> i & 1) &&\
    \ click_grid(mmap, i)) {\n              mine[num] = true;\n              break;\n\
    \            }\n          }\n        }\n      }\n      for (int m = 0; m < n;\
    \ ++m) {\n        auto p = one_click_mine_layout(h, w, m);\n        ck(bool(p)\
    \ == mine[m]);\n        if (p) {\n          int cnt = 0;\n          for (auto\
    \ &r : *p) {\n            cnt += std::count(r.begin(), r.end(), '*');\n      \
    \    }\n          ck(cnt == m && click_grid(*p, 0));\n        }\n      }\n   \
    \ }\n  }\n  for (int h = 1; h <= 6; ++h) {\n    for (int w = 1; w <= 7; ++w) {\n\
    \      for (int k = 0; k <= h * w; ++k) {\n        auto a = exact_exit_arrow_design(h,\
    \ w, k);\n        if (!a) {\n          ck(h * w - k == 1);\n          continue;\n\
    \        }\n        int escapes = 0;\n        for (int i = 0; i < h * w; ++i)\
    \ {\n          int r = i / w, c = i % w;\n          for (int j = 0; j <= h * w\
    \ && r >= 0 && c >= 0 && r < h && c < w; ++j) {\n            auto d = std::string(\"\
    NESW\").find((*a)[r][c]);\n            ck(d < 4);\n            r += detail::dr[d];\n\
    \            c += detail::dc[d];\n          }\n          escapes += r < 0 || c\
    \ < 0 || r >= h || c >= w;\n        }\n        ck(escapes == k);\n      }\n  \
    \  }\n  }\n}\nvoid spirals() {\n  for (int n = 1; n <= 15; n += 2) {\n    int\
    \ N = n * n;\n    Matrix a(n, std::vector<int>(n, -1));\n    std::vector<Cell>\
    \ coord(N + 1);\n    int y = 0, x = 0, d = 1;\n    for (int i = 1; i <= N; ++i)\
    \ {\n      coord[i] = {y, x};\n      a[y][x] = i;\n      int r = y + detail::dr[d],\
    \ c = x + detail::dc[d];\n      if (r < 0 || c < 0 || r >= n || c >= n || a[r][c]\
    \ != -1) {\n        d = (d + 1) % 4;\n      }\n      y += detail::dr[d];\n   \
    \   x += detail::dc[d];\n    }\n    std::vector<std::vector<bool>> dp(N + 1, std::vector<bool>(N\
    \ + 1));\n    dp[1][0] = true;\n    for (int i = 1; i <= N; ++i) {\n      for\
    \ (int k = 0; k < N; ++k) {\n        if (dp[i][k]) {\n          for (int dir =\
    \ 0; dir < 4; ++dir) {\n            int r = coord[i].r + detail::dr[dir], c =\
    \ coord[i].c + detail::dc[dir];\n            if (r >= 0 && c >= 0 && r < n &&\
    \ c < n && a[r][c] > i) {\n              dp[a[r][c]][k + 1] = true;\n        \
    \    }\n          }\n        }\n      }\n    }\n    for (int k = 0; k <= N; ++k)\
    \ {\n      auto ans = increasing_spiral_shortcuts(n, k);\n      ck(bool(ans) ==\
    \ dp[N][k]);\n      if (ans) {\n        int prev = 0, dist = N - 1;\n        for\
    \ (auto [u, v] : *ans) {\n          ck(u >= prev && v > u &&\n             std::abs(coord[u].r\
    \ - coord[v].r) + std::abs(coord[u].c - coord[v].c) == 1);\n          dist -=\
    \ v - u - 1;\n          prev = v;\n        }\n        ck(dist == k);\n      }\n\
    \    }\n  }\n  for (int R = 0; R <= 90; ++R) {\n    std::set<std::pair<int, int>>\
    \ wrong;\n    for (int r = 0; r <= R; ++r) {\n      for (int x = -r; x <= r; ++x)\
    \ {\n        int y = std::lround(std::sqrt(r * r - x * x));\n        wrong.emplace(x,\
    \ y);\n        wrong.emplace(x, -y);\n        wrong.emplace(y, x);\n        wrong.emplace(-y,\
    \ x);\n      }\n    }\n    int diff = 0;\n    for (int i = -R; i <= R; ++i) {\n\
    \      for (int j = -R; j <= R; ++j) {\n        diff += bool(wrong.count({i, j}))\
    \ != (std::lround(std::hypot(i, j)) <= R);\n      }\n    }\n    ck(rounded_disk_raster_gap(R)\
    \ == diff);\n  }\n}\nvoid loads() {\n  for (int it = 0; it < 700; ++it) {\n  \
    \  int h = 1 + rd(3), w = 1 + rd(3), n = h * w, s = rd(n), g = rd(n);\n    Matrix\
    \ a(h, std::vector<int>(w));\n    for (auto &r : a) {\n      for (int &v : r)\
    \ {\n        v = rd(7) - 1;\n      }\n    }\n    a[s / w][s % w] = rd(5);\n  \
    \  a[g / w][g % w] = rd(5);\n    int mind = 100, best = -1;\n    auto f = [&](auto\
    \ &&self, int i, int used, int val, int d) -> void {\n      if (i == g) {\n  \
    \      if (d < mind) {\n          mind = d;\n          best = val;\n        }\
    \ else if (d == mind) {\n          best = std::max(best, val);\n        }\n  \
    \      return;\n      }\n      if (d >= mind) {\n        return;\n      }\n  \
    \    for (int j = 0; j < n; ++j) {\n        if (!(used >> j & 1) && a[j / w][j\
    \ % w] >= 0 &&\n            std::abs(j / w - i / w) + std::abs(j % w - i % w)\
    \ == 1) {\n          self(self, j, used | 1 << j, val + a[j / w][j % w], d + 1);\n\
    \        }\n      }\n    };\n    f(f, s, 1 << s, a[s / w][s % w], 0);\n    auto\
    \ v = shortest_maze_loot(a, {s / w, s % w}, {g / w, g % w});\n    ck(bool(v) ==\
    \ (mind != 100));\n    if (v) {\n      std::int64_t sum = 0;\n      for (auto\
    \ p : v->path) {\n        sum += a[p.r][p.c];\n      }\n      ck(v->steps == mind\
    \ && v->reward == best && sum == best && int(v->path.size()) == mind + 1);\n \
    \   }\n  }\n  for (int it = 0; it < 500; ++it) {\n    int h = 1 + rd(4), w = 1\
    \ + rd(4);\n    Bits a(h, std::string(w, 'A'));\n    for (auto &r : a) {\n   \
    \   for (char &x : r) {\n        x += rd(3);\n      }\n    }\n    std::set<std::string>\
    \ dict;\n    for (int i = 0; i < 5; ++i) {\n      std::string s(1 + rd(3), 'A');\n\
    \      for (char &x : s) {\n        x += rd(3);\n      }\n      if (rd(2)) {\n\
    \        dict.insert(s);\n      }\n    }\n    std::int64_t num = -1, den = 1,\
    \ count = 0;\n    for (int r = 0; r < h; ++r) {\n      for (int y = r; y < h;\
    \ ++y) {\n        for (int c = 0; c < w; ++c) {\n          for (int v = c; v <\
    \ w; ++v) {\n            int score = 0;\n            for (auto &word : dict) {\n\
    \              for (int yy = r; yy <= y; ++yy) {\n                for (int xx\
    \ = c; xx <= v; ++xx) {\n                  for (int dir = 0; dir < 4; ++dir) {\n\
    \                    bool ok = true;\n                    for (int j = 0; j <\
    \ int(word.size()); ++j) {\n                      int i = yy + j * detail::dr[dir],\
    \ k = xx + j * detail::dc[dir];\n                      if (i < r || i > y || k\
    \ < c || k > v || a[i][k] != word[j]) {\n                        ok = false;\n\
    \                        break;\n                      }\n                   \
    \ }\n                    if (ok) {\n                      score += word.size();\n\
    \                    }\n                  }\n                }\n             \
    \ }\n            }\n            int d = y - r + v - c + 2;\n            if (score\
    \ * den > num * d) {\n              num = score;\n              den = d;\n   \
    \           count = 1;\n            } else if (score * den == num * d) {\n   \
    \           ++count;\n            }\n          }\n        }\n      }\n    }\n\
    \    auto p = weighted_word_subgrid_density(a, {dict.begin(), dict.end()});\n\
    \    ck(p.count == count && p.numerator * den == p.denominator * num &&\n    \
    \   std::gcd(p.numerator, p.denominator) == 1);\n  }\n  for (int it = 0; it <\
    \ 1000; ++it) {\n    int h = 1 + rd(7), w = 1 + rd(6);\n    Bits a(h, std::string(w,\
    \ '0'));\n    for (auto &r : a) {\n      for (char &x : r) {\n        x += rd(3)\
    \ != 0;\n      }\n    }\n    int k = 1 + rd(h), best = 0;\n    auto f = [&](auto\
    \ &&self, int r, int c, int left, int score) -> void {\n      for (int d = 1;\
    \ r + d <= h && c - d + 1 >= 0 && c + d <= w; ++d) {\n        bool ok = true;\n\
    \        for (int x = c - d + 1; x < c + d; ++x) {\n          ok &= a[r + d -\
    \ 1][x] == '1';\n        }\n        if (!ok) {\n          break;\n        }\n\
    \        if (left == 1) {\n          best = std::max(best, score + d * d);\n \
    \       } else {\n          for (int x = c - d + 1; x < c + d; ++x) {\n      \
    \      self(self, r + d, x, left - 1, score + d * d);\n          }\n        }\n\
    \      }\n    };\n    for (int r = 0; r < h; ++r) {\n      for (int c = 0; c <\
    \ w; ++c) {\n        f(f, r, c, k, 0);\n      }\n    }\n    ck(stacked_filled_triangles(a,\
    \ k) == best);\n  }\n}\n} // namespace\nint main() {\n  timing();\n  constructive();\n\
    \  spirals();\n  loads();\n  std::cout << checks << \" independent grid comparisons\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/TimedIntersectionCorners.hpp
  - daily/algorithm/RecedingCavePaddling.hpp
  - daily/algorithm/TwoByTwoPatternTiling.hpp
  - daily/algorithm/OneClickMineLayout.hpp
  - daily/algorithm/IncreasingSpiralShortcuts.hpp
  - daily/algorithm/RoundedDiskRasterGap.hpp
  - daily/algorithm/ExactExitArrowDesign.hpp
  - daily/algorithm/ShortestMazeLoot.hpp
  - daily/algorithm/WeightedWordSubgridDensity.hpp
  - daily/algorithm/StackedFilledTriangles.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_30.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_30.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_30.cpp
- /library/tests/sequence_grid2_30.cpp.html
title: tests/sequence_grid2_30.cpp
---
