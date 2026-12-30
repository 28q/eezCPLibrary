---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CascadeTriangleToggle.hpp
    title: "\u4E0B\u65B9\u3078\u4E00\u6BB5\u305A\u3064\u5E83\u304C\u308B\u4E09\u89D2\
      \u5F62\u53CD\u8EE2\u306E\u6700\u5C0F\u64CD\u4F5C\u5217"
  - icon: ':warning:'
    path: daily/algorithm/FallingBallChutes.hpp
    title: "\u5217\u3054\u3068\u306E\u5230\u9054\u500B\u6570\u6307\u5B9A\u3092\u6E80\
      \u305F\u3059\u6709\u5411\u683C\u5B50\u9077\u79FB\u884C\u5217\u306E\u6700\u5C0F\
      \u9AD8\u3055"
  - icon: ':warning:'
    path: daily/algorithm/FashionModelUpgrades.hpp
    title: "\u65E2\u5B58\u914D\u7F6E\u3092\u4FDD\u3064\u884C\u30FB\u5217\u304A\u3088\
      \u3073\u5BFE\u89D2\u7DDA\u306E\u975E\u885D\u7A81\u91CD\u307F\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/NeighborSignMaximum.hpp
    title: "\u96A3\u308A\u5408\u3046\u4E8C\u6570\u306E\u7B26\u53F7\u53CD\u8EE2\u3067\
      \u76E4\u9762\u548C\u3092\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/PalindromicCrosswordFill.hpp
    title: "\u5168\u6C34\u5E73\u30FB\u5782\u76F4\u6975\u5927\u9023\u7D9A\u533A\u9593\
      \u306E\u56DE\u6587\u5236\u7D04\u306B\u3088\u308B\u5F37\u5236\u30E9\u30D9\u30EB"
  - icon: ':warning:'
    path: daily/algorithm/PursuitBoundaryEscape.hpp
    title: "\u8907\u6570\u59CB\u70B9\u306E\u6700\u65E9\u5230\u9054\u6642\u523B\u3092\
      \u53B3\u5BC6\u306B\u4E0B\u56DE\u308B\u5883\u754C\u3078\u306E\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/RectangularDigMilestones.hpp
    title: "\u77E9\u5F62\u5185\u306E\u5168\u30BB\u30EB\u304C\u633F\u5165\u6E08\u307F\
      \u306B\u306A\u308B\u6700\u65E9\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/SeededAlphabetRectangles.hpp
    title: "\u7570\u306A\u308B\u65E2\u5B58\u30E9\u30D9\u30EB\u3092\u542B\u3080\u8EF8\
      \u5E73\u884C\u9577\u65B9\u5F62\u306E\u6577\u304D\u8A70\u3081"
  - icon: ':warning:'
    path: daily/algorithm/SolidRectangleColumnShuffle.hpp
    title: "\u4E00\u5EA6\u3060\u3051\u5217\u3092\u4E26\u3079\u66FF\u3048\u305F\u76E4\
      \u306E\u6700\u5927\u5168\u9ED2\u9577\u65B9\u5F62"
  - icon: ':warning:'
    path: daily/algorithm/TwinHarvestDescent.hpp
    title: "\u4E8C\u672C\u306E\u5358\u8ABF\u4E0B\u964D\u8DEF\u306E\u548C\u96C6\u5408\
      \u91CD\u307F\u6700\u5927\u5316"
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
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
  code: "#include \"../daily/algorithm/FashionModelUpgrades.hpp\"\n#include \"../daily/algorithm/FallingBallChutes.hpp\"\
    \n#include \"../daily/algorithm/SeededAlphabetRectangles.hpp\"\n#include \"../daily/algorithm/SolidRectangleColumnShuffle.hpp\"\
    \n#include \"../daily/algorithm/CascadeTriangleToggle.hpp\"\n#include \"../daily/algorithm/NeighborSignMaximum.hpp\"\
    \n#include \"../daily/algorithm/PursuitBoundaryEscape.hpp\"\n#include \"../daily/algorithm/TwinHarvestDescent.hpp\"\
    \n#include \"../daily/algorithm/PalindromicCrosswordFill.hpp\"\n#include \"../daily/algorithm/RectangularDigMilestones.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <set>\n#include <random>\n\
    #include <array>\nusing namespace eez::daily::board;\nint checks;\nvoid ck(bool\
    \ v) {\n    ++checks;\n    assert(v);\n}\nBits bits(int h, int w, int m) {\n \
    \   Bits g(h, std::string(w, '0'));\n    for (int k = 0; k < h * w; ++k)\n   \
    \     g[k / w][k % w] += m >> k & 1;\n    return g;\n}\nbool fashion_ok(const\
    \ Bits &g) {\n    auto n = int(g.size());\n    for (int u = 0; u < n * n; ++u)\n\
    \        for (int v = u + 1; v < n * n; ++v) {\n            auto c = g[u / n][u\
    \ % n], z = g[v / n][v % n];\n            if ((c == 'o' || c == 'x') && (z ==\
    \ 'o' || z == 'x') && (u / n == v / n || u % n == v % n))\n                return\
    \ false;\n            if ((c == 'o' || c == '+') && (z == 'o' || z == '+') &&\
    \ abs(u / n - v / n) == abs(u % n - v % n))\n                return false;\n \
    \       }\n    return true;\n}\nvoid fashion() {\n    for (int m = 0; m < 256;\
    \ ++m) {\n        Bits g(2, \"..\");\n        for (int k = 0; k < 4; ++k)\n  \
    \          g[k / 2][k % 2] = \".x+o\"[(m >> (2 * k)) & 3];\n        int best =\
    \ -1;\n        for (int z = 0; z < 256; ++z)\n            if ((m & z) == m) {\n\
    \                Bits p(2, \"..\");\n                for (int k = 0; k < 4; ++k)\n\
    \                    p[k / 2][k % 2] = \".x+o\"[(z >> (2 * k)) & 3];\n       \
    \         if (fashion_ok(p))\n                    best = std::max(best, std::popcount(unsigned(z)));\n\
    \            }\n        auto out = fashion_model_upgrades(g);\n        ck(bool(out)\
    \ == (best >= 0));\n        if (out) {\n            ck(out->score == best && fashion_ok(out->board));\n\
    \            for (auto [p, t] : out->edits)\n                g[p.r][p.c] = t;\n\
    \            ck(g == out->board);\n        }\n    }\n}\nvoid falling() {\n   \
    \ for (int w = 1; w <= 6; ++w) {\n        std::vector<int> cnt(w);\n        auto\
    \ rec = [&](auto &&self, int j, int left) -> void {\n            if (j + 1 < w)\
    \ {\n                for (int n = 0; n <= left; ++n) {\n                    cnt[j]\
    \ = n;\n                    self(self, j + 1, left - n);\n                }\n\
    \                return;\n            }\n            cnt[j] = left;\n        \
    \    auto z = falling_ball_chutes(cnt);\n            ck(bool(z) == bool(cnt.front()\
    \ && cnt.back()));\n            if (!z)\n                return;\n           \
    \ std::vector<int> order, hist(w);\n            for (int c = 0; c < w; ++c)\n\
    \                for (int t = 0; t < cnt[c]; ++t)\n                    order.push_back(c);\n\
    \            int best = w;\n            do {\n                int cost = 0;\n\
    \                for (int c = 0; c < w; ++c)\n                    cost = std::max(cost,\
    \ abs(c - order[c]));\n                best = std::min(best, cost);\n        \
    \    } while (std::next_permutation(order.begin(), order.end()));\n          \
    \  ck(int(z->size()) == best + 1);\n            for (int c = 0; c < w; ++c) {\n\
    \                int x = c;\n                for (auto row : *z) {\n         \
    \           ck(row.front() == '.' && row.back() == '.');\n                   \
    \ x += (row[x] == char(92)) - (row[x] == '/');\n                }\n          \
    \      ++hist[x];\n            }\n            ck(cnt == hist);\n        };\n \
    \       rec(rec, 0, w);\n    }\n}\nvoid cake() {\n    for (int m = 1; m < 512;\
    \ ++m) {\n        Bits g(3, \"???\");\n        for (int k = 0; k < 9; ++k)\n \
    \           if (m >> k & 1)\n                g[k / 3][k % 3] = char('A' + k);\n\
    \        auto r = seeded_alphabet_rectangles(g);\n        for (int k = 0; k <\
    \ 9; ++k) {\n            ck(r[k / 3][k % 3] >= 'A' && r[k / 3][k % 3] <= 'I');\n\
    \            if (m >> k & 1) {\n                ck(r[k / 3][k % 3] == g[k / 3][k\
    \ % 3]);\n                std::vector<int> v;\n                for (int x = 0;\
    \ x < 9; ++x)\n                    if (r[x / 3][x % 3] == g[k / 3][k % 3])\n \
    \                       v.push_back(x);\n                for (int a : v)\n   \
    \                 for (int b : v)\n                        ck(r[a / 3][b % 3]\
    \ == r[a / 3][a % 3]);\n            }\n        }\n    }\n}\nvoid shuffle() {\n\
    \    for (int m = 0; m < 512; ++m) {\n        auto g = bits(3, 3, m);\n      \
    \  std::array<int, 3> a{0, 1, 2};\n        int best = 0;\n        do {\n     \
    \       for (int t = 0; t < 3; ++t)\n                for (int b = t + 1; b <=\
    \ 3; ++b)\n                    for (int l = 0; l < 3; ++l)\n                 \
    \       for (int r = l + 1; r <= 3; ++r) {\n                            bool yes\
    \ = true;\n                            for (int y = t; y < b; ++y)\n         \
    \                       for (int x = l; x < r; ++x)\n                        \
    \            yes &= g[y][a[x]] == '1';\n                            if (yes)\n\
    \                                best = std::max(best, (b - t) * (r - l));\n \
    \                       }\n        } while (std::next_permutation(a.begin(), a.end()));\n\
    \        auto r = solid_rectangle_column_shuffle(g);\n        ck(r.area == best\
    \ && int(std::set<int>(r.columns.begin(), r.columns.end()).size()) == 3);\n  \
    \      ck((r.bottom - r.top) * r.width == r.area);\n        for (int i = r.top;\
    \ i < r.bottom; ++i)\n            for (int j = 0; j < r.width; ++j)\n        \
    \        ck(g[i][r.columns[j]] == '1');\n    }\n}\nvoid cascade() {\n    std::vector<int>\
    \ minimum(512, 99);\n    for (int subset = 0; subset < 512; ++subset) {\n    \
    \    int target = 0;\n        for (int u = 0; u < 9; ++u)\n            if (subset\
    \ >> u & 1)\n                for (int v = 0; v < 9; ++v)\n                   \
    \ if (v / 3 - u / 3 >= abs(v % 3 - u % 3))\n                        target ^=\
    \ 1 << v;\n        minimum[target] = std::min(minimum[target], std::popcount(unsigned(subset)));\n\
    \    }\n    for (int m = 0; m < 512; ++m) {\n        int src = (m * 79) % 512,\
    \ goal = src ^ m;\n        auto v = cascade_triangle_toggle(bits(3, 3, src), bits(3,\
    \ 3, goal));\n        ck(int(v.size()) == minimum[m]);\n        for (auto a :\
    \ v)\n            for (int k = 0; k < 9; ++k)\n                if (k / 3 - a.r\
    \ >= abs(k % 3 - a.c))\n                    src ^= 1 << k;\n        ck(src ==\
    \ goal);\n    }\n}\nvoid signs() {\n    std::vector<int> q{0};\n    std::set<int>\
    \ seen{0};\n    for (size_t i = 0; i < q.size(); ++i)\n        for (int a = 0;\
    \ a < 6; ++a)\n            for (int b = a + 1; b < 6; ++b)\n                if\
    \ (abs(a / 3 - b / 3) + abs(a % 3 - b % 3) == 1) {\n                    int y\
    \ = q[i] ^ (1 << a) ^ (1 << b);\n                    if (seen.insert(y).second)\n\
    \                        q.push_back(y);\n                }\n    for (int m =\
    \ 0; m < 729; ++m) {\n        auto t = m;\n        Matrix g(2, std::vector<std::int32_t>(3));\n\
    \        long long best = -100;\n        for (int k = 0; k < 6; ++k) {\n     \
    \       g[k / 3][k % 3] = t % 3 - 1;\n            t /= 3;\n        }\n       \
    \ for (int a : q) {\n            long long z = 0;\n            for (int i = 0;\
    \ i < 6; ++i)\n                z += (a >> i & 1 ? -1 : 1) * g[i / 3][i % 3];\n\
    \            best = std::max(best, z);\n        }\n        auto p = neighbor_sign_maximum(g);\n\
    \        ck(p.sum == best);\n        for (auto [a, b] : p.steps) {\n         \
    \   ck(abs(a.r - b.r) + abs(a.c - b.c) == 1);\n            g[a.r][a.c] *= -1;\n\
    \            g[b.r][b.c] *= -1;\n        }\n        long long sum = 0;\n     \
    \   for (auto row : g)\n            for (int x : row)\n                sum +=\
    \ x;\n        ck(sum == p.sum);\n    }\n    ck(neighbor_sign_maximum({{INT32_MIN,\
    \ 0}}).sum == 2147483648LL);\n}\nvoid pursuit() {\n    for (int m = 0; m < 512;\
    \ ++m)\n        if (!(m >> 4 & 1)) {\n            auto g = bits(3, 3, m);\n  \
    \          for (auto &row : g)\n                for (char &c : row)\n        \
    \            c = c == '1' ? '#' : '.';\n            for (int mask = 0; mask <\
    \ 16; ++mask) {\n                int danger = 0;\n                std::vector<Cell>\
    \ v;\n                for (int j = 0; j < 4; ++j) {\n                    int k\
    \ = 2 * j;\n                    if ((mask >> j & 1) && !(m >> k & 1)) {\n    \
    \                    danger |= 1 << k;\n                        v.push_back({k\
    \ / 3, k % 3});\n                    }\n                }\n                auto\
    \ expand = [&](int a) {\n                    int b = a;\n                    for\
    \ (int k = 0; k < 9; ++k)\n                        for (int x = 0; x < 9; ++x)\n\
    \                            if ((a >> k & 1) && abs(k / 3 - x / 3) + abs(k %\
    \ 3 - x % 3) == 1 && !(m >> x & 1))\n                                b |= 1 <<\
    \ x;\n                    return b;\n                };\n                int soon\
    \ = expand(danger);\n                bool can = (expand(1 << 4) & ~soon & ~(1\
    \ << 4)) != 0;\n                auto p = pursuit_boundary_escape(g, {1, 1}, v);\n\
    \                ck(bool(p) == can);\n                if (p) {\n             \
    \       ck(p->size() == 1);\n                    auto d = std::string(\"URDL\"\
    ).find((*p)[0]);\n                    int end = (1 + detail::dr[d]) * 3 + 1 +\
    \ detail::dc[d];\n                    ck(!((m | soon) >> end & 1));\n        \
    \        }\n            }\n        }\n}\nvoid harvest() {\n    std::mt19937 rng(99);\n\
    \    for (int z = 0; z < 200; ++z) {\n        Matrix g(4, std::vector<std::int32_t>(3));\n\
    \        for (auto &row : g)\n            for (auto &x : row)\n              \
    \  x = int(rng() % 19) - 9;\n        int a = rng() % 3, b = rng() % 3;\n     \
    \   std::vector<std::vector<int>> all[3];\n        for (int s = 0; s < 3; ++s)\
    \ {\n            std::vector<int> p{s};\n            auto rec = [&](auto &&self)\
    \ {\n                if (p.size() == 4) {\n                    all[s].push_back(p);\n\
    \                    return;\n                }\n                for (int i =\
    \ 0; i < 3; ++i)\n                    if (abs(p.back() - i) <= 1) {\n        \
    \                p.push_back(i);\n                        self(self);\n      \
    \                  p.pop_back();\n                    }\n            };\n    \
    \        rec(rec);\n        }\n        int best = -999;\n        for (auto &x\
    \ : all[a])\n            for (auto &y : all[b]) {\n                int sum = 0;\n\
    \                for (int i = 0; i < 4; ++i)\n                    sum += g[i][x[i]]\
    \ + (x[i] == y[i] ? 0 : g[i][y[i]]);\n                best = std::max(best, sum);\n\
    \            }\n        auto r = twin_harvest_descent(g, a, b);\n        ck(r.sum\
    \ == best);\n        int tot = 0;\n        for (int i = 0; i < 4; ++i) {\n   \
    \         auto [x, y] = r.col_pairs[i];\n            ck(abs(x - a) <= 1 && abs(y\
    \ - b) <= 1);\n            tot += g[i][x] + (x == y ? 0 : g[i][y]);\n        \
    \    a = x;\n            b = y;\n        }\n        ck(tot == best);\n    }\n\
    }\nvoid crossword() {\n    for (int m = 0; m < 4096; ++m) {\n        auto t =\
    \ m;\n        Bits g(2, \"...\");\n        int fixed = 0;\n        for (int k\
    \ = 0; k < 6; ++k) {\n            g[k / 3][k % 3] = \"#.AB\"[t % 4];\n       \
    \     if (g[k / 3][k % 3] == '.')\n                ++fixed;\n            t /=\
    \ 4;\n        }\n        int valid = 0;\n        Bits common(2, \"???\");\n  \
    \      for (int mask = 0; mask < (1 << fixed); ++mask) {\n            auto p =\
    \ g;\n            int j = 0;\n            for (auto &row : p)\n              \
    \  for (auto &x : row)\n                    if (x == '.')\n                  \
    \      x = \"AB\"[mask >> j++ & 1];\n            bool ok = true;\n           \
    \ auto pal = [&](std::string s) {\n                s += '#';\n               \
    \ std::string word;\n                for (char c : s)\n                    if\
    \ (c == '#') {\n                        auto rev = word;\n                   \
    \     std::reverse(rev.begin(), rev.end());\n                        ok &= rev\
    \ == word;\n                        word.clear();\n                    } else\n\
    \                        word += c;\n            };\n            for (auto row\
    \ : p)\n                pal(row);\n            for (int c = 0; c < 3; ++c)\n \
    \               pal(std::string{p[0][c], p[1][c]});\n            if (ok) {\n \
    \               if (!valid)\n                    common = p;\n               \
    \ else\n                    for (int k = 0; k < 6; ++k)\n                    \
    \    if (common[k / 3][k % 3] != p[k / 3][k % 3])\n                          \
    \  common[k / 3][k % 3] = '.';\n                ++valid;\n            }\n    \
    \    }\n        auto s = palindromic_crossword_fill(g);\n        ck(bool(s) ==\
    \ (valid > 0));\n        if (s) {\n            int forced = 0;\n            for\
    \ (int k = 0; k < 6; ++k)\n                forced += g[k / 3][k % 3] == '.' &&\
    \ common[k / 3][k % 3] != '.';\n            ck(s->filled == common && s->forced\
    \ == forced);\n        }\n    }\n}\nvoid digging() {\n    std::mt19937 r(123);\n\
    \    std::vector<DigRect> q;\n    for (int a = 0; a <= 3; ++a)\n        for (int\
    \ b = a; b <= 3; ++b)\n            for (int c = 0; c <= 4; ++c)\n            \
    \    for (int d = c; d <= 4; ++d)\n                    q.push_back({a, b, c, d});\n\
    \    for (int z = 0; z < 50; ++z) {\n        std::vector<Cell> e;\n        for\
    \ (int i = 0; i < 20; ++i)\n            e.push_back({int(r() % 3), int(r() % 4)});\n\
    \        auto p = rectangular_dig_milestones(3, 4, e, q);\n        for (size_t\
    \ k = 0; k < q.size(); ++k) {\n            auto [a, b, c, d] = q[k];\n       \
    \     std::set<std::pair<int, int>> missing;\n            for (int i = a; i <\
    \ b; ++i)\n                for (int j = c; j < d; ++j)\n                    missing.emplace(i,\
    \ j);\n            size_t at = 0;\n            while (!missing.empty() && at <\
    \ e.size()) {\n                auto v = e[at++];\n                missing.erase({v.r,\
    \ v.c});\n            }\n            if (missing.empty())\n                ck(p[k]\
    \ == at);\n            else\n                ck(!p[k]);\n        }\n    }\n}\n\
    int main() {\n    fashion();\n    falling();\n    cake();\n    shuffle();\n  \
    \  cascade();\n    signs();\n    pursuit();\n    harvest();\n    crossword();\n\
    \    digging();\n    std::cout << checks << \" grid-10 checks OK\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/FashionModelUpgrades.hpp
  - daily/graph/BipartiteMatching.hpp
  - daily/algorithm/FallingBallChutes.hpp
  - daily/algorithm/SeededAlphabetRectangles.hpp
  - daily/algorithm/SolidRectangleColumnShuffle.hpp
  - daily/algorithm/CascadeTriangleToggle.hpp
  - daily/algorithm/NeighborSignMaximum.hpp
  - daily/algorithm/PursuitBoundaryEscape.hpp
  - daily/algorithm/TwinHarvestDescent.hpp
  - daily/algorithm/PalindromicCrosswordFill.hpp
  - daily/algorithm/RectangularDigMilestones.hpp
  isVerificationFile: false
  path: tests/sequence_grid_10.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid_10.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid_10.cpp
- /library/tests/sequence_grid_10.cpp.html
title: tests/sequence_grid_10.cpp
---
