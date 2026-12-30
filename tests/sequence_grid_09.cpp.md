---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BinarySeedFloodDistance.hpp
    title: "\u56FA\u5B9A\u70B9\u3092\u542B\u3080\u540C\u5024\u9023\u7D50\u6210\u5206\
      \u306E\u53CD\u8EE2\u306B\u3088\u308B\u5168\u76E4\u4E00\u81F4\u306E\u6700\u5C11\
      \u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/DiagonalMirrorRepair.hpp
    title: "\u659C\u7DDA\u3092\u6700\u5C11\u679A\u6570\u3060\u3051\u5165\u308C\u66FF\
      \u3048\u3066\u683C\u5B50\u9802\u70B9\u3092\u63A5\u7D9A"
  - icon: ':warning:'
    path: daily/algorithm/EqualChipWaffleCuts.hpp
    title: "\u5168\u5206\u5272\u77E9\u5F62\u306E\u4E8C\u50241\u30BB\u30EB\u6570\u3092\
      \u7B49\u3057\u304F\u3059\u308B\u683C\u5B50\u5207\u65AD"
  - icon: ':warning:'
    path: daily/algorithm/GlobalPipeMaze.hpp
    title: "\u5168\u9802\u70B9\u306E\u65B9\u5411\u5C5E\u6027\u306E\u4E00\u6589\u56DE\
      \u8EE2\u4ED8\u304D\u683C\u5B50\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/GomokuLastPlacement.hpp
    title: "\u4E94\u76EE\u4E26\u3079\u306E\u76E4\u9762\u304C\u5408\u6CD5\u306A\u7740\
      \u624B\u5217\u304B\u3089\u5230\u9054\u53EF\u80FD\u304B"
  - icon: ':warning:'
    path: daily/algorithm/GravityFourHistory.hpp
    title: "\u91CD\u529B\u3064\u304D\u56DB\u76EE\u4E26\u3079\u306E\u5408\u6CD5\u306A\
      \u6295\u5165\u5C65\u6B74"
  - icon: ':warning:'
    path: daily/algorithm/PeriodicCheckerAlignment.hpp
    title: "\u5468\u671F\u7684\u306A\u5E02\u677E\u6A21\u69D8\u3092\u5E73\u884C\u79FB\
      \u52D5\u3057\u3066\u8272\u6307\u5B9A\u3092\u6700\u591A\u306B\u6E80\u305F\u3059"
  - icon: ':warning:'
    path: daily/algorithm/SudokuNineCompletion.hpp
    title: "9\xD79 \u6570\u72EC\u306E\u89E3\u306E\u6709\u7121\u3068\u4E00\u610F\u6027"
  - icon: ':warning:'
    path: daily/algorithm/TwoMarbleTilt.hpp
    title: "\u4E8C\u3064\u306E\u70B9\u306E\u540C\u6642\u76F4\u9032\u79FB\u52D5\u306B\
      \u3088\u308B\u6307\u5B9A\u70B9\u306E\u307F\u306E\u5438\u53CE\u5230\u9054"
  - icon: ':warning:'
    path: daily/algorithm/WhiteMonotoneRectangleRoute.hpp
    title: "\u9577\u65B9\u5F62\u3092\u53CD\u8EE2\u3057\u3066\u767D\u3044\u5358\u8ABF\
      \u8DEF\u3092\u4F5C\u308B\u6700\u5C11\u56DE\u6570"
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
  code: "#include \"../daily/algorithm/GomokuLastPlacement.hpp\"\n#include \"../daily/algorithm/GlobalPipeMaze.hpp\"\
    \n#include \"../daily/algorithm/TwoMarbleTilt.hpp\"\n#include \"../daily/algorithm/WhiteMonotoneRectangleRoute.hpp\"\
    \n#include \"../daily/algorithm/PeriodicCheckerAlignment.hpp\"\n#include \"../daily/algorithm/GravityFourHistory.hpp\"\
    \n#include \"../daily/algorithm/DiagonalMirrorRepair.hpp\"\n#include \"../daily/algorithm/EqualChipWaffleCuts.hpp\"\
    \n#include \"../daily/algorithm/BinarySeedFloodDistance.hpp\"\n#include \"../daily/algorithm/SudokuNineCompletion.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <set>\n#include <random>\n\
    #include <tuple>\nusing namespace eez::daily::board;\nint checks;\nvoid ck(bool\
    \ v) {\n    ++checks;\n    assert(v);\n}\nBits bit(int h, int w, int m) {\n  \
    \  Bits g(h, std::string(w, '0'));\n    for (int i = 0; i < h * w; ++i)\n    \
    \    g[i / w][i % w] += m >> i & 1;\n    return g;\n}\nbool line(const Bits &g,\
    \ int n) {\n    int h = g.size(), w = g[0].size();\n    for (int u = 0; u < h\
    \ * w; ++u)\n        for (int v = u + 1; v < h * w; ++v) {\n            int dr\
    \ = v / w - u / w, dc = v % w - u % w;\n            if (std::max(abs(dr), abs(dc))\
    \ != n - 1 || !(dr == 0 || dc == 0 || abs(dr) == abs(dc)))\n                continue;\n\
    \            bool ok = g[u / w][u % w] != '.';\n            for (int k = 1; k\
    \ < n; ++k)\n                ok &= g[(u / w) + k * (dr / (n - 1))][(u % w) + k\
    \ * (dc / (n - 1))] == g[u / w][u % w];\n            if (ok)\n               \
    \ return true;\n        }\n    return false;\n}\nvoid games() {\n    for (bool\
    \ gravity : {false, true}) {\n        int h = 2, w = gravity ? 4 : 3, n = h *\
    \ w, total = 1;\n        for (int i = 0; i < n; ++i)\n            total *= 3;\n\
    \        std::set<Bits> seen;\n        auto dfs = [&](auto &&self, Bits g, int\
    \ d) -> void {\n            if (!seen.insert(g).second || line(g, gravity ? 4\
    \ : 3))\n                return;\n            for (int i = 0; i < n; ++i) {\n\
    \                int r = i / w, c = i % w;\n                if (g[r][c] != '.'\
    \ || (gravity && r + 1 < h && g[r + 1][c] == '.'))\n                    continue;\n\
    \                g[r][c] = d % 2 ? 'x' : 'o';\n                self(self, g, d\
    \ + 1);\n                g[r][c] = '.';\n            }\n        };\n        dfs(dfs,\
    \ Bits(h, std::string(w, '.')), 0);\n        for (int m = 0; m < total; ++m) {\n\
    \            int t = m;\n            Bits g(h, std::string(w, '.')), play = g;\n\
    \            play.assign(h, std::string(w, '.'));\n            for (int i = 0;\
    \ i < n; ++i) {\n                g[i / w][i % w] = \".ox\"[t % 3];\n         \
    \       t /= 3;\n            }\n            bool ok = seen.count(g);\n       \
    \     if (gravity) {\n                auto s = gravity_four_history(g);\n    \
    \            ck((s.verdict == FourVerdict::possible) == ok);\n               \
    \ if (ok) {\n                    int turn = 0;\n                    for (int c\
    \ : s.columns) {\n                        ck(!line(play, 4));\n              \
    \          int r = h - 1;\n                        while (r >= 0 && play[r][c]\
    \ != '.')\n                            --r;\n                        ck(r >= 0);\n\
    \                        play[r][c] = \"ox\"[turn++ % 2];\n                  \
    \  }\n                    ck(play == g);\n                }\n            } else\
    \ {\n                auto s = gomoku_last_placement(g, 3);\n                ck(bool(s)\
    \ == ok);\n                if (s) {\n                    int turn = 0;\n     \
    \               for (auto p : s->moves) {\n                        ck(!line(play,\
    \ 3) && play[p.r][p.c] == '.');\n                        play[p.r][p.c] = \"ox\"\
    [turn++ % 2];\n                    }\n                    ck(play == g);\n   \
    \             }\n            }\n        }\n    }\n}\nvoid pipe() {\n    std::string\
    \ glyph = \"+-|^>v<URDL*\";\n    std::vector<std::string> openings = {\"URDL\"\
    , \"RL\",  \"UD\",  \"U\",   \"R\",   \"D\",\n                               \
    \          \"L\",    \"RDL\", \"UDL\", \"URL\", \"URD\", \"\"};\n    for (int\
    \ a = 0; a < 12; ++a)\n        for (int b = 0; b < 12; ++b) {\n            std::string\
    \ x = openings[a], y = openings[b];\n            int best = -1;\n            for\
    \ (int i = 0; i < 4; ++i) {\n                if (x.find('R') != x.npos && y.find('L')\
    \ != y.npos) {\n                    best = i + 1;\n                    break;\n\
    \                }\n                auto rot = [](std::string &s) {\n        \
    \            for (char &c : s)\n                        c = std::string(\"RDLU\"\
    )[std::string(\"URDL\").find(c)];\n                };\n                rot(x);\n\
    \                rot(y);\n            }\n            auto s = global_pipe_maze({std::string{glyph[a],\
    \ glyph[b]}}, {0, 0}, {0, 1});\n            ck(bool(s) == (best >= 0));\n    \
    \        if (s)\n                ck(*s == std::string(best - 1, 'C') + \"R\");\n\
    \        }\n}\nvoid tilt() {\n    for (int holes = 0; holes < 16; ++holes) {\n\
    \        int obs = holes & 14;\n        auto g = bit(2, 3, obs);\n        for\
    \ (auto &row : g)\n            for (char &v : row)\n                v = v == '1'\
    \ ? '#' : '.';\n        auto step = [&](int v, int d) {\n            if (v < 0)\n\
    \                return v;\n            int r = v / 3 + detail::dr[d], c = v %\
    \ 3 + detail::dc[d];\n            return r < 0 || c < 0 || r >= 2 || c >= 3 ||\
    \ g[r][c] == '#' ? v : 3 * r + c;\n        };\n        for (int r = 0; r < 6;\
    \ ++r)\n            for (int b = 0; b < 6; ++b)\n                for (int e =\
    \ 0; e < 6; ++e)\n                    if (r != b && b != e && r != e && g[r /\
    \ 3][r % 3] == '.' && g[b / 3][b % 3] == '.' &&\n                        g[e /\
    \ 3][e % 3] == '.') {\n                        auto roll = [&](int x, int y, int\
    \ d) {\n                            for (int loop = 0; loop < 8; ++loop) {\n \
    \                               auto adv = [&](int &v, int other) {\n        \
    \                            if (v < 0)\n                                    \
    \    return;\n                                    int next = step(v, d);\n   \
    \                                 if (next != other)\n                       \
    \                 v = next == e ? -1 : next;\n                               \
    \ };\n                                int a = x, z = y;\n                    \
    \            adv(x, y);\n                                adv(y, x);\n        \
    \                        if (a == x && z == y)\n                             \
    \       break;\n                            }\n                            return\
    \ std::pair{x, y};\n                        };\n                        int best\
    \ = 9;\n                        auto search = [&](auto &&self, int x, int y, int\
    \ k) -> void {\n                            if (y < 0)\n                     \
    \           return;\n                            if (x < 0) {\n              \
    \                  best = std::min(best, k);\n                               \
    \ return;\n                            }\n                            if (k ==\
    \ 3)\n                                return;\n                            for\
    \ (int d = 0; d < 4; ++d) {\n                                auto [a, z] = roll(x,\
    \ y, d);\n                                self(self, a, z, k + 1);\n         \
    \                   }\n                        };\n                        search(search,\
    \ r, b, 0);\n                        auto p = two_marble_tilt(g, {r / 3, r % 3},\
    \ {b / 3, b % 3}, {e / 3, e % 3}, 3);\n                        ck((p.verdict ==\
    \ MazeVerdict::solved) == (best < 9));\n                        if (best < 9)\
    \ {\n                            ck(int(p.commands.size()) == best);\n       \
    \                     int x = r, y = b;\n                            for (auto\
    \ d : p.commands)\n                                std::tie(x, y) = roll(x, y,\
    \ std::string(\"URDL\").find(d));\n                            ck(x < 0 && y >=\
    \ 0);\n                        }\n                    }\n    }\n}\nvoid monotone()\
    \ {\n    std::vector<int> rect;\n    for (int i = 0; i < 2; ++i)\n        for\
    \ (int j = i; j < 2; ++j)\n            for (int c = 0; c < 3; ++c)\n         \
    \       for (int t = c; t < 3; ++t) {\n                    int m = 0;\n      \
    \              for (int r = i; r <= j; ++r)\n                        for (int\
    \ x = c; x <= t; ++x)\n                            m |= 1 << (3 * r + x);\n  \
    \                  rect.push_back(m);\n                }\n    int d[64];\n   \
    \ std::fill(d, d + 64, 99);\n    std::vector<int> q;\n    for (int m = 0; m <\
    \ 64; ++m)\n        for (int turn = 0; turn < 3; ++turn) {\n            bool ok\
    \ = true;\n            for (int j = 0; j < 3; ++j) {\n                if (j <=\
    \ turn)\n                    ok &= !(m >> j & 1);\n                if (j >= turn)\n\
    \                    ok &= !(m >> (j + 3) & 1);\n            }\n            if\
    \ (ok && d[m]) {\n                d[m] = 0;\n                q.push_back(m);\n\
    \            }\n        }\n    for (size_t k = 0; k < q.size(); ++k)\n       \
    \ for (int v : rect)\n            if (d[q[k] ^ v] == 99) {\n                d[q[k]\
    \ ^ v] = d[q[k]] + 1;\n                q.push_back(q[k] ^ v);\n            }\n\
    \    for (int m = 0; m < 64; ++m) {\n        auto g = bit(2, 3, m);\n        auto\
    \ p = white_monotone_rectangle_route(g);\n        ck(int(p.flips.size()) == d[m]);\n\
    \        for (auto [a, b] : p.flips)\n            for (int i = a.r; i <= b.r;\
    \ ++i)\n                for (int j = a.c; j <= b.c; ++j)\n                   \
    \ g[i][j] ^= 1;\n        for (auto c : p.path)\n            ck(g[c.r][c.c] ==\
    \ '0');\n    }\n}\nvoid checker() {\n    std::mt19937 rng(123);\n    for (int\
    \ k = 1; k <= 5; ++k)\n        for (int z = 0; z < 100; ++z) {\n            std::vector<CheckerWish>\
    \ p;\n            for (int i = 0; i < 16; ++i)\n                p.push_back({int(rng()\
    \ % 21) - 10, int(rng() % 21) - 10, bool(rng() % 2)});\n            auto score\
    \ = [&](int r, int c) {\n                int cnt = 0;\n                for (auto\
    \ w : p) {\n                    auto rem = [&](int a) { return ((a % (2 * k))\
    \ + 2 * k) % (2 * k); };\n                    bool black = (rem(w.row - r) < k)\
    \ == (rem(w.col - c) < k);\n                    cnt += black == w.black;\n   \
    \             }\n                return cnt;\n            };\n            int\
    \ best = 0;\n            for (int i = 0; i < 2 * k; ++i)\n                for\
    \ (int j = 0; j < 2 * k; ++j)\n                    best = std::max(best, score(i,\
    \ j));\n            auto s = periodic_checker_alignment(k, p);\n            ck(s.matched\
    \ == best && score(s.row, s.col) == best);\n        }\n}\nvoid mirrors() {\n \
    \   for (int m = 0; m < 16; ++m) {\n        auto g = bit(2, 2, m);\n        for\
    \ (auto &row : g)\n            for (char &x : row)\n                x = x == '1'\
    \ ? '/' : '\\\\';\n        auto linked = [&](int bits, int s, int t) {\n     \
    \       std::vector<int> q{s};\n            bool vis[9] = {};\n            vis[s]\
    \ = 1;\n            for (size_t k = 0; k < q.size(); ++k)\n                for\
    \ (int x = 0; x < 4; ++x) {\n                    int a = (x / 2) * 3 + x % 2,\
    \ b = a + 4;\n                    if (bits >> x & 1) {\n                     \
    \   ++a;\n                        --b;\n                    }\n              \
    \      if (a == q[k] && !vis[b]) {\n                        vis[b] = 1;\n    \
    \                    q.push_back(b);\n                    }\n                \
    \    if (b == q[k] && !vis[a]) {\n                        vis[a] = 1;\n      \
    \                  q.push_back(a);\n                    }\n                }\n\
    \            return vis[t];\n        };\n        for (int s = 0; s < 9; ++s)\n\
    \            for (int t = 0; t < 9; ++t) {\n                int best = 99;\n \
    \               for (int x = 0; x < 16; ++x)\n                    if (linked(x,\
    \ s, t))\n                        best = std::min(best, std::popcount(unsigned(x\
    \ ^ m)));\n                auto z = diagonal_mirror_repair(g, {s / 3, s % 3},\
    \ {t / 3, t % 3});\n                ck(bool(z) == (best < 99));\n            \
    \    if (z) {\n                    int v = m;\n                    for (auto c\
    \ : z->changed)\n                        v ^= 1 << (2 * c.r + c.c);\n        \
    \            ck(linked(v, s, t) && int(z->changed.size()) == best);\n        \
    \        }\n            }\n    }\n}\nvoid waffle_flood() {\n    for (int m = 0;\
    \ m < 512; ++m) {\n        auto g = bit(3, 3, m);\n        for (int nr = 1; nr\
    \ <= 3; ++nr)\n            for (int nc = 1; nc <= 3; ++nc) {\n               \
    \ auto check = [&](int x, int y) {\n                    int a[3][3] = {};\n  \
    \                  for (int i = 0; i < 3; ++i)\n                        for (int\
    \ j = 0; j < 3; ++j)\n                            a[std::popcount(unsigned(x &\
    \ ((1 << i) - 1)))]\n                             [std::popcount(unsigned(y &\
    \ ((1 << j) - 1)))] += g[i][j] == '1';\n                    for (int i = 0; i\
    \ < nr; ++i)\n                        for (int j = 0; j < nc; ++j)\n         \
    \                   if (a[i][j] != a[0][0])\n                                return\
    \ false;\n                    return true;\n                };\n             \
    \   bool poss = false;\n                for (unsigned x = 0; x < 4; ++x)\n   \
    \                 for (unsigned y = 0; y < 4; ++y)\n                        if\
    \ (std::popcount(x) + 1 == nr && std::popcount(y) + 1 == nc)\n               \
    \             poss |= check(x, y);\n                auto z = equal_chip_waffle_cuts(g,\
    \ nr, nc);\n                ck(bool(z) == poss);\n                if (z) {\n \
    \                   int x = 0, y = 0;\n                    for (int i : z->row_ends)\n\
    \                        if (i < 3)\n                            x |= 1 << (i\
    \ - 1);\n                    for (int i : z->col_ends)\n                     \
    \   if (i < 3)\n                            y |= 1 << (i - 1);\n             \
    \       ck(check(x, y));\n                }\n            }\n        for (int s\
    \ = 0; s < 9; ++s) {\n            auto board = g;\n            int old = 0;\n\
    \            auto res = binary_seed_flood_distance(g, {s / 3, s % 3});\n     \
    \       for (int t = 0;; ++t) {\n                bool used[9] = {};\n        \
    \        std::vector<int> q{s};\n                used[s] = 1;\n              \
    \  for (size_t i = 0; i < q.size(); ++i)\n                    for (int j = 0;\
    \ j < 9; ++j)\n                        if (!used[j] && abs(j / 3 - q[i] / 3) +\
    \ abs(j % 3 - q[i] % 3) == 1 &&\n                            board[j / 3][j %\
    \ 3] == board[s / 3][s % 3]) {\n                            used[j] = 1;\n   \
    \                         q.push_back(j);\n                        }\n       \
    \         ck(t < int(res.annexed.size()) && res.annexed[t] == int(q.size()) -\
    \ old);\n                old = q.size();\n                if (old == 9) {\n  \
    \                  ck(t == res.moves);\n                    break;\n         \
    \       }\n                for (int j : q)\n                    board[j / 3][j\
    \ % 3] ^= 1;\n            }\n        }\n    }\n}\nvoid sudoku() {\n    Bits g(9,\
    \ std::string(9, '1'));\n    for (int i = 0; i < 9; ++i)\n        for (int j =\
    \ 0; j < 9; ++j)\n            g[i][j] += ((3 * i + i / 3 + j) % 9);\n    for (int\
    \ m = 0; m < 512; ++m) {\n        auto a = g;\n        for (int i = 0; i < 9;\
    \ ++i)\n            if (m >> i & 1)\n                a[i][i] = '.';\n        auto\
    \ res = sudoku_nine_completion(a);\n        ck(res.verdict == SudokuVerdict::unique\
    \ && res.example == g);\n    }\n    auto a = g;\n    a[0][1] = a[0][0];\n    ck(sudoku_nine_completion(a).verdict\
    \ == SudokuVerdict::none);\n    a.assign(9, std::string(9, '.'));\n    ck(sudoku_nine_completion(a,\
    \ 0).verdict == SudokuVerdict::search_limit);\n    auto z = sudoku_nine_completion(a);\n\
    \    ck(z.verdict == SudokuVerdict::multiple);\n    for (int i = 0; i < 9; ++i)\
    \ {\n        std::set<char> r, c, b;\n        for (int j = 0; j < 9; ++j) {\n\
    \            r.insert(z.example[i][j]);\n            c.insert(z.example[j][i]);\n\
    \            b.insert(z.example[(i / 3) * 3 + j / 3][(i % 3) * 3 + j % 3]);\n\
    \        }\n        ck(r.size() == 9 && c.size() == 9 && b.size() == 9);\n   \
    \ }\n}\nint main() {\n    games();\n    pipe();\n    tilt();\n    monotone();\n\
    \    checker();\n    mirrors();\n    waffle_flood();\n    sudoku();\n    std::cout\
    \ << checks << \" grid-09 checks OK\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/GomokuLastPlacement.hpp
  - daily/algorithm/GlobalPipeMaze.hpp
  - daily/algorithm/TwoMarbleTilt.hpp
  - daily/algorithm/WhiteMonotoneRectangleRoute.hpp
  - daily/algorithm/PeriodicCheckerAlignment.hpp
  - daily/algorithm/GravityFourHistory.hpp
  - daily/algorithm/DiagonalMirrorRepair.hpp
  - daily/algorithm/EqualChipWaffleCuts.hpp
  - daily/algorithm/BinarySeedFloodDistance.hpp
  - daily/algorithm/SudokuNineCompletion.hpp
  isVerificationFile: false
  path: tests/sequence_grid_09.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid_09.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid_09.cpp
- /library/tests/sequence_grid_09.cpp.html
title: tests/sequence_grid_09.cpp
---
