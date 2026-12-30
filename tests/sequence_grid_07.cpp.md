---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BreachBudgetGridRoute.hpp
    title: "\u58C1\u306E\u64A4\u53BB\u4E0A\u9650\u4ED8\u304D\u3067\u6700\u77ED\u8DEF\
      \u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CostumeConflictRecolor.hpp
    title: "\u5404\u884C\u30FB\u5404\u5217\u306B\u91CD\u8907\u5024\u3092\u542B\u307E\
      \u306A\u3044\u884C\u5217\u3078\u306E\u6700\u5C11\u5909\u66F4"
  - icon: ':warning:'
    path: daily/algorithm/CrosswordWordPlacements.hpp
    title: "\u30AF\u30ED\u30B9\u30EF\u30FC\u30C9\u306E\u4E00\u67A0\u306B\u5358\u8A9E\
      \u3092\u633F\u3059"
  - icon: ':warning:'
    path: daily/algorithm/FaceConstrainedDiceWalk.hpp
    title: "\u4E0A\u9762\u6307\u5B9A\u3092\u5B88\u3063\u3066\u30B5\u30A4\u30B3\u30ED\
      \u3092\u8EE2\u304C\u3059"
  - icon: ':warning:'
    path: daily/algorithm/LargestIslandPaintCross.hpp
    title: "\u4E00\u884C\u3068\u4E00\u5217\u30921\u306B\u3057\u3066\u6700\u5927\u56DB\
      \u9023\u7D50\u6210\u5206\u30B5\u30A4\u30BA\u3092\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/LastDryCrossing.hpp
    title: "\u70B9\u524A\u9664\u5F8C\u306B\u4E0A\u8FBA\u3068\u4E0B\u8FBA\u304C\u9023\
      \u7D50\u306A\u6700\u5F8C\u306E\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/StrictPeakStabilization.hpp
    title: "\u53B3\u5BC6\u306A\u5C40\u6240\u6700\u5927\u306E\u5358\u4F4D\u6E1B\u7B97\
      \u3092\u307E\u3068\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeColorGridCompletions.hpp
    title: "\u65E2\u77E5\u8272\u3092\u4FDD\u3064\u4E09\u8272\u683C\u5B50\u5F69\u8272\
      \u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/WallBlockedBishopPlacement.hpp
    title: "\u906E\u308B\u58C1\u306E\u3042\u308B\u76E4\u9762\u306B\u30D3\u30B7\u30E7\
      \u30C3\u30D7\u3092\u6700\u5927\u914D\u7F6E\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/WhiteSquareLineGain.hpp
    title: "\u6B63\u65B9\u5F62\u4E00\u62EC0\u4E0A\u66F8\u304D\u5F8C\u306B\u51680\u3068\
      \u306A\u308B\u884C\u30FB\u5217\u6570\u306E\u6700\u5927\u5316"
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
  code: "#include \"../daily/algorithm/BreachBudgetGridRoute.hpp\"\n#include \"../daily/algorithm/LastDryCrossing.hpp\"\
    \n#include \"../daily/algorithm/FaceConstrainedDiceWalk.hpp\"\n#include \"../daily/algorithm/CrosswordWordPlacements.hpp\"\
    \n#include \"../daily/algorithm/WallBlockedBishopPlacement.hpp\"\n#include \"\
    ../daily/algorithm/StrictPeakStabilization.hpp\"\n#include \"../daily/algorithm/ThreeColorGridCompletions.hpp\"\
    \n#include \"../daily/algorithm/CostumeConflictRecolor.hpp\"\n#include \"../daily/algorithm/LargestIslandPaintCross.hpp\"\
    \n#include \"../daily/algorithm/WhiteSquareLineGain.hpp\"\n#include <array>\n\
    #include <cassert>\n#include <iostream>\n#include <set>\nusing namespace eez::daily::board;\n\
    int checks;\nvoid ck(bool v) {\n    ++checks;\n    assert(v);\n}\nBits bit(int\
    \ h, int w, int m) {\n    Bits g(h, std::string(w, '0'));\n    for (int i = 0;\
    \ i < h; ++i)\n        for (int j = 0; j < w; ++j)\n            g[i][j] += ((m\
    \ >> (i * w + j)) & 1);\n    return g;\n}\nint pc(int x) { return std::popcount(static_cast<unsigned>(x));\
    \ }\nvoid walls() {\n    auto path = [](int wall, int src, int dest) {\n     \
    \   std::array<int, 6> d;\n        d.fill(99);\n        d[src] = 0;\n        for\
    \ (int k = 0; k < 6; ++k)\n            for (int u = 0; u < 6; ++u)\n         \
    \       for (int v = 0; v < 6; ++v)\n                    if (!(wall >> u & 1)\
    \ && !(wall >> v & 1) &&\n                        std::abs(u / 3 - v / 3) + std::abs(u\
    \ % 3 - v % 3) == 1)\n                        d[v] = std::min(d[v], d[u] + 1);\n\
    \        return d[dest];\n    };\n    for (int s = 0; s < 64; ++s)\n        for\
    \ (int a = 0; a < 6; ++a)\n            for (int b = 0; b < 6; ++b)\n         \
    \       if (!(s >> a & 1) && !(s >> b & 1)) {\n                    auto g = bit(2,\
    \ 3, s);\n                    for (int k = 0; k <= 3; ++k) {\n               \
    \         int best = 99;\n                        for (int m = s;; m = (m - 1)\
    \ & s) {\n                            if (pc(m) <= k)\n                      \
    \          best = std::min(best, path(s ^ m, a, b));\n                       \
    \     if (!m)\n                                break;\n                      \
    \  }\n                        auto r = breach_budget_grid_route(g, {a / 3, a %\
    \ 3}, {b / 3, b % 3}, k);\n                        ck(bool(r) == (best < 99));\n\
    \                        if (r) {\n                            ck(int(r->removed.size())\
    \ <= k && int(r->path.size()) == best + 1);\n                            int wall\
    \ = s, u = a;\n                            for (auto v : r->removed) {\n     \
    \                           int x = 3 * v.r + v.c;\n                         \
    \       ck((wall >> x) & 1);\n                                wall ^= 1 << x;\n\
    \                            }\n                            for (size_t i = 1;\
    \ i < r->path.size(); ++i) {\n                                auto v = r->path[i];\n\
    \                                int x = v.r * 3 + v.c;\n                    \
    \            ck(!((wall >> x) & 1) && std::abs(v.r - u / 3) + std::abs(v.c - u\
    \ % 3) == 1);\n                                u = x;\n                      \
    \      }\n                            ck(u == b);\n                        }\n\
    \                    }\n                }\n    std::array<int, 6> perm{0, 1, 2,\
    \ 3, 4, 5};\n    do {\n        std::vector<Cell> v;\n        std::vector<int>\
    \ masks{0};\n        for (int x : perm) {\n            v.push_back({x / 3, x %\
    \ 3});\n            masks.push_back(masks.back() | (1 << x));\n            v.push_back({x\
    \ / 3, x % 3});\n            masks.push_back(masks.back());\n        }\n     \
    \   int best = 0;\n        for (int k = 0; k < int(masks.size()); ++k) {\n   \
    \         bool found = false;\n            for (int a = 0; a < 3; ++a)\n     \
    \           for (int b = 3; b < 6; ++b)\n                    if (path(masks[k],\
    \ a, b) < 99)\n                        found = true;\n            if (found)\n\
    \                best = k;\n        }\n        auto p = last_dry_crossing(2, 3,\
    \ v);\n        ck(p.prefix == size_t(best) && p.path.front().r == 0 && p.path.back().r\
    \ == 1);\n        for (auto c : p.path)\n            ck(!(masks[best] >> (3 *\
    \ c.r + c.c) & 1));\n    } while (std::next_permutation(perm.begin(), perm.end()));\n\
    }\nvoid dice() {\n    using S = std::array<int, 4>;\n    auto apply = [](S a,\
    \ int d) {\n        auto [u, t, n, e] = a;\n        if (d == 0)\n            return\
    \ S{u, 7 - n, t, e};\n        if (d == 1)\n            return S{u, 7 - e, n, t};\n\
    \        if (d == 2)\n            return S{u, n, 7 - t, e};\n        return S{u,\
    \ e, n, 7 - t};\n    };\n    int dr[] = {-1, 0, 1, 0}, dc[] = {0, 1, 0, -1};\n\
    \    for (int z = 0; z < 60; ++z) {\n        Bits g(2, std::string(3, '.'));\n\
    \        int code = z;\n        for (int i = 1; i < 5; ++i) {\n            g[i\
    \ / 3][i % 3] = \"..#235\"[code % 6];\n            code = code * 7 / 3 + z;\n\
    \        }\n        S st{0, 1, 2, 4};\n        std::map<S, int> ds{{st, 0}};\n\
    \        std::vector<S> q{st};\n        for (size_t k = 0; k < q.size(); ++k)\
    \ {\n            auto s = q[k];\n            int u = s[0];\n            for (int\
    \ d = 0; d < 4; ++d) {\n                int r = u / 3 + dr[d], c = u % 3 + dc[d];\n\
    \                if (r < 0 || c < 0 || r >= 2 || c >= 3)\n                   \
    \ continue;\n                auto t = apply(s, d);\n                t[0] = 3 *\
    \ r + c;\n                if (g[r][c] != '.' && g[r][c] != '0' + t[1])\n     \
    \               continue;\n                if (ds.emplace(t, ds[s] + 1).second)\n\
    \                    q.push_back(t);\n            }\n        }\n        for (int\
    \ face = 0; face <= 6; ++face) {\n            int best = 99;\n            for\
    \ (auto [s, v] : ds)\n                if (s[0] == 5 && (!face || s[1] == face))\n\
    \                    best = std::min(best, v);\n            auto v = face_constrained_dice_walk(g,\
    \ {0, 0}, {1, 2}, face);\n            ck(bool(v) == (best < 99));\n          \
    \  if (v) {\n                ck(int(v->size()) == best);\n                auto\
    \ s = st;\n                for (char c : *v) {\n                    int d = int(std::string(\"\
    URDL\").find(c));\n                    int r = s[0] / 3 + dr[d], x = s[0] % 3\
    \ + dc[d];\n                    s = apply(s, d);\n                    s[0] = 3\
    \ * r + x;\n                    ck(r >= 0 && x >= 0 && r < 2 && x < 3 && (g[r][x]\
    \ == '.' || g[r][x] == '0' + s[1]));\n                }\n                ck(s[0]\
    \ == 5 && (!face || s[1] == face));\n            }\n        }\n    }\n}\nvoid\
    \ slots() {\n    for (int z = 0; z < 4096; z += 3) {\n        int t = z;\n   \
    \     Bits p(2, std::string(3, '.'));\n        for (auto &r : p)\n           \
    \ for (auto &c : r) {\n                c = \"#.ab\"[t % 4];\n                t\
    \ /= 4;\n            }\n        for (std::string word : {\"a\", \"b\", \"ab\"\
    , \"aa\", \"aba\", \"bbbb\"}) {\n            std::set<std::array<int, 4>> good;\n\
    \            for (int r = 0; r < 2; ++r)\n                for (int c = 0; c <\
    \ 3; ++c)\n                    for (auto d : std::array<Cell, 4>{Cell{-1, 0},\
    \ {1, 0}, {0, 1}, {0, -1}}) {\n                        auto read = [&](int k)\
    \ {\n                            int y = r + k * d.r, x = c + k * d.c;\n     \
    \                       return y < 0 || x < 0 || y >= 2 || x >= 3 ? '#' : p[y][x];\n\
    \                        };\n                        if (read(-1) != '#' || read(int(word.size()))\
    \ != '#')\n                            continue;\n                        bool\
    \ ok = true;\n                        for (int j = 0; j < int(word.size()); ++j)\n\
    \                            if (read(j) != '.' && read(j) != word[j])\n     \
    \                           ok = false;\n                        if (ok)\n   \
    \                         good.insert({r, c, d.r, d.c});\n                   \
    \ }\n            auto v = crossword_word_placements(p, word);\n            ck(v.size()\
    \ == good.size());\n            for (auto e : v)\n                ck(good.erase({e.start.r,\
    \ e.start.c, e.dr, e.dc}) == 1);\n        }\n    }\n}\nvoid bishops() {\n    for\
    \ (int s = 0; s < 512; ++s) {\n        auto p = bit(3, 3, s);\n        for (auto\
    \ &r : p)\n            for (auto &c : r)\n                c = c == '1' ? '.' :\
    \ '#';\n        auto valid = [&](int t) {\n            for (int i = 0; i < 9;\
    \ ++i)\n                for (int j = i + 1; j < 9; ++j)\n                    if\
    \ (((t >> i) & (t >> j) & 1) && j / 3 - i / 3 == std::abs(j % 3 - i % 3)) {\n\
    \                        int y = i / 3 + 1, dx = j % 3 > i % 3 ? 1 : -1, x = i\
    \ % 3 + dx;\n                        bool blocked = false;\n                 \
    \       while (y < j / 3) {\n                            blocked |= p[y][x] ==\
    \ '#';\n                            ++y;\n                            x += dx;\n\
    \                        }\n                        if (!blocked)\n          \
    \                  return false;\n                    }\n            return true;\n\
    \        };\n        int best = 0;\n        for (int t = s;; t = (t - 1) & s)\
    \ {\n            if (valid(t))\n                best = std::max(best, pc(t));\n\
    \            if (!t)\n                break;\n        }\n        auto v = wall_blocked_bishop_placement(p);\n\
    \        int t = 0;\n        for (auto c : v)\n            t |= 1 << (c.r * 3\
    \ + c.c);\n        ck((t & s) == t && valid(t) && pc(t) == best && int(v.size())\
    \ == best);\n    }\n}\nvoid color() {\n    using A = std::array<int, 6>;\n   \
    \ std::vector<A> good;\n    for (int k = 0; k < 729; ++k) {\n        int z = k;\n\
    \        A a;\n        bool ok = true;\n        for (int i = 0; i < 6; ++i) {\n\
    \            a[i] = z % 3;\n            z /= 3;\n            if ((i % 3 && a[i]\
    \ == a[i - 1]) || (i >= 3 && a[i] == a[i - 3]))\n                ok = false;\n\
    \        }\n        if (ok)\n            good.push_back(a);\n    }\n    for (int\
    \ s = 0; s < 4096; ++s) {\n        int z = s;\n        Bits p(2, std::string(3,\
    \ '.'));\n        for (auto &r : p)\n            for (auto &c : r) {\n       \
    \         c = \".012\"[z % 4];\n                z /= 4;\n            }\n     \
    \   int count = 0;\n        for (auto a : good) {\n            bool ok = true;\n\
    \            for (int i = 0; i < 6; ++i)\n                ok &= p[i / 3][i % 3]\
    \ == '.' || p[i / 3][i % 3] == '0' + a[i];\n            count += ok;\n       \
    \ }\n        for (std::uint32_t mod : {1U, 11U, UINT32_MAX}) {\n            auto\
    \ v = three_color_grid_completions(p, mod);\n            ck(v.within_width &&\
    \ v.count == std::uint32_t(count) % mod);\n        }\n    }\n}\nvoid peaks() {\n\
    \    for (int s = 0; s < 4096; ++s) {\n        int z = s;\n        Matrix a(2,\
    \ std::vector<std::int32_t>(3));\n        for (auto &r : a)\n            for (auto\
    \ &v : r) {\n                v = z % 4 - 2;\n                z /= 4;\n       \
    \     }\n        auto p = strict_peak_stabilization(a);\n        for (bool rev\
    \ : {false, true}) {\n            auto v = a;\n            int cnt = 0;\n    \
    \        for (;;) {\n                bool found = false;\n                for\
    \ (int q = 0; q < 6; ++q) {\n                    int k = rev ? 5 - q : q;\n  \
    \                  bool high = true;\n                    for (int j = 0; j <\
    \ 6; ++j)\n                        if (std::abs(j / 3 - k / 3) + std::abs(j %\
    \ 3 - k % 3) == 1 &&\n                            v[k / 3][k % 3] <= v[j / 3][j\
    \ % 3])\n                            high = false;\n                    if (high)\
    \ {\n                        --v[k / 3][k % 3];\n                        found\
    \ = true;\n                        ++cnt;\n                        break;\n  \
    \                  }\n                }\n                if (!found)\n       \
    \             break;\n            }\n            ck(v == p.board && p.operations\
    \ == cnt);\n        }\n    }\n    ck(strict_peak_stabilization({{INT32_MIN, INT32_MAX}}).operations\
    \ == UINT32_MAX);\n}\nvoid costume() {\n    for (int s = 0; s < 729; ++s) {\n\
    \        int z = s;\n        Matrix a(2, std::vector<std::int32_t>(3));\n    \
    \    for (auto &r : a)\n            for (auto &x : r) {\n                x = z\
    \ % 3 - 1;\n                z /= 3;\n            }\n        int min = 6;\n   \
    \     for (int mask = 0; mask < 64; ++mask) {\n            bool ok = true;\n \
    \           for (int i = 0; i < 6; ++i)\n                for (int j = 0; j < i;\
    \ ++j)\n                    if (!((mask >> i | mask >> j) & 1) && (i % 3 == j\
    \ % 3 || i / 3 == j / 3) &&\n                        a[i / 3][i % 3] == a[j /\
    \ 3][j % 3])\n                        ok = false;\n            if (ok)\n     \
    \           min = std::min(min, pc(mask));\n        }\n        auto v = costume_conflict_recolor(a);\n\
    \        ck(int(v.size()) == min);\n        std::array<std::int64_t, 6> b;\n \
    \       for (int i = 0; i < 6; ++i)\n            b[i] = a[i / 3][i % 3];\n   \
    \     for (auto ch : v)\n            b[3 * ch.cell.r + ch.cell.c] = ch.new_value;\n\
    \        for (int i = 0; i < 6; ++i)\n            for (int j = 0; j < i; ++j)\n\
    \                if (i / 3 == j / 3 || i % 3 == j % 3)\n                    ck(b[i]\
    \ != b[j]);\n    }\n}\nint biggest(int m) {\n    int best = 0;\n    for (int k\
    \ = 0; k < 9; ++k)\n        if ((m >> k) & 1) {\n            int reach = 1 <<\
    \ k;\n            for (int it = 0; it < 9; ++it)\n                for (int i =\
    \ 0; i < 9; ++i)\n                    if ((reach >> i) & 1)\n                \
    \        for (int j = 0; j < 9; ++j)\n                            if (((m >> j)\
    \ & 1) && std::abs(i / 3 - j / 3) + std::abs(i % 3 - j % 3) == 1)\n          \
    \                      reach |= 1 << j;\n            best = std::max(best, pc(reach));\n\
    \            m &= ~reach;\n        }\n    return best;\n}\nvoid paint() {\n  \
    \  for (int s = 0; s < 512; ++s) {\n        auto p = bit(3, 3, s);\n        auto\
    \ cross = [&](int i, int j) {\n            int m = s;\n            for (int z\
    \ = 0; z < 3; ++z)\n                m |= (1 << (i * 3 + z)) | (1 << (z * 3 + j));\n\
    \            return biggest(m);\n        };\n        int best = 0;\n        for\
    \ (int i = 0; i < 3; ++i)\n            for (int j = 0; j < 3; ++j)\n         \
    \       best = std::max(best, cross(i, j));\n        auto v = largest_island_paint_cross(p);\n\
    \        ck(v.area == best && cross(v.center.r, v.center.c) == best);\n      \
    \  for (int k = 1; k <= 3; ++k) {\n            auto white = [&](int r, int c)\
    \ {\n                auto q = p;\n                for (int i = r; i < r + k; ++i)\n\
    \                    for (int j = c; j < c + k; ++j)\n                       \
    \ q[i][j] = '0';\n                int t = 0;\n                for (int j = 0;\
    \ j < 3; ++j) {\n                    t += q[j] == \"000\";\n                 \
    \   t += q[0][j] == '0' && q[1][j] == '0' && q[2][j] == '0';\n               \
    \ }\n                return t;\n            };\n            best = 0;\n      \
    \      for (int i = 0; i <= 3 - k; ++i)\n                for (int j = 0; j <=\
    \ 3 - k; ++j)\n                    best = std::max(best, white(i, j));\n     \
    \       auto a = white_square_line_gain(p, k);\n            ck(a && a->white_lines\
    \ == best && white(a->top_left.r, a->top_left.c) == best);\n        }\n    }\n\
    }\nint main() {\n    walls();\n    dice();\n    slots();\n    bishops();\n   \
    \ color();\n    peaks();\n    costume();\n    paint();\n    ck(!three_color_grid_completions({\"\
    ..\", \"..\"}, 5, 1).within_width);\n    std::cout << \"grid batch 07: \" << checks\
    \ << \" assertions passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/BreachBudgetGridRoute.hpp
  - daily/algorithm/LastDryCrossing.hpp
  - daily/algorithm/FaceConstrainedDiceWalk.hpp
  - daily/algorithm/CrosswordWordPlacements.hpp
  - daily/algorithm/WallBlockedBishopPlacement.hpp
  - daily/graph/BipartiteMatching.hpp
  - daily/algorithm/StrictPeakStabilization.hpp
  - daily/algorithm/ThreeColorGridCompletions.hpp
  - daily/algorithm/CostumeConflictRecolor.hpp
  - daily/algorithm/LargestIslandPaintCross.hpp
  - daily/algorithm/WhiteSquareLineGain.hpp
  isVerificationFile: false
  path: tests/sequence_grid_07.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid_07.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid_07.cpp
- /library/tests/sequence_grid_07.cpp.html
title: tests/sequence_grid_07.cpp
---
