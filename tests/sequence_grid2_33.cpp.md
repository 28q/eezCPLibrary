---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ColorPyramidStack.hpp
    title: "\u96A3\u308A\u5408\u30462\u8272\u306E\u4E0A\u306B\u8A31\u3055\u308C\u305F\
      \u8272\u3092\u7A4D\u307F\u4E09\u89D2\u5F62\u3092\u5B8C\u6210\u3055\u305B\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DistinctRowValueHarvest.hpp
    title: "\u540C\u884C\u3068\u540C\u5024\u306E\u91CD\u8907\u3092\u7981\u6B62\u3057\
      \u3066\u76E4\u4E0A\u306E\u5024\u306E\u7DCF\u548C\u3092\u6700\u5927\u5316\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/MonotoneSingleCellCut.hpp
    title: "\u53F3\u4E0B\u8DEF\u3092\u3059\u3079\u3066\u906E\u308B\u5185\u90E8\u30BB\
      \u30EB\u4E00\u3064\u3092\u898B\u3064\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrthogonalGridGraphLayout.hpp
    title: "\u4E0E\u3048\u3089\u308C\u305F\u96A3\u63A5\u95A2\u4FC2\u304C\u904E\u4E0D\
      \u8DB3\u306A\u304F\u9577\u65B9\u5F62\u683C\u5B50\u306B\u306A\u308B\u914D\u7F6E\
      \u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PaintedSkylineBoundaryScore.hpp
    title: "\u5404\u5217\u306E\u4E0A\u7AEF\u304B\u3089\u9ED2\u304F\u5857\u308A\u3001\
      \u9ED2\u306E\u6A2A\u96A3\u306B\u3042\u308B\u767D\u30DE\u30B9\u306E\u5F97\u70B9\
      \u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RowHoldClimbingRoutes.hpp
    title: "\u5404\u6BB5\u3067\u6A2A\u79FB\u52D5\u3092\u9AD8\u3005\u4E00\u5EA6\u4F7F\
      \u3046\u767B\u6500\u7D4C\u8DEF\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SimultaneousSlidingPiecePlans.hpp
    title: "\u30C1\u30A7\u30B9\u99D2\u304C\u540C\u3058\u79D2\u306B\u540C\u3058\u30DE\
      \u30B9\u3092\u8E0F\u307E\u306A\u3044\u540C\u6642\u79FB\u52D5\u8A08\u753B\u3092\
      \u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SuffixCommandSurvival.hpp
    title: "\u5168\u3066\u306E\u547D\u4EE4\u63A5\u5C3E\u8F9E\u306B\u5BFE\u3057\u3066\
      \u76E4\u5916\u306B\u51FA\u308B\u76F4\u524D\u306E\u5B9F\u884C\u53EF\u80FD\u9577\
      \u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeRookWeightMaximum.hpp
    title: "\u3061\u3087\u3046\u30693\u500B\u306E\u4E92\u3044\u306B\u5229\u304B\u306A\
      \u3044\u30EB\u30FC\u30AF\u306E\u91CD\u307F\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoTypeNeighborHappiness.hpp
    title: "\u96A3\u4EBA\u306B\u3088\u308B\u5F97\u70B9\u5909\u5316\u3092\u542B\u3080\
      \u4E8C\u7A2E\u306E\u4F4F\u4EBA\u306E\u6700\u9069\u914D\u7F6E\u3092\u6C42\u3081\
      \u308B"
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
    \ daily/algorithm/OrthogonalGridGraphLayout.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/OrthogonalGridGraphLayout.hpp\"\n#include \"\
    ../daily/algorithm/DistinctRowValueHarvest.hpp\"\n#include \"../daily/algorithm/ThreeRookWeightMaximum.hpp\"\
    \n#include \"../daily/algorithm/PaintedSkylineBoundaryScore.hpp\"\n#include \"\
    ../daily/algorithm/MonotoneSingleCellCut.hpp\"\n#include \"../daily/algorithm/SuffixCommandSurvival.hpp\"\
    \n#include \"../daily/algorithm/SimultaneousSlidingPiecePlans.hpp\"\n#include\
    \ \"../daily/algorithm/TwoTypeNeighborHappiness.hpp\"\n#include \"../daily/algorithm/ColorPyramidStack.hpp\"\
    \n#include \"../daily/algorithm/RowHoldClimbingRoutes.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <numeric>\n#include <random>\nusing namespace eez::daily::board;\n\
    int checks = 0;\nvoid test(bool b) {\n  assert(b);\n  ++checks;\n}\nint main()\
    \ {\n  std::mt19937 gen(339883);\n  for (int n = 1; n <= 5; ++n) {\n    std::vector<std::pair<int,\
    \ int>> all;\n    for (int u = 0; u < n; ++u) {\n      for (int v = u + 1; v <\
    \ n; ++v) {\n        all.emplace_back(u, v);\n      }\n    }\n    auto key = [&](int\
    \ u, int v) {\n      auto q = std::minmax(u, v);\n      return 1 << int(std::find(all.begin(),\
    \ all.end(), std::pair<int, int>{q.first, q.second}) -\n                     \
    \ all.begin());\n    };\n    std::vector<bool> possible(1 << all.size());\n  \
    \  std::vector<int> p(n);\n    std::iota(p.begin(), p.end(), 0);\n    do {\n \
    \     for (int w = 1; w <= n; ++w) {\n        if (n % w == 0) {\n          int\
    \ edges = 0;\n          for (int i = 0; i < n; ++i) {\n            if (i >= w)\
    \ {\n              edges |= key(p[i], p[i - w]);\n            }\n            if\
    \ (i % w) {\n              edges |= key(p[i], p[i - 1]);\n            }\n    \
    \      }\n          possible[edges] = true;\n        }\n      }\n    } while (std::next_permutation(p.begin(),\
    \ p.end()));\n    for (int bits = 0; bits < int(possible.size()); ++bits) {\n\
    \      std::vector<std::pair<int, int>> e;\n      for (int i = 0; i < int(all.size());\
    \ ++i) {\n        if (bits >> i & 1) {\n          e.push_back(all[i]);\n     \
    \   }\n      }\n      auto result = orthogonal_grid_graph_layout(n, e);\n    \
    \  test(bool(result) == possible[bits]);\n      if (result) {\n        int edges\
    \ = 0;\n        auto [h, w] = detail::shape(*result);\n        std::set<int> seen;\n\
    \        for (int i = 0; i < h * w; ++i) {\n          int u = (*result)[i / w][i\
    \ % w];\n          seen.insert(u);\n          if (i >= w) {\n            edges\
    \ |= key(u, (*result)[i / w - 1][i % w]);\n          }\n          if (i % w) {\n\
    \            edges |= key(u, (*result)[i / w][i % w - 1]);\n          }\n    \
    \    }\n        test(int(seen.size()) == n && edges == bits);\n      }\n    }\n\
    \  }\n  for (int iter = 0; iter < 700; ++iter) {\n    int h = 1 + gen() % 4, w\
    \ = 1 + gen() % 4;\n    Matrix a(h, std::vector<int>(w));\n    for (auto &r :\
    \ a) {\n      for (auto &v : r) {\n        v = int(gen() % 12) - 4;\n      }\n\
    \    }\n    std::set<int> used;\n    auto rec = [&](auto &&self, int i) -> int\
    \ {\n      if (i == h) {\n        return 0;\n      }\n      int best = self(self,\
    \ i + 1);\n      for (int v : a[i]) {\n        if (used.insert(v).second) {\n\
    \          best = std::max(best, v + self(self, i + 1));\n          used.erase(v);\n\
    \        }\n      }\n      return best;\n    };\n    auto hv = distinct_row_value_harvest(a);\n\
    \    test(hv.score == rec(rec, 0));\n    std::set<int> row, values;\n    int sum\
    \ = 0;\n    for (auto p : hv.cells) {\n      test(row.insert(p.r).second && values.insert(a[p.r][p.c]).second);\n\
    \      sum += a[p.r][p.c];\n    }\n    test(sum == hv.score);\n    auto rook =\
    \ three_rook_weight_maximum(a);\n    int expected = INT32_MIN;\n    for (int i\
    \ = 0; i < h * w; ++i) {\n      for (int j = i + 1; j < h * w; ++j) {\n      \
    \  for (int k = j + 1; k < h * w; ++k) {\n          if (i / w != j / w && j /\
    \ w != k / w && i / w != k / w && i % w != j % w &&\n              j % w != k\
    \ % w && i % w != k % w) {\n            expected = std::max(expected, a[i / w][i\
    \ % w] + a[j / w][j % w] + a[k / w][k % w]);\n          }\n        }\n      }\n\
    \    }\n    test(bool(rook) == (expected != INT32_MIN));\n    if (rook) {\n  \
    \    test(rook->score == expected);\n      std::set<int> rr, cc;\n      int s\
    \ = 0;\n      for (auto p : rook->cells) {\n        rr.insert(p.r);\n        cc.insert(p.c);\n\
    \        s += a[p.r][p.c];\n      }\n      test(s == expected && rr.size() ==\
    \ 3 && cc.size() == 3);\n    }\n    int skyline = 0;\n    std::vector<int> ht(w);\n\
    \    auto real = [&](auto &&self, int j) -> void {\n      if (j < w) {\n     \
    \   for (int x = 0; x <= h; ++x) {\n          ht[j] = x;\n          self(self,\
    \ j + 1);\n        }\n        return;\n      }\n      int weight = 0;\n      for\
    \ (int r = 0; r < h; ++r) {\n        for (int c = 0; c < w; ++c) {\n         \
    \ if (r >= ht[c] && ((c && ht[c - 1] > r) || (c + 1 < w && ht[c + 1] > r))) {\n\
    \            weight += a[r][c];\n          }\n        }\n      }\n      skyline\
    \ = std::max(skyline, weight);\n    };\n    real(real, 0);\n    test(painted_skyline_boundary_score(a)\
    \ == skyline);\n  }\n  for (int h = 1; h <= 3; ++h) {\n    for (int w = 1; w <=\
    \ 4; ++w) {\n      for (int bits = 0; bits < (1 << h * w); ++bits) {\n       \
    \ Bits a(h, std::string(w, '0'));\n        for (int i = 0; i < h * w; ++i) {\n\
    \          if (bits >> i & 1) {\n            a[i / w][i % w] = '1';\n        \
    \  }\n        }\n        auto can = [&](auto &&self, int r, int c) -> bool {\n\
    \          if (r >= h || c >= w || a[r][c] == '0') {\n            return false;\n\
    \          }\n          if (r == h - 1 && c == w - 1) {\n            return true;\n\
    \          }\n          return self(self, r + 1, c) || self(self, r, c + 1);\n\
    \        };\n        auto z = monotone_single_cell_cut(a);\n        bool connected\
    \ = can(can, 0, 0);\n        test(z.already_disconnected == !connected);\n   \
    \     bool cut = false;\n        if (connected) {\n          for (int i = 1; i\
    \ + 1 < h * w; ++i) {\n            auto &v = a[i / w][i % w];\n            char\
    \ saved = v;\n            v = '0';\n            if (!can(can, 0, 0)) {\n     \
    \         cut = true;\n            }\n            v = saved;\n          }\n  \
    \      }\n        test(bool(z.cell) == cut);\n        if (z.cell) {\n        \
    \  auto p = *z.cell;\n          test(a[p.r][p.c] == '1' && p.r + p.c != 0 && p.r\
    \ + p.c != h + w - 2);\n          a[p.r][p.c] = '0';\n          test(!can(can,\
    \ 0, 0));\n        }\n      }\n    }\n  }\n  for (int k = 0; k < 1300; ++k) {\n\
    \    int h = 1 + gen() % 5, w = 1 + gen() % 5;\n    Cell s{int(gen() % h), int(gen()\
    \ % w)};\n    std::string moves;\n    for (int n = gen() % 20; n--;) {\n     \
    \ moves += \"URDL\"[gen() % 4];\n    }\n    auto ans = suffix_command_survival(h,\
    \ w, s, moves);\n    for (int i = 0; i < int(moves.size()); ++i) {\n      auto\
    \ p = s;\n      int j = i;\n      for (; j < int(moves.size()); ++j) {\n     \
    \   int d = std::string(\"URDL\").find(moves[j]);\n        p.r += detail::dr[d];\n\
    \        p.c += detail::dc[d];\n        if (p.r < 0 || p.r >= h || p.c < 0 ||\
    \ p.c >= w) {\n          break;\n        }\n      }\n      test(ans[i] == j -\
    \ i);\n    }\n  }\n  auto chess = [&](std::vector<std::string> type, std::vector<Cell>\
    \ initial) {\n    int n = type.size(), ways = 0;\n    std::vector<Cell> dests\
    \ = initial;\n    auto pick = [&](auto &&self, int k) -> void {\n      if (k ==\
    \ n) {\n        auto pos = initial;\n        for (int t = 0; t < 8; ++t) {\n \
    \         std::set<std::pair<int, int>> seen;\n          for (auto x : pos) {\n\
    \            if (!seen.emplace(x.r, x.c).second) {\n              return;\n  \
    \          }\n          }\n          for (int i = 0; i < n; ++i) {\n         \
    \   pos[i].r += (pos[i].r < dests[i].r) - (pos[i].r > dests[i].r);\n         \
    \   pos[i].c += (pos[i].c < dests[i].c) - (pos[i].c > dests[i].c);\n         \
    \ }\n        }\n        ++ways;\n        return;\n      }\n      for (int r =\
    \ 0; r < 8; ++r) {\n        for (int c = 0; c < 8; ++c) {\n          int dr =\
    \ std::abs(initial[k].r - r), dc = std::abs(initial[k].c - c);\n          if ((type[k]\
    \ != \"rook\" && dr == dc) || (type[k] != \"bishop\" && (!dr || !dc))) {\n   \
    \         dests[k] = {r, c};\n            self(self, k + 1);\n          }\n  \
    \      }\n      }\n    };\n    pick(pick, 0);\n    return ways;\n  };\n  for (int\
    \ k = 0; k < 150; ++k) {\n    std::vector<std::string> t;\n    std::vector<Cell>\
    \ p;\n    int n = 1 + k % 2 + (k < 5);\n    for (int j = 0; j < n; ++j) {\n  \
    \    t.push_back(std::array<std::string, 3>{\"rook\", \"bishop\", \"queen\"}[gen()\
    \ % 3]);\n      Cell q;\n      do {\n        q = {int(gen() % 8), int(gen() %\
    \ 8)};\n      } while (std::find(p.begin(), p.end(), q) != p.end());\n      p.push_back(q);\n\
    \    }\n    test(simultaneous_sliding_piece_plans(t, p) == chess(t, p));\n  }\n\
    \  for (int h = 1; h <= 3; ++h) {\n    for (int w = 1; w <= 3; ++w) {\n      int\
    \ states = 1;\n      for (int j = 0; j < h * w; ++j) {\n        states *= 3;\n\
    \      }\n      int best[7][7]{};\n      for (int m = 0; m < states; ++m) {\n\
    \        std::vector<int> a(h * w);\n        int z = m;\n        for (auto &v\
    \ : a) {\n          v = z % 3;\n          z /= 3;\n        }\n        int I =\
    \ 0, E = 0, val = 0;\n        for (int i = 0; i < h * w; ++i) {\n          if\
    \ (!a[i]) {\n            continue;\n          }\n          I += a[i] == 1;\n \
    \         E += a[i] == 2;\n          int count = 0;\n          for (int j = 0;\
    \ j < h * w; ++j) {\n            if (a[j] && std::abs(i / w - j / w) + std::abs(i\
    \ % w - j % w) == 1) {\n              ++count;\n            }\n          }\n \
    \         val += a[i] == 1 ? 120 - 30 * count : 40 + 20 * count;\n        }\n\
    \        if (I <= 6 && E <= 6) {\n          best[I][E] = std::max(best[I][E],\
    \ val);\n        }\n      }\n      for (int i = 0; i <= std::min(6, h * w); ++i)\
    \ {\n        for (int e = 0; e <= std::min(6, h * w); ++e) {\n          if (i)\
    \ {\n            best[i][e] = std::max(best[i][e], best[i - 1][e]);\n        \
    \  }\n          if (e) {\n            best[i][e] = std::max(best[i][e], best[i][e\
    \ - 1]);\n          }\n          test(two_type_neighbor_happiness(h, w, i, e)\
    \ == best[i][e]);\n        }\n      }\n    }\n  }\n  for (int mask = 0; mask <\
    \ 256; ++mask) {\n    std::set<std::string> rules;\n    std::vector<std::string>\
    \ v;\n    for (int t = 0; t < 8; ++t) {\n      std::string tile;\n      for (int\
    \ j = 0; j < 3; ++j) {\n        tile += (t & (4 >> j)) ? 'B' : 'A';\n      }\n\
    \      if (mask >> t & 1) {\n        rules.insert(tile);\n        v.push_back(tile);\n\
    \      }\n    }\n    for (int bits = 0; bits < 8; ++bits) {\n      std::string\
    \ bottom;\n      for (int k = 0; k < 3; ++k) {\n        bottom += (bits >> k &\
    \ 1) ? 'B' : 'A';\n      }\n      bool ok = false;\n      for (char x : std::string(\"\
    AB\")) {\n        for (char y : std::string(\"AB\")) {\n          for (char z\
    \ : std::string(\"AB\")) {\n            if (rules.count(bottom.substr(0, 2) +\
    \ x) && rules.count(bottom.substr(1) + y) &&\n                rules.count(std::string{x,\
    \ y, z})) {\n              ok = true;\n            }\n          }\n        }\n\
    \      }\n      auto path = color_pyramid_stack(bottom, v);\n      test(bool(path)\
    \ == ok);\n      if (path) {\n        test(path->size() == 3 && path->front()\
    \ == bottom);\n        for (int r = 0; r < 2; ++r) {\n          for (int j = 0;\
    \ j < 2 - r; ++j) {\n            test(rules.count((*path)[r].substr(j, 2) + (*path)[r\
    \ + 1][j]));\n          }\n        }\n      }\n    }\n  }\n  for (int h = 1; h\
    \ <= 3; ++h) {\n    for (int w = 1; w <= 3; ++w) {\n      for (int bits = 0; bits\
    \ < (1 << h * w); ++bits) {\n        std::vector<std::string> a(h, std::string(w,\
    \ '#'));\n        for (int i = 0; i < h * w; ++i) {\n          if (bits >> i &\
    \ 1) {\n            a[i / w][i % w] = '.';\n          }\n        }\n        for\
    \ (int d = 1; d <= 4; ++d) {\n          auto dfs = [&](auto &&self, int r, int\
    \ c, bool used) -> int {\n            if (a[r][c] == '#') {\n              return\
    \ 0;\n            }\n            int n = (r == 0);\n            for (int x = 0;\
    \ x < w; ++x) {\n              if (!used && x != c && std::abs(c - x) <= d) {\n\
    \                n += self(self, r, x, true);\n              }\n             \
    \ if (r > 0 && (x - c) * (x - c) + 1 <= d * d) {\n                n += self(self,\
    \ r - 1, x, false);\n              }\n            }\n            return n;\n \
    \         };\n          int tot = 0;\n          for (int c = 0; c < w; ++c) {\n\
    \            tot += dfs(dfs, h - 1, c, false);\n          }\n          test(row_hold_climbing_routes(a,\
    \ d) == unsigned(tot));\n          test(row_hold_climbing_routes(a, d, 7) == unsigned(tot\
    \ % 7));\n        }\n      }\n    }\n  }\n  auto must_throw = [&](auto f) {\n\
    \    bool thrown = false;\n    try {\n      f();\n    } catch (std::exception\
    \ &) {\n      thrown = true;\n    }\n    test(thrown);\n  };\n  must_throw([]\
    \ { suffix_command_survival(2, 2, {0, 0}, \"A\"); });\n  must_throw([] { simultaneous_sliding_piece_plans({\"\
    rook\", \"rook\"}, {{2, 2}, {2, 2}}); });\n  must_throw([] { two_type_neighbor_happiness(3,\
    \ 3, -1, 2); });\n  must_throw([] { color_pyramid_stack(\"AX\", {}); });\n  must_throw([]\
    \ { row_hold_climbing_routes({\".\"}, 1, 0); });\n  test(!orthogonal_grid_graph_layout(3,\
    \ {{0, 1}, {0, 1}}));\n  std::cout << checks << \" independent grid checks\\n\"\
    ;\n}\n"
  dependsOn:
  - daily/algorithm/OrthogonalGridGraphLayout.hpp
  - daily/algorithm/DistinctRowValueHarvest.hpp
  - daily/algorithm/ThreeRookWeightMaximum.hpp
  - daily/algorithm/PaintedSkylineBoundaryScore.hpp
  - daily/algorithm/MonotoneSingleCellCut.hpp
  - daily/algorithm/SuffixCommandSurvival.hpp
  - daily/algorithm/SimultaneousSlidingPiecePlans.hpp
  - daily/algorithm/TwoTypeNeighborHappiness.hpp
  - daily/algorithm/ColorPyramidStack.hpp
  - daily/algorithm/RowHoldClimbingRoutes.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_33.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_33.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_33.cpp
- /library/tests/sequence_grid2_33.cpp.html
title: tests/sequence_grid2_33.cpp
---
