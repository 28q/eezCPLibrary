---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ArrowGridReroute.hpp
    title: "\u683C\u5B50\u306E\u6A5F\u80FD\u30B0\u30E9\u30D5\u3067\u6307\u5B9A\u7D42\
      \u70B9\u3078\u5230\u9054\u3055\u305B\u308B\u6700\u5C11\u65B9\u5411\u5909\u66F4"
  - icon: ':warning:'
    path: daily/algorithm/DiagonalPaletteAssignment.hpp
    title: "(i+j) mod K \u3054\u3068\u306B\u7570\u306A\u308B\u30E9\u30D9\u30EB\u3092\
      \u5272\u308A\u5F53\u3066\u308B\u6700\u5C0F\u5909\u66F4\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/DominoUnitAdditionPlan.hpp
    title: "\u96A3\u63A5\u4E8C\u30DE\u30B9\u3078\u306E\u540C\u6642\u52A0\u7B97\u3067\
      \u4E00\u81F4\u3055\u305B\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NoIsolatedRowFlipPlan.hpp
    title: "\u5B64\u7ACB\u30BB\u30EB\u304C\u306A\u3044\u3088\u3046\u306B\u884C\u3092\
      \u53CD\u8EE2\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedAppleCutCount.hpp
    title: "\u5404\u7247\u304C1\u30BB\u30EB\u4EE5\u4E0A\u3092\u542B\u3080\u4E8C\u5024\
      \u76E4\u306E K \u7247\u3078\u306E\u4E0A\u30FB\u5DE6\u9010\u6B21\u5207\u65AD\u9806\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/PalindromicPathRecolor.hpp
    title: "\u3059\u3079\u3066\u306E\u5358\u8ABF\u7D4C\u8DEF\u304C\u56DE\u6587\u306B\
      \u306A\u308B\u3088\u3046\u306B\u5857\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StockedStripePainting.hpp
    title: "\u8272\u5225\u500B\u6570\u4E0A\u9650\u4ED8\u304D\u5E452\u4EE5\u4E0A\u306E\
      \u5358\u8272\u5E2F\u306B\u3088\u308B\u5168\u76E4\u6577\u304D\u8A70\u3081"
  - icon: ':warning:'
    path: daily/algorithm/ThreePolyominoTiling.hpp
    title: "\u4E09\u679A\u306E\u30DD\u30EA\u30AA\u30DF\u30CE\u3092\u56DE\u3057\u3066\
      \ 4\xD74 \u306E\u76EE\u6A19\u306B\u6577\u304F"
  - icon: ':warning:'
    path: daily/algorithm/TriangularAdjacentRowSwaps.hpp
    title: "\u96A3\u63A5\u884C\u4EA4\u63DB\u3067\u4E0A\u4E09\u89D2\u90E8\u5206\u3092\
      \u96F6\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/VisibleABCBoard.hpp
    title: "\u884C\u30FB\u5217\u306E\u30E9\u30D9\u30EB\u6570\u3068\u6700\u521D\u306E\
      \u975E\u7A7A\u30E9\u30D9\u30EB\u6307\u5B9A\u306B\u3088\u308B\u914D\u7F6E\u69CB\
      \u6210"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  - icon: ':heavy_check_mark:'
    path: daily/optimization/RectangularAssignment.hpp
    title: "\u9577\u65B9\u5F62\u306E\u6700\u5C0F\u8CBB\u7528\u5272\u5F53"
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
  code: "#include \"../daily/algorithm/StockedStripePainting.hpp\"\n#include \"../daily/algorithm/VisibleABCBoard.hpp\"\
    \n#include \"../daily/algorithm/ThreePolyominoTiling.hpp\"\n#include \"../daily/algorithm/DiagonalPaletteAssignment.hpp\"\
    \n#include \"../daily/algorithm/NoIsolatedRowFlipPlan.hpp\"\n#include \"../daily/algorithm/DominoUnitAdditionPlan.hpp\"\
    \n#include \"../daily/algorithm/OrderedAppleCutCount.hpp\"\n#include \"../daily/algorithm/TriangularAdjacentRowSwaps.hpp\"\
    \n#include \"../daily/algorithm/PalindromicPathRecolor.hpp\"\n#include \"../daily/algorithm/ArrowGridReroute.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <set>\nusing namespace eez::daily::board;\n\
    int checks;\nvoid ck(bool x) {\n    ++checks;\n    assert(x);\n}\nBits bit(int\
    \ h, int w, int s) {\n    Bits p(h, std::string(w, '0'));\n    for (int i = 0;\
    \ i < h; ++i)\n        for (int j = 0; j < w; ++j)\n            p[i][j] += ((s\
    \ >> (i * w + j)) & 1);\n    return p;\n}\nMatrix mat(int h, int w, int s, int\
    \ m = 2) {\n    Matrix a(h, std::vector<std::int32_t>(w));\n    for (auto &r :\
    \ a)\n        for (auto &x : r) {\n            x = s % m;\n            s /= m;\n\
    \        }\n    return a;\n}\nint pc(int x) { return std::popcount(static_cast<unsigned>(x));\
    \ }\nvoid stripes() {\n    for (int h = 1; h <= 5; ++h)\n        for (int w =\
    \ 1; w <= 5; ++w)\n            for (int m = 0; m < 4096; m += 5) {\n         \
    \       int v = m;\n                std::vector<std::uint64_t> stock(3);\n   \
    \             for (auto &x : stock) {\n                    x = v % 16;\n     \
    \               v /= 16;\n                }\n                bool ok = false;\n\
    \                for (bool horiz : {false, true}) {\n                    int n\
    \ = horiz ? h : w, span = horiz ? w : h;\n                    for (int a = 0;\
    \ a <= n; ++a)\n                        for (int b = 0; b <= n - a; ++b) {\n \
    \                           int c = n - a - b;\n                            if\
    \ (a != 1 && b != 1 && c != 1 && std::uint64_t(a * span) <= stock[0] &&\n    \
    \                            std::uint64_t(b * span) <= stock[1] && std::uint64_t(c\
    \ * span) <= stock[2])\n                                ok = true;\n         \
    \               }\n                }\n                auto p = stocked_stripe_painting(h,\
    \ w, stock);\n                ck(bool(p) == ok);\n                if (p) {\n \
    \                   int begin = 0;\n                    std::set<size_t> used;\n\
    \                    for (auto s : p->runs) {\n                        int span\
    \ = p->horizontal ? w : h;\n                        ck(s.begin == begin && s.end\
    \ - s.begin >= 2 && used.insert(s.color).second &&\n                         \
    \  std::uint64_t((s.end - s.begin) * span) <= stock[s.color]);\n             \
    \           begin = s.end;\n                    }\n                    ck(begin\
    \ == (p->horizontal ? h : w));\n                }\n            }\n}\nstd::pair<std::string,\
    \ std::string> clues(const Bits &g) {\n    int n = int(g.size());\n    std::string\
    \ a(n, '.'), b(n, '.');\n    for (int i = 0; i < n; ++i) {\n        std::set<char>\
    \ r, c;\n        for (int j = 0; j < n; ++j) {\n            if (g[i][j] != '.')\
    \ {\n                if (a[i] == '.')\n                    a[i] = g[i][j];\n \
    \               r.insert(g[i][j]);\n            }\n            if (g[j][i] !=\
    \ '.') {\n                if (b[i] == '.')\n                    b[i] = g[j][i];\n\
    \                c.insert(g[j][i]);\n            }\n        }\n        if (r.size()\
    \ != 3 || c.size() != 3)\n            return {\"\", \"\"};\n    }\n    return\
    \ {a, b};\n}\nvoid abcboard() {\n    std::set<std::pair<std::string, std::string>>\
    \ good;\n    std::string r = \"ABC\";\n    Bits opts;\n    do {\n        opts.push_back(r);\n\
    \    } while (std::next_permutation(r.begin(), r.end()));\n    for (auto a : opts)\n\
    \        for (auto b : opts)\n            for (auto c : opts)\n              \
    \  good.insert(clues({a, b, c}));\n    auto clue = [](int x) {\n        std::string\
    \ s;\n        for (int j = 0; j < 3; ++j) {\n            s += char('A' + x % 3);\n\
    \            x /= 3;\n        }\n        return s;\n    };\n    for (int i = 0;\
    \ i < 27; ++i)\n        for (int j = 0; j < 27; ++j) {\n            auto a = clue(i),\
    \ b = clue(j);\n            auto x = visible_abc_board(a, b);\n            ck(bool(x)\
    \ == bool(good.count({a, b})));\n            if (x)\n                ck(clues(*x)\
    \ == std::pair{a, b});\n        }\n}\nint rot(int k, int t) {\n    while (t--)\
    \ {\n        int r = k / 4, c = k % 4;\n        k = 4 * c + 3 - r;\n    }\n  \
    \  return k;\n}\nvoid poly() {\n    std::array<int, 5> choices{0, 1, 3, 17, 19};\n\
    \    for (int a : choices)\n        for (int b : choices)\n            for (int\
    \ c : choices) {\n                std::array<Bits, 3> p{bit(4, 4, a), bit(4, 4,\
    \ b), bit(4, 4, c)};\n                std::set<int> reachable{0};\n          \
    \      for (int m : {a, b, c}) {\n                    std::set<int> next;\n  \
    \                  for (int s : reachable)\n                        for (int t\
    \ = 0; t < 4; ++t)\n                            for (int r = -3; r <= 3; ++r)\n\
    \                                for (int j = -3; j <= 3; ++j) {\n           \
    \                         int add = 0;\n                                    bool\
    \ ok = true;\n                                    for (int k = 0; k < 16; ++k)\n\
    \                                        if ((m >> k) & 1) {\n               \
    \                             int x = rot(k, t), y = x / 4 + r, z = x % 4 + j;\n\
    \                                            if (y < 0 || z < 0 || y >= 2 || z\
    \ >= 3) {\n                                                ok = false;\n     \
    \                                           break;\n                         \
    \                   }\n                                            add |= 1 <<\
    \ (4 * y + z);\n                                        }\n                  \
    \                  if (ok && !(s & add))\n                                   \
    \     next.insert(s | add);\n                                }\n             \
    \       reachable = next;\n                }\n                for (int m = 0;\
    \ m < 64; ++m) {\n                    int goal = 0;\n                    for (int\
    \ k = 0; k < 6; ++k)\n                        if ((m >> k) & 1)\n            \
    \                goal |= 1 << ((k / 3) * 4 + k % 3);\n                    auto\
    \ v = three_polyomino_tiling(p, bit(4, 4, goal));\n                    ck(bool(v)\
    \ == bool(reachable.count(goal)));\n                    if (v) {\n           \
    \             int placed = 0, zz = 0;\n                        for (int mask :\
    \ {a, b, c}) {\n                            auto s = (*v)[zz++];\n           \
    \                 for (int k = 0; k < 16; ++k)\n                             \
    \   if ((mask >> k) & 1) {\n                                    int x = rot(k,\
    \ s.quarter_turns), i = x / 4 + s.dr, j = x % 4 + s.dc;\n                    \
    \                ck(i >= 0 && j >= 0 && i < 4 && j < 4 && !(placed >> (4 * i +\
    \ j) & 1));\n                                    placed |= 1 << (4 * i + j);\n\
    \                                }\n                        }\n              \
    \          ck(placed == goal);\n                    }\n                }\n   \
    \         }\n}\nvoid colors() {\n    for (int s = 0; s < 729; s += 3) {\n    \
    \    auto p = mat(2, 3, s, 3);\n        Matrix price = {{1, 4, 2}, {7, 0, 2},\
    \ {3, 5, 2}};\n        for (int k = 1; k <= 3; ++k) {\n            std::array<int,\
    \ 3> a{0, 1, 2};\n            int best = 999;\n            do {\n            \
    \    int z = 0;\n                for (int r = 0; r < 2; ++r)\n               \
    \     for (int c = 0; c < 3; ++c)\n                        z += price[p[r][c]][a[(r\
    \ + c) % k]];\n                best = std::min(best, z);\n            } while\
    \ (std::next_permutation(a.begin(), a.end()));\n            auto v = diagonal_palette_assignment(p,\
    \ k, price);\n            ck(v && v->cost == best && int(std::set<int>(v->palette.begin(),\
    \ v->palette.end()).size()) == k);\n            int z = 0;\n            for (int\
    \ i = 0; i < 2; ++i)\n                for (int j = 0; j < 3; ++j)\n          \
    \          z += price[p[i][j]][v->palette[(i + j) % k]];\n            ck(z ==\
    \ best);\n        }\n    }\n}\nbool isolated(const Bits &p) {\n    int h = int(p.size()),\
    \ w = int(p[0].size());\n    for (int i = 0; i < h; ++i)\n        for (int j =\
    \ 0; j < w; ++j) {\n            bool ok = false;\n            for (int r = 0;\
    \ r < h; ++r)\n                for (int c = 0; c < w; ++c)\n                 \
    \   if (std::abs(i - r) + std::abs(j - c) == 1 && p[i][j] == p[r][c])\n      \
    \                  ok = true;\n            if (!ok)\n                return true;\n\
    \        }\n    return false;\n}\nbool palpaths(const Bits &p) {\n    int h =\
    \ int(p.size()), w = int(p[0].size());\n    std::string steps(h - 1, 'D');\n \
    \   steps += std::string(w - 1, 'R');\n    do {\n        std::string s(1, p[0][0]);\n\
    \        int i = 0, j = 0;\n        for (char c : steps) {\n            if (c\
    \ == 'D')\n                ++i;\n            else\n                ++j;\n    \
    \        s += p[i][j];\n        }\n        if (!std::equal(s.begin(), s.end(),\
    \ s.rbegin()))\n            return false;\n    } while (std::next_permutation(steps.begin(),\
    \ steps.end()));\n    return true;\n}\nvoid flip() {\n    for (int h = 1; h <=\
    \ 3; ++h)\n        for (int w = 1; w <= 3; ++w) {\n            int n = 1 << (h\
    \ * w);\n            std::vector<int> good;\n            for (int s = 0; s < n;\
    \ ++s)\n                if (palpaths(bit(h, w, s)))\n                    good.push_back(s);\n\
    \            for (int s = 0; s < n; ++s) {\n                auto a = bit(h, w,\
    \ s);\n                std::vector<std::uint32_t> rp(h);\n                for\
    \ (int i = 0; i < h; ++i)\n                    rp[i] = (s + i) % 4;\n        \
    \        int best = 999;\n                auto apply = [&](int mask) {\n     \
    \               auto x = a;\n                    for (int i = 0; i < h; ++i)\n\
    \                        if ((mask >> i) & 1)\n                            for\
    \ (auto &c : x[i])\n                                c ^= 1;\n                \
    \    return x;\n                };\n                for (int m = 0; m < (1 <<\
    \ h); ++m)\n                    if (!isolated(apply(m))) {\n                 \
    \       int cost = 0;\n                        for (int i = 0; i < h; ++i)\n \
    \                           if ((m >> i) & 1)\n                              \
    \  cost += rp[i];\n                        best = std::min(best, cost);\n    \
    \                }\n                auto rows = no_isolated_row_flip_plan(a, rp);\n\
    \                ck(bool(rows) == (best < 999));\n                if (rows) {\n\
    \                    ck(rows->cost == std::uint64_t(best));\n                \
    \    int v = 0;\n                    for (int i : rows->rows)\n              \
    \          v |= 1 << i;\n                    ck(!isolated(apply(v)));\n      \
    \          }\n                std::vector<std::vector<std::uint32_t>> weight(h,\
    \ std::vector<std::uint32_t>(w));\n                for (int i = 0; i < h; ++i)\n\
    \                    for (int j = 0; j < w; ++j)\n                        weight[i][j]\
    \ = (s + i * 3 + j) % 6;\n                best = 999;\n                for (int\
    \ t : good) {\n                    int z = 0;\n                    for (int k\
    \ = 0; k < h * w; ++k)\n                        if (((s ^ t) >> k) & 1)\n    \
    \                        z += weight[k / w][k % w];\n                    best\
    \ = std::min(best, z);\n                }\n                auto v = palindromic_path_recolor(a,\
    \ weight);\n                ck(v.cost == std::uint64_t(best));\n             \
    \   auto x = a;\n                for (auto c : v.flips)\n                    x[c.r][c.c]\
    \ ^= 1;\n                ck(palpaths(x));\n            }\n        }\n}\nvoid domino()\
    \ {\n    Matrix zero = mat(2, 3, 0);\n    std::set<Matrix> good{zero};\n    std::vector<Matrix>\
    \ st{zero};\n    for (size_t i = 0; i < st.size(); ++i)\n        for (int a =\
    \ 0; a < 6; ++a)\n            for (int b = 0; b < a; ++b)\n                if\
    \ (std::abs(a % 3 - b % 3) + std::abs(a / 3 - b / 3) == 1 && st[i][a / 3][a %\
    \ 3] < 2 &&\n                    st[i][b / 3][b % 3] < 2) {\n                \
    \    auto x = st[i];\n                    ++x[a / 3][a % 3];\n               \
    \     ++x[b / 3][b % 3];\n                    if (good.insert(x).second)\n   \
    \                     st.push_back(x);\n                }\n    for (int s = 0;\
    \ s < 729; ++s) {\n        auto q = mat(2, 3, s, 3);\n        auto v = domino_unit_addition_plan(zero,\
    \ q);\n        ck(bool(v) == bool(good.count(q)));\n        if (v) {\n       \
    \     auto x = zero;\n            std::int64_t total = 0;\n            for (auto\
    \ r : v->runs) {\n                ck(std::abs(r.a.r - r.b.r) + std::abs(r.a.c\
    \ - r.b.c) == 1 && r.repeat > 0);\n                x[r.a.r][r.a.c] += int(r.repeat);\n\
    \                x[r.b.r][r.b.c] += int(r.repeat);\n                total += r.repeat;\n\
    \            }\n            ck(x == q && total == v->moves);\n        }\n    }\n\
    }\nvoid apples() {\n    for (int s = 0; s < 512; ++s) {\n        auto a = bit(3,\
    \ 3, s);\n        auto has = [&](int r, int c, int b, int w) {\n            for\
    \ (int i = r; i < b; ++i)\n                for (int j = c; j < w; ++j)\n     \
    \               if (a[i][j] == '1')\n                        return true;\n  \
    \          return false;\n        };\n        auto dfs = [&](auto &&self, int\
    \ r, int c, int k) -> int {\n            if (k == 1)\n                return has(r,\
    \ c, 3, 3);\n            int v = 0;\n            for (int i = r + 1; i < 3; ++i)\n\
    \                if (has(r, c, i, 3))\n                    v += self(self, i,\
    \ c, k - 1);\n            for (int j = c + 1; j < 3; ++j)\n                if\
    \ (has(r, c, 3, j))\n                    v += self(self, r, j, k - 1);\n     \
    \       return v;\n        };\n        for (int k = 1; k <= 6; ++k)\n        \
    \    for (std::uint32_t mod : {1U, 7U, UINT32_MAX})\n                ck(ordered_apple_cut_count(a,\
    \ k, mod) == std::uint32_t(dfs(dfs, 0, 0, k)) % mod);\n    }\n}\nvoid triangle()\
    \ {\n    for (int s = 0; s < 512; ++s) {\n        auto p = bit(3, 3, s);\n   \
    \     std::vector<int> a{0, 1, 2};\n        int best = 99;\n        do {\n   \
    \         bool ok = true;\n            for (int i = 0; i < 3; ++i)\n         \
    \       for (int j = i + 1; j < 3; ++j)\n                    if (p[a[i]][j] ==\
    \ '1')\n                        ok = false;\n            if (ok) {\n         \
    \       int d = (a[0] > a[1]) + (a[0] > a[2]) + (a[1] > a[2]);\n             \
    \   best = std::min(best, d);\n            }\n        } while (std::next_permutation(a.begin(),\
    \ a.end()));\n        auto v = triangular_adjacent_row_swaps(p);\n        ck(bool(v)\
    \ == (best != 99));\n        if (v) {\n            ck(v->swaps == best);\n   \
    \         for (auto r : v->lifts)\n                for (int i = r.from; i > r.to;\
    \ --i)\n                    std::swap(p[i], p[i - 1]);\n            for (int i\
    \ = 0; i < 3; ++i)\n                for (int j = i + 1; j < 3; ++j)\n        \
    \            ck(p[i][j] == '0');\n        }\n    }\n}\nvoid arrows() {\n    for\
    \ (int code = 0; code < 15625; code += 7) {\n        int n = code;\n        Bits\
    \ a(2, std::string(3, '#'));\n        for (auto &r : a)\n            for (auto\
    \ &c : r) {\n                c = \"URDL#\"[n % 5];\n                n /= 5;\n\
    \            }\n        if (a[0][0] == '#' || a[1][2] == '#')\n            continue;\n\
    \        std::pair<int, int> best{99, 99};\n        std::string route;\n     \
    \   auto dfs = [&](auto &&self, int x, int visited, int edits) -> void {\n   \
    \         if (x == 5) {\n                best = std::min(best, std::pair{edits,\
    \ int(route.size())});\n                return;\n            }\n            for\
    \ (int d = 0; d < 4; ++d) {\n                int r = x / 3 + std::array<int, 4>{-1,\
    \ 0, 1, 0}[d],\n                    c = x % 3 + std::array<int, 4>{0, 1, 0, -1}[d];\n\
    \                if (r < 0 || c < 0 || r >= 2 || c >= 3 || a[r][c] == '#' || (visited\
    \ >> (3 * r + c) & 1))\n                    continue;\n                char ch\
    \ = \"URDL\"[d];\n                route += ch;\n                self(self, 3 *\
    \ r + c, visited | (1 << (3 * r + c)), edits + (a[x / 3][x % 3] != ch));\n   \
    \             route.pop_back();\n            }\n        };\n        dfs(dfs, 0,\
    \ 1, 0);\n        auto v = arrow_grid_reroute(a, {0, 0}, {1, 2});\n        ck(bool(v)\
    \ == (best.first != 99));\n        if (v) {\n            ck(int(v->changes.size())\
    \ == best.first && int(v->path.size()) == best.second + 1);\n            for (auto\
    \ ch : v->changes)\n                a[ch.cell.r][ch.cell.c] = ch.direction;\n\
    \            for (size_t k = 0; k + 1 < v->path.size(); ++k) {\n             \
    \   auto x = v->path[k], y = v->path[k + 1];\n                char c = a[x.r][x.c];\n\
    \                ck(y.r - x.r == (c == 'D') - (c == 'U') && y.c - x.c == (c ==\
    \ 'R') - (c == 'L'));\n            }\n        }\n    }\n}\nint main() {\n    stripes();\n\
    \    abcboard();\n    poly();\n    colors();\n    flip();\n    domino();\n   \
    \ apples();\n    triangle();\n    arrows();\n    ck(domino_unit_addition_plan({{INT32_MIN,\
    \ INT32_MIN}}, {{INT32_MAX, INT32_MAX}})->moves == UINT32_MAX);\n    std::cout\
    \ << \"grid batch 05: \" << checks << \" assertions passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/StockedStripePainting.hpp
  - daily/algorithm/VisibleABCBoard.hpp
  - daily/algorithm/ThreePolyominoTiling.hpp
  - daily/algorithm/DiagonalPaletteAssignment.hpp
  - daily/optimization/RectangularAssignment.hpp
  - daily/algorithm/NoIsolatedRowFlipPlan.hpp
  - daily/algorithm/DominoUnitAdditionPlan.hpp
  - daily/graph/MaxFlow.hpp
  - daily/algorithm/OrderedAppleCutCount.hpp
  - daily/algorithm/TriangularAdjacentRowSwaps.hpp
  - daily/algorithm/PalindromicPathRecolor.hpp
  - daily/algorithm/ArrowGridReroute.hpp
  isVerificationFile: false
  path: tests/sequence_grid_05.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid_05.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid_05.cpp
- /library/tests/sequence_grid_05.cpp.html
title: tests/sequence_grid_05.cpp
---
