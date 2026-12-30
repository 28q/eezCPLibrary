---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AdversarialCompassSurvival.hpp
    title: "\u65B9\u5411\u6307\u5B9A\u306E\u4EFB\u610F\u79FB\u52D5\u3092\u4EA4\u4E92\
      \u306B\u884C\u3046\u30B2\u30FC\u30E0\u306E\u76E4\u5185\u6B8B\u5B58\u4FDD\u8A3C\
      \u9818\u57DF"
  - icon: ':warning:'
    path: daily/algorithm/ConnectedInkIntersection.hpp
    title: "\u4E8C\u3064\u306E\u56DB\u9023\u7D50\u4E8C\u5024\u96C6\u5408\u306E\u7A4D\
      \u96C6\u5408\u3092\u6307\u5B9A\u3059\u308B\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/MaximumHeadsLineFlips.hpp
    title: "\u4EFB\u610F\u884C\u30FB\u5217\u306E\u53CD\u8EE2\u306B\u3088\u308B\u4E8C\
      \u50241\u30BB\u30EB\u6570\u306E\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/NegativeWindowPositiveTotal.hpp
    title: "\u5168\u4F53\u548C\u304C\u6B63\u304B\u3064\u5168 a\xD7b \u90E8\u5206\u77E9\
      \u5F62\u548C\u304C\u8CA0\u306E\u6574\u6570\u884C\u5217\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/ObstacleBishopRoute.hpp
    title: "\u969C\u5BB3\u7269\u4ED8\u304D\u683C\u5B50\u306E\u5BFE\u89D2\u76F4\u9032\
      \u6700\u77ED\u56DE\u6570\u3068\u6700\u77ED\u7740\u5730\u70B9\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/RowColumnEraseCount.hpp
    title: "\u884C\u30FB\u5217\u3092\u6D88\u3057\u3066\u9ED2\u30DE\u30B9\u3092\u3061\
      \u3087\u3046\u3069 K \u500B\u6B8B\u3059\u65B9\u6CD5\u6570"
  - icon: ':warning:'
    path: daily/algorithm/StickyMagnetGrid.hpp
    title: "\u969C\u5BB3\u7269\u96A3\u63A5\u30BB\u30EB\u3067\u79FB\u52D5\u505C\u6B62\
      \u3059\u308B\u683C\u5B50\u306E\u51FA\u767A\u70B9\u5225\u5230\u9054\u30BB\u30EB\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/ThreeRectangleOneCover.hpp
    title: "\u9ED2\u30DE\u30B9\u3092\u975E\u4EA4\u5DEE\u306E\u4E09\u9577\u65B9\u5F62\
      \u3067\u8986\u3046\u6700\u5C0F\u9762\u7A4D"
  - icon: ':warning:'
    path: daily/algorithm/TwoColorIslandCountCanvas.hpp
    title: "\u4E8C\u5024\u3054\u3068\u306E\u56DB\u9023\u7D50\u6210\u5206\u6570\u3092\
      \u6307\u5B9A\u3057\u305F\u683C\u5B50\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/TwoDistanceLatticeSelection.hpp
    title: "\u4E8C\u7A2E\u985E\u306E\u5E73\u65B9\u8DDD\u96E2\u3092\u907F\u3051\u308B\
      \u683C\u5B50\u70B9\u9078\u629E"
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
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/detail/grid_operation_base.inc: line 2: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/AdversarialCompassSurvival.hpp\"\n#include\
    \ \"../daily/algorithm/ConnectedInkIntersection.hpp\"\n#include \"../daily/algorithm/NegativeWindowPositiveTotal.hpp\"\
    \n#include \"../daily/algorithm/TwoColorIslandCountCanvas.hpp\"\n#include \"../daily/algorithm/RowColumnEraseCount.hpp\"\
    \n#include \"../daily/algorithm/MaximumHeadsLineFlips.hpp\"\n#include \"../daily/algorithm/StickyMagnetGrid.hpp\"\
    \n#include \"../daily/algorithm/TwoDistanceLatticeSelection.hpp\"\n#include \"\
    ../daily/algorithm/ObstacleBishopRoute.hpp\"\n#include \"../daily/algorithm/ThreeRectangleOneCover.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <set>\nusing namespace eez::daily::board;\n\
    int checks = 0;\nvoid ck(bool f) {\n    ++checks;\n    assert(f);\n}\nBits bit(int\
    \ h, int w, int m) {\n    Bits g(h, std::string(w, '0'));\n    for (int i = 0;\
    \ i < h; ++i)\n        for (int j = 0; j < w; ++j)\n            g[i][j] += (m\
    \ >> (i * w + j)) & 1;\n    return g;\n}\nint comps(const Bits &g, char c) {\n\
    \    int h = g.size(), w = g[0].size(), ans = 0;\n    std::vector<bool> vis(h\
    \ * w);\n    for (int i = 0; i < h * w; ++i)\n        if (!vis[i] && g[i / w][i\
    \ % w] == c) {\n            ++ans;\n            std::vector<int> q{i};\n     \
    \       vis[i] = true;\n            for (size_t k = 0; k < q.size(); ++k)\n  \
    \              for (int a : {-1, 1})\n                    for (int b : {0, 1})\
    \ {\n                        int r = q[k] / w + a * b, s = q[k] % w + a * (1 -\
    \ b);\n                        if (r >= 0 && s >= 0 && r < h && s < w && !vis[r\
    \ * w + s] && g[r][s] == c) {\n                            vis[r * w + s] = true;\n\
    \                            q.push_back(r * w + s);\n                       \
    \ }\n                    }\n        }\n    return ans;\n}\nvoid compass() {\n\
    \    std::string dirs = \"UDLR\";\n    for (int len = 0; len <= 3; ++len)\n  \
    \      for (int m = 0; m < (1 << (4 * len)); ++m) {\n            std::string s,\
    \ t;\n            for (int k = 0; k < len; ++k) {\n                s += dirs[m\
    \ >> (4 * k) & 3];\n                t += dirs[m >> (4 * k + 2) & 3];\n       \
    \     }\n            auto z = adversarial_compass_survival(2, 3, s, t);\n    \
    \        auto brute = [&](auto &&self, int k, int r, int c) -> bool {\n      \
    \          if (r < 0 || c < 0 || r >= 2 || c >= 3)\n                    return\
    \ false;\n                if (k == len)\n                    return true;\n  \
    \              for (int a = 0; a < 2; ++a) {\n                    int v = r +\
    \ a * ((s[k] == 'D') - (s[k] == 'U')),\n                        u = c + a * ((s[k]\
    \ == 'R') - (s[k] == 'L'));\n                    if (v < 0 || u < 0 || v >= 2\
    \ || u >= 3)\n                        return false;\n                    bool\
    \ ok = false;\n                    for (int b = 0; b < 2; ++b)\n             \
    \           ok |= self(self, k + 1, v + b * ((t[k] == 'D') - (t[k] == 'U')),\n\
    \                                   u + b * ((t[k] == 'R') - (t[k] == 'L')));\n\
    \                    if (!ok)\n                        return false;\n       \
    \         }\n                return true;\n            };\n            for (int\
    \ i = 0; i < 6; ++i)\n                ck(z.contains({i / 3, i % 3}) == brute(brute,\
    \ 0, i / 3, i % 3));\n        }\n}\nvoid construction() {\n    for (int m = 0;\
    \ m < 64; ++m) {\n        auto p = bit(4, 5, 0);\n        for (int k = 0; k <\
    \ 6; ++k)\n            p[1 + k / 3][1 + k % 3] += (m >> k & 1);\n        auto\
    \ [a, b] = connected_ink_intersection(p);\n        ck(comps(a, '1') == 1 && comps(b,\
    \ '1') == 1);\n        for (int i = 0; i < 4; ++i)\n            for (int j = 0;\
    \ j < 5; ++j)\n                ck(((a[i][j] == '1') && (b[i][j] == '1')) == (p[i][j]\
    \ == '1'));\n    }\n    for (int h = 1; h <= 7; ++h)\n        for (int w = 1;\
    \ w <= 7; ++w)\n            for (int a = 1; a <= h; ++a)\n                for\
    \ (int b = 1; b <= w; ++b) {\n                    auto g = negative_window_positive_total(h,\
    \ w, a, b);\n                    ck(bool(g) == (h % a || w % b));\n          \
    \          if (!g)\n                        continue;\n                    auto\
    \ sum = [&](int r, int c, int n, int k) {\n                        long long val\
    \ = 0;\n                        for (int i = r; i < r + n; ++i)\n            \
    \                for (int j = c; j < c + k; ++j)\n                           \
    \     val += (*g)[i][j];\n                        return val;\n              \
    \      };\n                    ck(sum(0, 0, h, w) > 0);\n                    for\
    \ (int r = 0; r <= h - a; ++r)\n                        for (int c = 0; c <= w\
    \ - b; ++c)\n                            ck(sum(r, c, a, b) < 0);\n          \
    \      }\n    for (int a = 1; a <= 10; ++a)\n        for (int b = 1; b <= 10;\
    \ ++b)\n            for (int w = 3; w <= 11; ++w) {\n                auto g =\
    \ two_color_island_count_canvas(a, b, w);\n                ck(comps(g, '0') ==\
    \ a && comps(g, '1') == b);\n            }\n    for (int n = 1; n <= 5; ++n)\n\
    \        for (std::uint64_t a : {1ULL, 2ULL, 4ULL, 8ULL, 18ULL, 64ULL, 255ULL,\
    \ 1ULL << 62})\n            for (std::uint64_t b = 1; b <= 35; ++b) {\n      \
    \          auto v = two_distance_lattice_selection(n, a, b);\n               \
    \ std::set<std::pair<int, int>> used;\n                ck(int(v.size()) == n *\
    \ n);\n                for (auto p : v) {\n                    ck(p.r >= 0 &&\
    \ p.r < 2 * n && p.c >= 0 && p.c < 2 * n);\n                    for (auto [r,\
    \ c] : used) {\n                        std::uint64_t ds = (r - p.r) * (r - p.r)\
    \ + (c - p.c) * (c - p.c);\n                        ck(ds != a && ds != b);\n\
    \                    }\n                    ck(used.emplace(p.r, p.c).second);\n\
    \                }\n            }\n}\nvoid lines() {\n    for (int h : {2, 3})\
    \ {\n        int w = 5 - h;\n        for (int m = 0; m < 64; ++m) {\n        \
    \    auto g = bit(h, w, m);\n            int hist[7] = {}, best = 0;\n       \
    \     for (int a = 0; a < 1 << h; ++a)\n                for (int b = 0; b < 1\
    \ << w; ++b) {\n                    int erase = 0, ones = 0;\n               \
    \     for (int i = 0; i < h; ++i)\n                        for (int j = 0; j <\
    \ w; ++j) {\n                            erase += !(a >> i & 1) && !(b >> j &\
    \ 1) && g[i][j] == '1';\n                            ones += (g[i][j] == '1')\
    \ ^ (a >> i & 1) ^ (b >> j & 1);\n                        }\n                \
    \    ++hist[erase];\n                    best = std::max(best, ones);\n      \
    \          }\n            for (int k = 0; k <= 6; ++k)\n                for (unsigned\
    \ mod : {1u, 2u, 11u, 4294967295u})\n                    ck(row_column_erase_count(g,\
    \ k, mod) == unsigned(hist[k]) % mod);\n            auto p = maximum_heads_line_flips(g);\n\
    \            ck(p && p->heads == best);\n            for (int i : p->rows)\n \
    \               for (int j = 0; j < w; ++j)\n                    g[i][j] ^= 1;\n\
    \            for (int j : p->columns)\n                for (int i = 0; i < h;\
    \ ++i)\n                    g[i][j] ^= 1;\n            int score = 0;\n      \
    \      for (auto row : g)\n                for (char x : row)\n              \
    \      score += x == '1';\n            ck(score == best);\n        }\n    }\n\
    \    ck(!row_column_erase_count(Bits(17, std::string(17, '0')), 0));\n    ck(!maximum_heads_line_flips(Bits(21,\
    \ std::string(21, '0'))));\n}\nvoid floor_check() {\n    for (int m = 0; m < 512;\
    \ ++m) {\n        auto g = bit(3, 3, m);\n        for (auto &row : g)\n      \
    \      for (char &x : row)\n                x = x == '1' ? '#' : '.';\n      \
    \  StickyMagnetGrid ix(g);\n        int best = 0;\n        for (int a = 0; a <\
    \ 9; ++a) {\n            bool open = g[a / 3][a % 3] == '.';\n            std::vector<int>\
    \ q;\n            bool vis[9] = {};\n            if (open) {\n               \
    \ q.push_back(a);\n                vis[a] = 1;\n            }\n            for\
    \ (std::size_t k = 0; k < q.size(); ++k) {\n                int u = q[k];\n  \
    \              bool sticky = false;\n                std::vector<int> adj;\n \
    \               for (int v = 0; v < 9; ++v)\n                    if (abs(v / 3\
    \ - u / 3) + abs(v % 3 - u % 3) == 1) {\n                        adj.push_back(v);\n\
    \                        sticky |= g[v / 3][v % 3] == '#';\n                 \
    \   }\n                if (!sticky)\n                    for (int v : adj)\n \
    \                       if (!vis[v]) {\n                            q.push_back(v);\n\
    \                            vis[v] = 1;\n                        }\n        \
    \    }\n            best = std::max(best, int(q.size()));\n            ck(ix.reachable_count({a\
    \ / 3, a % 3}) == int(q.size()));\n            for (int b = 0; b < 9; ++b)\n \
    \               ck(ix.reachable({a / 3, a % 3}, {b / 3, b % 3}) == vis[b]);\n\
    \            if (!open)\n                continue;\n            auto slide = [&](int\
    \ u, int v) {\n                int dr = v / 3 - u / 3, dc = v % 3 - u % 3;\n \
    \               if (!dr || abs(dr) != abs(dc))\n                    return false;\n\
    \                for (int x = 1; x <= abs(dr); ++x)\n                    if (g[u\
    \ / 3 + x * (dr > 0 ? 1 : -1)][u % 3 + x * (dc > 0 ? 1 : -1)] != '.')\n      \
    \                  return false;\n                return true;\n            };\n\
    \            int d[9], cnt[9] = {};\n            std::fill(d, d + 9, -1);\n  \
    \          d[a] = 0;\n            cnt[a] = 1;\n            q = {a};\n        \
    \    for (size_t k = 0; k < q.size(); ++k) {\n                int u = q[k];\n\
    \                for (int v = 0; v < 9; ++v)\n                    if (slide(u,\
    \ v)) {\n                        if (d[v] < 0) {\n                           \
    \ d[v] = d[u] + 1;\n                            q.push_back(v);\n            \
    \            }\n                        if (d[v] == d[u] + 1)\n              \
    \              cnt[v] += cnt[u];\n                    }\n            }\n     \
    \       for (int b = 0; b < 9; ++b)\n                if (g[b / 3][b % 3] == '.')\
    \ {\n                    auto p = obstacle_bishop_route(g, {a / 3, a % 3}, {b\
    \ / 3, b % 3}, 2);\n                    ck(bool(p) == (d[b] >= 0));\n        \
    \            if (p) {\n                        ck(p->moves == d[b] && p->ways\
    \ == unsigned(cnt[b] % 2) &&\n                           int(p->stops.size())\
    \ == d[b] + 1 && p->stops.front() == Cell{a / 3, a % 3} &&\n                 \
    \          p->stops.back() == Cell{b / 3, b % 3});\n                        for\
    \ (size_t k = 1; k < p->stops.size(); ++k)\n                            ck(slide(p->stops[k\
    \ - 1].r * 3 + p->stops[k - 1].c,\n                                     p->stops[k].r\
    \ * 3 + p->stops[k].c));\n                    }\n                }\n        }\n\
    \        ck(ix.maximum() == best);\n    }\n}\nvoid covers() {\n    std::vector<int>\
    \ masks;\n    for (int t = 0; t < 3; ++t)\n        for (int b = t + 1; b <= 3;\
    \ ++b)\n            for (int l = 0; l < 3; ++l)\n                for (int r =\
    \ l + 1; r <= 3; ++r) {\n                    int m = 0;\n                    for\
    \ (int i = t; i < b; ++i)\n                        for (int j = l; j < r; ++j)\n\
    \                            m |= 1 << (3 * i + j);\n                    masks.push_back(m);\n\
    \                }\n    for (int m = 0; m < 512; ++m) {\n        int best = 99;\n\
    \        for (int a : masks)\n            if (a & m)\n                for (int\
    \ b : masks)\n                    if ((b & m) && !(b & a))\n                 \
    \       for (int c : masks)\n                            if ((c & m) && !(c &\
    \ (a | b)) && !(m & ~(a | b | c)))\n                                best = std::min(best,\
    \ std::popcount(unsigned(a | b | c)));\n        auto p = three_rectangle_one_cover(bit(3,\
    \ 3, m));\n        ck(bool(p) == (best != 99));\n        if (p) {\n          \
    \  ck(p->area == best);\n            int covered = 0;\n            for (auto x\
    \ : p->boxes) {\n                int s = 0;\n                for (int i = x.t;\
    \ i < x.b; ++i)\n                    for (int j = x.l; j < x.r; ++j)\n       \
    \                 s |= 1 << (3 * i + j);\n                ck((s & m) && !(s &\
    \ covered));\n                covered |= s;\n            }\n            ck(!(m\
    \ & ~covered) && std::popcount(unsigned(covered)) == best);\n        }\n    }\n\
    }\nint main() {\n    compass();\n    construction();\n    lines();\n    floor_check();\n\
    \    covers();\n    std::cout << checks << \" grid-08 checks OK\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/AdversarialCompassSurvival.hpp
  - daily/algorithm/ConnectedInkIntersection.hpp
  - daily/algorithm/NegativeWindowPositiveTotal.hpp
  - daily/algorithm/TwoColorIslandCountCanvas.hpp
  - daily/algorithm/RowColumnEraseCount.hpp
  - daily/algorithm/MaximumHeadsLineFlips.hpp
  - daily/algorithm/StickyMagnetGrid.hpp
  - daily/algorithm/TwoDistanceLatticeSelection.hpp
  - daily/algorithm/ObstacleBishopRoute.hpp
  - daily/algorithm/ThreeRectangleOneCover.hpp
  isVerificationFile: false
  path: tests/sequence_grid_08.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid_08.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid_08.cpp
- /library/tests/sequence_grid_08.cpp.html
title: tests/sequence_grid_08.cpp
---
