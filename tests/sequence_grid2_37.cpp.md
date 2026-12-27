---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ArrowSlopeHikingTrail.hpp
    title: "\u659C\u9762\u306E\u5411\u304D\u306B\u5F93\u3044\u540C\u3058\u30BB\u30EB\
      \u3092\u4E8C\u5EA6\u8E0F\u307E\u306A\u3044\u6700\u9577\u5C71\u9053\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CollinearResonanceMarks.hpp
    title: "\u540C\u3058\u8A18\u53F7\u306E\u4E8C\u70B9\u3092\u4E00\u9593\u9694\u3060\
      \u3051\u5916\u633F\u3057\u305F\u5171\u9CF4\u4F4D\u7F6E\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ComplementaryPinProfiles.hpp
    title: "\u4E0A\u7AEF\u30FB\u4E0B\u7AEF\u304B\u3089\u4F38\u3073\u308B\u30D4\u30F3\
      \u306E\u5F62\u72B6\u5BFE\u3067\u91CD\u306A\u3089\u306A\u3044\u7D44\u3092\u6570\
      \u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NestedDirectionKeypadCosts.hpp
    title: "\u56FA\u5B9A\u306E\u65B9\u5411\u30AD\u30FC\u76E4\u3092\u591A\u6BB5\u306B\
      \u3064\u306A\u3044\u3060\u3068\u304D\u306E\u6700\u5C11\u62BC\u4E0B\u6570\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OneTunnelSavingHistogram.hpp
    title: "\u58C1\u629C\u3051\u79FB\u52D5\u3092\u4E00\u56DE\u8A31\u3059\u3068\u77ED\
      \u7E2E\u3055\u308C\u308B\u59CB\u7D42\u30BB\u30EB\u5BFE\u3092\u6642\u9593\u5DEE\
      \u5225\u306B\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RunBoundedHeatRoute.hpp
    title: "\u76F4\u9032\u533A\u9593\u306E\u4E0A\u4E0B\u9650\u3092\u5B88\u3063\u3066\
      \u901A\u904E\u30B3\u30B9\u30C8\u3092\u6700\u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SplitterMirrorIllumination.hpp
    title: "\u53CD\u5C04\u93E1\u3068\u5206\u5C90\u5668\u306E\u76E4\u3067\u5149\u304C\
      \u4E00\u5EA6\u3067\u3082\u5C4A\u304F\u30BB\u30EB\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StackedBrickSupports.hpp
    title: "\u4E09\u6B21\u5143\u30EC\u30F3\u30AC\u3092\u6C88\u964D\u3055\u305B\u3066\
      \u76F4\u63A5\u652F\u6301\u3068\u5B89\u5168\u306A\u53D6\u308A\u9664\u304D\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TurningCostMazeCorridor.hpp
    title: "\u56DE\u982D\u30FB\u524D\u9032\u306B\u5225\u30B3\u30B9\u30C8\u3092\u6301\
      \u3064\u8FF7\u8DEF\u306E\u5168\u6700\u9069\u7D4C\u8DEF\u306E\u901A\u904E\u57DF\
      \u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/WarehouseBoxChainReplay.hpp
    title: "\u4E0E\u3048\u305F\u79FB\u52D5\u5217\u3067\u5009\u5EAB\u306E\u7BB1\u306E\
      \u9023\u9396\u62BC\u3057\u3092\u518D\u751F\u3059\u308B"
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
    \ daily/algorithm/SplitterMirrorIllumination.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/SplitterMirrorIllumination.hpp\"\n#include\
    \ \"../daily/algorithm/RunBoundedHeatRoute.hpp\"\n#include \"../daily/algorithm/StackedBrickSupports.hpp\"\
    \n#include \"../daily/algorithm/ArrowSlopeHikingTrail.hpp\"\n#include \"../daily/algorithm/CollinearResonanceMarks.hpp\"\
    \n#include \"../daily/algorithm/WarehouseBoxChainReplay.hpp\"\n#include \"../daily/algorithm/TurningCostMazeCorridor.hpp\"\
    \n#include \"../daily/algorithm/OneTunnelSavingHistogram.hpp\"\n#include \"../daily/algorithm/NestedDirectionKeypadCosts.hpp\"\
    \n#include \"../daily/algorithm/ComplementaryPinProfiles.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\n#include <set>\nusing namespace eez::daily::board;\n\
    using P = std::pair<int, int>;\nint checks;\nvoid test(bool v) {\n  assert(v);\n\
    \  ++checks;\n}\nint main() {\n  std::mt19937 gen(370027);\n  for (int q = 0;\
    \ q < 450; ++q) {\n    int h = 1 + gen() % 4, w = 1 + gen() % 4, n = h * w;\n\
    \    std::vector<std::string> a(h, std::string(w, '.'));\n    for (auto &s : a)\
    \ {\n      for (auto &c : s) {\n        c = \"./\\\\|-\"[gen() % 5];\n      }\n\
    \    }\n    int src = gen() % n, dir = gen() % 4;\n    auto z = splitter_mirror_illumination(a,\
    \ {src / w, src % w}, dir);\n    Matrix b(h, std::vector<int>(w));\n    b[src\
    \ / w][src % w] = 1 << dir;\n    for (;;) {\n      auto prev = b;\n      for (int\
    \ i = 0; i < n; ++i) {\n        for (int d = 0; d < 4; ++d) {\n          if ((prev[i\
    \ / w][i % w] >> d) & 1) {\n            std::array<std::array<int, 4>, 5> masks{\n\
    \                {{{1, 2, 4, 8}}, {{2, 1, 8, 4}}, {{8, 4, 2, 1}}, {{1, 5, 4, 5}},\
    \ {{10, 2, 10, 8}}}};\n            int k = std::string(\"./\\\\|-\").find(a[i\
    \ / w][i % w]);\n            for (int j = 0; j < 4; ++j) {\n              if (masks[k][d]\
    \ >> j & 1) {\n                int r = i / w + detail::dr[j], c = i % w + detail::dc[j];\n\
    \                if (r >= 0 && r < h && c >= 0 && c < w) {\n                 \
    \ b[r][c] |= 1 << j;\n                }\n              }\n            }\n    \
    \      }\n        }\n      }\n      if (b == prev) {\n        break;\n      }\n\
    \    }\n    int hit = 0;\n    for (auto &r : b) {\n      for (auto v : r) {\n\
    \        hit += v > 0;\n      }\n    }\n    test(z.directions == b && z.count\
    \ == hit);\n  }\n  for (int q = 0; q < 360; ++q) {\n    int h = 1 + gen() % 4,\
    \ w = 1 + gen() % 4, n = h * w, S = gen() % n, T = gen() % n,\n        hi = 1\
    \ + gen() % 4, lo = 1 + gen() % hi;\n    Matrix a(h, std::vector<int>(w));\n \
    \   for (auto &r : a) {\n      for (auto &v : r) {\n        v = gen() % 8;\n \
    \     }\n    }\n    constexpr int inf = 1000000;\n    std::vector<int> d(n * 4\
    \ * (hi + 1), inf);\n    auto ix = [&](int v, int k, int l) { return (v * 4 +\
    \ k) * (hi + 1) + l; };\n    for (int k = 0; k < 4; ++k) {\n      int r = S /\
    \ w + detail::dr[k], c = S % w + detail::dc[k];\n      if (r >= 0 && r < h &&\
    \ c >= 0 && c < w) {\n        d[ix(r * w + c, k, 1)] = a[r][c];\n      }\n   \
    \ }\n    for (;;) {\n      bool ch = false;\n      for (int v = 0; v < n; ++v)\
    \ {\n        for (int k = 0; k < 4; ++k) {\n          for (int l = 1; l <= hi;\
    \ ++l) {\n            int cost = d[ix(v, k, l)];\n            if (cost == inf)\
    \ {\n              continue;\n            }\n            for (int j = 0; j < 4;\
    \ ++j) {\n              if ((j + 2) % 4 == k || (k != j && l < lo) || (k == j\
    \ && l == hi)) {\n                continue;\n              }\n              int\
    \ r = v / w + detail::dr[j], c = v % w + detail::dc[j];\n              if (r <\
    \ 0 || r >= h || c < 0 || c >= w) {\n                continue;\n             \
    \ }\n              auto &x = d[ix(r * w + c, j, k == j ? l + 1 : 1)];\n      \
    \        if (cost + a[r][c] < x) {\n                x = cost + a[r][c];\n    \
    \            ch = true;\n              }\n            }\n          }\n       \
    \ }\n      }\n      if (!ch) {\n        break;\n      }\n    }\n    int best =\
    \ S == T ? 0 : inf;\n    for (int k = 0; k < 4; ++k) {\n      for (int l = lo;\
    \ l <= hi; ++l) {\n        best = std::min(best, d[ix(T, k, l)]);\n      }\n \
    \   }\n    auto z = run_bounded_heat_route(a, {S / w, S % w}, {T / w, T % w},\
    \ lo, hi);\n    test(best == inf ? !z : z == best);\n  }\n  for (int it = 0; it\
    \ < 460; ++it) {\n    using B = std::array<int, 6>;\n    int n = 1 + gen() % 8;\n\
    \    std::vector<B> b;\n    for (int i = 0; i < n; ++i) {\n      int x = gen()\
    \ % 4, y = gen() % 4, axis = gen() % 3, len = gen() % 3;\n      B v{x, y, 1 +\
    \ 4 * i, x, y, 1 + 4 * i};\n      v[axis + 3] += len;\n      b.push_back(v);\n\
    \    }\n    std::shuffle(b.begin(), b.end(), gen);\n    auto settle = [&](std::vector<B>\
    \ v, int missing) {\n      std::map<std::array<int, 3>, int> occ;\n      auto\
    \ fill = [&](int i, bool plus) {\n        auto a = v[i];\n        for (int x =\
    \ a[0]; x <= a[3]; ++x) {\n          for (int y = a[1]; y <= a[4]; ++y) {\n  \
    \          for (int z = a[2]; z <= a[5]; ++z) {\n              std::array<int,\
    \ 3> p{x, y, z};\n              if (plus) {\n                occ[p] = i;\n   \
    \           } else {\n                occ.erase(p);\n              }\n       \
    \     }\n          }\n        }\n      };\n      for (int i = 0; i < n; ++i) {\n\
    \        if (i != missing) {\n          fill(i, true);\n        }\n      }\n \
    \     for (;;) {\n        bool changed = false;\n        for (int i = 0; i < n;\
    \ ++i) {\n          if (i != missing) {\n            auto a = v[i];\n        \
    \    if (a[2] == 1) {\n              continue;\n            }\n            bool\
    \ free = true;\n            for (int x = a[0]; x <= a[3]; ++x) {\n           \
    \   for (int y = a[1]; y <= a[4]; ++y) {\n                if (occ.count({x, y,\
    \ a[2] - 1})) {\n                  free = false;\n                }\n        \
    \      }\n            }\n            if (free) {\n              fill(i, false);\n\
    \              --v[i][2];\n              --v[i][5];\n              fill(i, true);\n\
    \              changed = true;\n            }\n          }\n        }\n      \
    \  if (!changed) {\n          break;\n        }\n      }\n      return v;\n  \
    \  };\n    auto final = settle(b, -1);\n    auto z = stacked_brick_supports(b);\n\
    \    std::vector<int> safe;\n    for (int i = 0; i < n; ++i) {\n      test(z.bottom[i]\
    \ == final[i][2] && z.top[i] == final[i][5]);\n      if (settle(final, i) == final)\
    \ {\n        safe.push_back(i);\n      }\n    }\n    test(safe == z.safe);\n \
    \ }\n  for (int q = 0; q < 600; ++q) {\n    int h = 1 + gen() % 3, w = 1 + gen()\
    \ % 4, n = h * w;\n    std::vector<std::string> a(h, std::string(w, '.'));\n \
    \   for (auto &r : a) {\n      for (auto &v : r) {\n        v = \"...#^>v<\"[gen()\
    \ % 8];\n      }\n    }\n    int s = gen() % n, t = gen() % n;\n    a[s / w][s\
    \ % w] = a[t / w][t % w] = '.';\n    auto dfs = [&](auto &&self, int v, unsigned\
    \ mask) -> int {\n      if (v == t) {\n        return 0;\n      }\n      int best\
    \ = -1;\n      for (int d = 0; d < 4; ++d) {\n        char ch = a[v / w][v % w];\n\
    \        if (ch != '.' && ch != \"^>v<\"[d]) {\n          continue;\n        }\n\
    \        int r = v / w + detail::dr[d], c = v % w + detail::dc[d];\n        if\
    \ (r < 0 || c < 0 || r >= h || c >= w || a[r][c] == '#') {\n          continue;\n\
    \        }\n        int u = r * w + c;\n        if (mask >> u & 1) {\n       \
    \   continue;\n        }\n        int rest = self(self, u, mask | 1U << u);\n\
    \        if (rest >= 0) {\n          best = std::max(best, rest + 1);\n      \
    \  }\n      }\n      return best;\n    };\n    int best = dfs(dfs, s, 1U << s);\n\
    \    auto z = arrow_slope_hiking_trail(a, {s / w, s % w}, {t / w, t % w});\n \
    \   test(best < 0 ? !z : z == best);\n    for (auto &r : a) {\n      for (auto\
    \ &v : r) {\n        v = \".AAB012\"[gen() % 7];\n      }\n    }\n    auto m =\
    \ collinear_resonance_marks(a);\n    int count = 0;\n    for (int r = 0; r < h;\
    \ ++r) {\n      for (int c = 0; c < w; ++c) {\n        bool expect = false;\n\
    \        for (int i = 0; i < n; ++i) {\n          for (int j = 0; j < n; ++j)\
    \ {\n            if (i != j && a[i / w][i % w] != '.' && a[i / w][i % w] == a[j\
    \ / w][j % w]) {\n              int y = r - i / w, x = c - i % w, Y = i / w -\
    \ j / w, X = i % w - j % w;\n              if (x * Y == y * X && x * x + y * y\
    \ == X * X + Y * Y && x * X + y * Y > 0) {\n                expect = true;\n \
    \             }\n            }\n          }\n        }\n        test((m.cells[r][c]\
    \ == '1') == expect);\n        count += expect;\n      }\n    }\n    test(m.count\
    \ == count);\n  }\n  for (int q = 0; q < 450; ++q) {\n    int h = 2 + gen() %\
    \ 4, w = 2 + gen() % 4;\n    std::vector<std::string> a(h, std::string(w, '.'));\n\
    \    for (auto &r : a) {\n      for (auto &v : r) {\n        v = \"..#OO\"[gen()\
    \ % 5];\n      }\n    }\n    int i = gen() % (h * w);\n    Cell p{i / w, i % w};\n\
    \    a[p.r][p.c] = '@';\n    auto b = a;\n    std::string cmd;\n    std::size_t\
    \ cnt = 0;\n    for (int t = 0; t < 35; ++t) {\n      int d = gen() % 4;\n   \
    \   cmd += \"^>v<\"[d];\n      int r = p.r, c = p.c;\n      std::vector<Cell>\
    \ to;\n      for (;;) {\n        r += detail::dr[d];\n        c += detail::dc[d];\n\
    \        if (r < 0 || r >= h || c < 0 || c >= w || b[r][c] == '#') {\n       \
    \   to.clear();\n          break;\n        }\n        to.push_back({r, c});\n\
    \        if (b[r][c] == '.') {\n          break;\n        }\n      }\n      if\
    \ (!to.empty()) {\n        cnt += to.size() > 1;\n        b[p.r][p.c] = '.';\n\
    \        p = to.front();\n        b[p.r][p.c] = '@';\n        for (std::size_t\
    \ j = 1; j < to.size(); ++j) {\n          b[to[j].r][to[j].c] = 'O';\n       \
    \ }\n      }\n    }\n    auto z = warehouse_box_chain_replay(a, cmd);\n    test(z.board\
    \ == b && z.actor == p && z.pushes == cnt);\n  }\n  for (int q = 0; q < 230; ++q)\
    \ {\n    int h = 1 + gen() % 3, w = 1 + gen() % 3, n = h * w, S = gen() % n, T\
    \ = gen() % n,\n        hd = gen() % 4, turn = 1 + gen() % 7, step = 1 + gen()\
    \ % 4;\n    std::vector<std::string> a(h, std::string(w, '.'));\n    for (auto\
    \ &r : a) {\n      for (char &v : r) {\n        if (gen() % 4 == 0) {\n      \
    \    v = '#';\n        }\n      }\n    }\n    a[S / w][S % w] = a[T / w][T % w]\
    \ = '.';\n    constexpr int inf = 100000;\n    std::vector<std::vector<int>> d(4\
    \ * n, std::vector<int>(4 * n, inf)),\n        g(n, std::vector<int>(n, inf));\n\
    \    for (int i = 0; i < n; ++i) {\n      if (a[i / w][i % w] == '.') {\n    \
    \    g[i][i] = 0;\n        for (int k = 0; k < 4; ++k) {\n          int s = 4\
    \ * i + k;\n          d[s][s] = 0;\n          d[s][4 * i + (k + 1) % 4] = d[s][4\
    \ * i + (k + 3) % 4] = turn;\n          int r = i / w + detail::dr[k], c = i %\
    \ w + detail::dc[k];\n          if (r >= 0 && r < h && c >= 0 && c < w && a[r][c]\
    \ == '.') {\n            d[s][4 * (r * w + c) + k] = step;\n            g[i][r\
    \ * w + c] = 1;\n          }\n        }\n      }\n    }\n    auto fw = [](auto\
    \ &g) {\n      int m = g.size();\n      for (int k = 0; k < m; ++k) {\n      \
    \  for (int i = 0; i < m; ++i) {\n          for (int j = 0; j < m; ++j) {\n  \
    \          g[i][j] = std::min(g[i][j], g[i][k] + g[k][j]);\n          }\n    \
    \    }\n      }\n    };\n    fw(g);\n    fw(d);\n    int best = *std::min_element(d[4\
    \ * S + hd].begin() + 4 * T, d[4 * S + hd].begin() + 4 * T + 4);\n    auto z =\
    \ turning_cost_maze_corridor(a, {S / w, S % w}, {T / w, T % w}, hd, turn, step);\n\
    \    test(best == inf ? !z : z && z->cost == best);\n    if (z) {\n      for (int\
    \ i = 0; i < n; ++i) {\n        bool used = false;\n        for (int j = 0; j\
    \ < 4; ++j) {\n          for (int k = 0; k < 4; ++k) {\n            used |= d[4\
    \ * S + hd][4 * i + j] + d[4 * i + j][4 * T + k] == best;\n          }\n     \
    \   }\n        test((z->cells[i / w][i % w] == '1') == used);\n      }\n    }\n\
    \    int K = gen() % 6;\n    auto u = one_tunnel_saving_histogram(a, {S / w, S\
    \ % w}, {T / w, T % w}, K);\n    test(bool(u) == (g[S][T] < inf));\n    if (u)\
    \ {\n      std::map<int, std::uint64_t> hist;\n      for (int i = 0; i < n; ++i)\
    \ {\n        for (int j = 0; j < n; ++j) {\n          int length = std::abs(i\
    \ / w - j / w) + std::abs(i % w - j % w);\n          int save = g[S][T] - (g[S][i]\
    \ + length + g[j][T]);\n          if (length <= K && save > 0) {\n           \
    \ ++hist[save];\n          }\n        }\n      }\n      test(u->counts == hist\
    \ && u->ordinary == g[S][T]);\n    }\n  }\n  auto manual = [](int layers, const\
    \ std::string &code) {\n    std::array<std::array<char, 12>, 2> boards{\n    \
    \    {{{'7', '8', '9', '4', '5', '6', '1', '2', '3', ' ', '0', 'A'}},\n      \
    \   {{' ', '^', 'A', '<', 'v', '>', ' ', ' ', ' ', ' ', ' ', ' '}}}};\n    std::vector<int>\
    \ start(layers, 2);\n    start.push_back(11);\n    start.push_back(0);\n    std::queue<std::pair<std::vector<int>,\
    \ int>> q;\n    q.emplace(start, 0);\n    std::set<std::vector<int>> seen{start};\n\
    \    while (!q.empty()) {\n      auto [s, cost] = q.front();\n      q.pop();\n\
    \      if (s.back() == int(code.size())) {\n        return cost;\n      }\n  \
    \    for (char input : std::string(\"^>v<A\")) {\n        auto next = s;\n   \
    \     char glyph = input;\n        bool valid = true;\n        for (int i = 0;\
    \ i <= layers; ++i) {\n          auto &b = boards[i != layers];\n          if\
    \ (glyph == 'A') {\n            glyph = b[next[i]];\n            if (i == layers)\
    \ {\n              if (glyph == code[s.back()]) {\n                ++next.back();\n\
    \              } else {\n                valid = false;\n              }\n   \
    \         }\n          } else {\n            int d = std::string(\"^>v<\").find(glyph),\
    \ r = next[i] / 3 + detail::dr[d],\n                c = next[i] % 3 + detail::dc[d];\n\
    \            if (r < 0 || c < 0 || r >= 4 || c >= 3 || b[3 * r + c] == ' ') {\n\
    \              valid = false;\n            } else {\n              next[i] = 3\
    \ * r + c;\n            }\n            break;\n          }\n        }\n      \
    \  if (valid && seen.insert(next).second) {\n          q.emplace(next, cost +\
    \ 1);\n        }\n      }\n    }\n    return -1;\n  };\n  for (int L = 0; L <=\
    \ 3; ++L) {\n    NestedDirectionKeypadCosts p(L);\n    for (int j = 0; j < (L\
    \ == 3 ? 4 : 25); ++j) {\n      std::string known;\n      for (int i = 0; i <\
    \ j % 4; ++i) {\n        known += std::string(\"0123456789A\")[gen() % 11];\n\
    \      }\n      test(p.presses(known) == unsigned(manual(L, known)));\n    }\n\
    \  }\n  for (int q = 0; q < 390; ++q) {\n    int h = 2 + gen() % 6, w = 1 + gen()\
    \ % 5, n = gen() % 12;\n    std::vector<Bits> v;\n    std::vector<bool> type;\n\
    \    for (int i = 0; i < n; ++i) {\n      Bits b(h, std::string(w, '0'));\n  \
    \    bool top = gen() % 2;\n      type.push_back(top);\n      for (int c = 0;\
    \ c < w; ++c) {\n        int height = gen() % (h - 1);\n        for (int j = 0;\
    \ j <= height; ++j) {\n          b[top ? j : h - 1 - j][c] = '1';\n        }\n\
    \      }\n      v.push_back(b);\n    }\n    auto z = complementary_pin_profiles(v);\n\
    \    std::uint64_t total = 0;\n    std::vector<std::size_t> degree(n);\n    for\
    \ (int i = 0; i < n; ++i) {\n      for (int j = 0; j < i; ++j) {\n        if (type[i]\
    \ != type[j]) {\n          bool fit = true;\n          for (int r = 0; r < h;\
    \ ++r) {\n            for (int c = 0; c < w; ++c) {\n              fit &= v[i][r][c]\
    \ != '1' || v[j][r][c] != '1';\n            }\n          }\n          if (fit)\
    \ {\n            ++total;\n            ++degree[i];\n            ++degree[j];\n\
    \          }\n        }\n      }\n    }\n    test(z.total == total && z.degree\
    \ == degree);\n  }\n  std::cout << checks << \" independent grid comparisons\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/SplitterMirrorIllumination.hpp
  - daily/algorithm/RunBoundedHeatRoute.hpp
  - daily/algorithm/StackedBrickSupports.hpp
  - daily/algorithm/ArrowSlopeHikingTrail.hpp
  - daily/algorithm/CollinearResonanceMarks.hpp
  - daily/algorithm/WarehouseBoxChainReplay.hpp
  - daily/algorithm/TurningCostMazeCorridor.hpp
  - daily/algorithm/OneTunnelSavingHistogram.hpp
  - daily/algorithm/NestedDirectionKeypadCosts.hpp
  - daily/algorithm/ComplementaryPinProfiles.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_37.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_37.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_37.cpp
- /library/tests/sequence_grid2_37.cpp.html
title: tests/sequence_grid2_37.cpp
---
