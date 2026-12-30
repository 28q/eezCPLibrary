---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ChocolateFullLineCuts.hpp
    title: "\u5404\u7247\u306E 1 \u304C\u4E0A\u9650\u4EE5\u4E0B\u306B\u306A\u308B\u5168\
      \u5E45\u5207\u65AD"
  - icon: ':warning:'
    path: daily/algorithm/CornerHalfTurnPuzzle.hpp
    title: "\u56DB\u9685\u306E\u90E8\u5206\u9577\u65B9\u5F62\u3092\u534A\u56DE\u8EE2\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CornerPivotDominoRoute.hpp
    title: "\u4E8C\u30DE\u30B9\u306E\u68D2\u3092\u53F3\u30FB\u4E0B\u79FB\u52D5\u3068\
      \u652F\u70B9\u56DE\u8EE2\u3067\u904B\u3076"
  - icon: ':warning:'
    path: daily/algorithm/FallingBricksAfterHits.hpp
    title: "\u30BB\u30EB\u524A\u9664\u30AF\u30A8\u30EA\u306B\u3088\u308B\u4E0A\u8FBA\
      \u304B\u3089\u306E\u975E\u9023\u7D50\u5316\u30BB\u30EB\u6570"
  - icon: ':warning:'
    path: daily/algorithm/IceStopRoute.hpp
    title: "\u58C1\u30FB\u76E4\u7AEF\u3067\u505C\u6B62\u3059\u308B\u76F4\u9032\u79FB\
      \u52D5\u306E\u6700\u77ED\u683C\u5B50\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/LatinRectangleCompletion.hpp
    title: "\u30E9\u30C6\u30F3\u9577\u65B9\u5F62\u306B\u884C\u3092\u8DB3\u3057\u3066\
      \u6B63\u65B9\u5F62\u3092\u5B8C\u6210\u3055\u305B\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MatchThreeCascade.hpp
    title: "\u7E26\u6A2A\u306E\u9577\u30553\u4EE5\u4E0A\u306E\u540C\u5024\u9023\u7D9A\
      \u533A\u9593\u6D88\u53BB\u3068\u5217\u5727\u7E2E\u306E\u53CD\u5FA9"
  - icon: ':warning:'
    path: daily/algorithm/MatchingPaperFoldPlan.hpp
    title: "\u5BFE\u5FDC\u30BB\u30EB\u304C\u4E00\u81F4\u3059\u308B\u90E8\u5206\u884C\
      \u5217\u306E\u53CD\u5C04\u6298\u308A\u91CD\u306D\u306B\u3088\u308B\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/MatrixRingRotationPlan.hpp
    title: "\u540C\u5FC3\u9577\u65B9\u5F62\u5916\u5468\u306E\u72EC\u7ACB\u5FAA\u74B0\
      \u79FB\u52D5\u306B\u3088\u308B\u884C\u5217\u4E00\u81F4\u306E\u6700\u5C11\u7DCF\
      \u624B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/RollingBlockRoute.hpp
    title: "1\xD71\xD72 \u76F4\u65B9\u4F53\u306E\u8EE2\u304C\u308A\u306B\u3088\u308B\
      \u59FF\u52E2\u4ED8\u304D\u683C\u5B50\u6700\u77ED\u8DEF"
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
  code: "#include \"../daily/algorithm/IceStopRoute.hpp\"\n#include \"../daily/algorithm/RollingBlockRoute.hpp\"\
    \n#include \"../daily/algorithm/CornerPivotDominoRoute.hpp\"\n#include \"../daily/algorithm/ChocolateFullLineCuts.hpp\"\
    \n#include \"../daily/algorithm/MatrixRingRotationPlan.hpp\"\n#include \"../daily/algorithm/CornerHalfTurnPuzzle.hpp\"\
    \n#include \"../daily/algorithm/MatchThreeCascade.hpp\"\n#include \"../daily/algorithm/MatchingPaperFoldPlan.hpp\"\
    \n#include \"../daily/algorithm/FallingBricksAfterHits.hpp\"\n#include \"../daily/algorithm/LatinRectangleCompletion.hpp\"\
    \n#include <array>\n#include <cassert>\n#include <iostream>\n#include <set>\n\
    using namespace eez::daily::board;\nint checks = 0;\nvoid ck(bool x) {\n    ++checks;\n\
    \    assert(x);\n}\nBits bit(int h, int w, int s) {\n    Bits p(h, std::string(w,\
    \ '0'));\n    for (int i = 0; i < h; ++i)\n        for (int j = 0; j < w; ++j)\n\
    \            p[i][j] += ((s >> (i * w + j)) & 1);\n    return p;\n}\nMatrix mbit(int\
    \ h, int w, int s, int base = 2) {\n    Matrix q(h, std::vector<std::int32_t>(w));\n\
    \    for (auto &r : q)\n        for (auto &v : r) {\n            v = s % base;\n\
    \            s /= base;\n        }\n    return q;\n}\nint pc(int x) { return std::popcount(static_cast<unsigned>(x));\
    \ }\nvoid chocolate() {\n    for (int h = 1; h <= 3; ++h)\n        for (int w\
    \ = 1; w <= 3; ++w)\n            for (int m = 0; m < (1 << (h * w)); ++m) {\n\
    \                auto p = bit(h, w, m);\n                auto maxpiece = [&](int\
    \ r, int c) {\n                    std::array<int, 9> a{};\n                 \
    \   for (int i = 0; i < h; ++i)\n                        for (int j = 0; j < w;\
    \ ++j)\n                            a[3 * pc(r & ((1 << i) - 1)) + pc(c & ((1\
    \ << j) - 1))] += p[i][j] - '0';\n                    return *std::max_element(a.begin(),\
    \ a.end());\n                };\n                for (int k = 0; k <= 4; ++k)\
    \ {\n                    int best = 99;\n                    for (int r = 0; r\
    \ < (1 << (h - 1)); ++r)\n                        for (int c = 0; c < (1 << (w\
    \ - 1)); ++c)\n                            if (maxpiece(r, c) <= k)\n        \
    \                        best = std::min(best, pc(r) + pc(c));\n             \
    \       auto v = chocolate_full_line_cuts(p, k);\n                    ck((v.verdict\
    \ == ChocolateVerdict::solved) == (best < 99));\n                    if (best\
    \ < 99) {\n                        int r = 0, c = 0;\n                       \
    \ for (int i : v.rows)\n                            r |= 1 << (i - 1);\n     \
    \                   for (int j : v.columns)\n                            c |=\
    \ 1 << (j - 1);\n                        ck(maxpiece(r, c) <= k && pc(r) + pc(c)\
    \ == best);\n                    }\n                }\n            }\n}\nstd::vector<Matrix>\
    \ next_fold(const Matrix &p) {\n    int h = int(p.size()), w = int(p[0].size());\n\
    \    std::vector<Matrix> v;\n    for (int axis : {0, 1})\n        for (int keep\
    \ : {0, 1}) {\n            int n = axis ? w : h, b = axis ? h : w;\n         \
    \   for (int cut = 1; cut < n; ++cut) {\n                int thrown = keep ? cut\
    \ : n - cut;\n                if (thrown > n - thrown)\n                    continue;\n\
    \                bool ok = true;\n                for (int k = 0; k < thrown;\
    \ ++k)\n                    for (int j = 0; j < b; ++j) {\n                  \
    \      int x = cut - 1 - k, y = cut + k;\n                        if ((axis ?\
    \ p[j][x] : p[x][j]) != (axis ? p[j][y] : p[y][j]))\n                        \
    \    ok = false;\n                    }\n                if (!ok)\n          \
    \          continue;\n                Matrix z;\n                for (int r =\
    \ 0; r < h; ++r) {\n                    if (!axis && ((r < cut) == bool(keep)))\n\
    \                        continue;\n                    z.push_back({});\n   \
    \                 for (int c = 0; c < w; ++c) {\n                        if (axis\
    \ && ((c < cut) == bool(keep)))\n                            continue;\n     \
    \                   z.back().push_back(p[r][c]);\n                    }\n    \
    \            }\n                v.push_back(z);\n            }\n        }\n  \
    \  return v;\n}\nvoid folds() {\n    for (int s = 0; s < 512; s += 7) {\n    \
    \    auto p = mbit(3, 3, s);\n        std::set<Matrix> good{p};\n        std::vector<Matrix>\
    \ q{p};\n        for (size_t i = 0; i < q.size(); ++i)\n            for (auto\
    \ n : next_fold(q[i]))\n                if (good.insert(n).second)\n         \
    \           q.push_back(n);\n        for (int a = 1; a <= 3; ++a)\n          \
    \  for (int b = 1; b <= 3; ++b)\n                for (int m = 0; m < (1 << (a\
    \ * b)); ++m) {\n                    auto z = mbit(a, b, m);\n               \
    \     auto v = matching_paper_fold_plan(p, z, 3);\n                    ck((v.verdict\
    \ == FoldVerdict::solved) == bool(good.count(z)));\n                    if (v.verdict\
    \ == FoldVerdict::solved) {\n                        int t = 0, l = 0, bt = 3,\
    \ r = 3;\n                        auto cur = p;\n                        for (auto\
    \ f : v.folds) {\n                            auto allowed = next_fold(cur);\n\
    \                            if (f.row) {\n                                if\
    \ (f.drop_low)\n                                    t = f.crease;\n          \
    \                      else\n                                    bt = f.crease;\n\
    \                            } else {\n                                if (f.drop_low)\n\
    \                                    l = f.crease;\n                         \
    \       else\n                                    r = f.crease;\n            \
    \                }\n                            Matrix n;\n                  \
    \          for (int i = t; i < bt; ++i)\n                                n.emplace_back(p[i].begin()\
    \ + l, p[i].begin() + r);\n                            ck(std::find(allowed.begin(),\
    \ allowed.end(), n) != allowed.end());\n                            cur = n;\n\
    \                        }\n                        ck(cur == z);\n          \
    \          }\n                }\n    }\n}\nBits stable(Bits p) {\n    int n =\
    \ int(p.size()), w = int(p[0].size());\n    Bits a(n, std::string(w, '0'));\n\
    \    a[0] = p[0];\n    for (int k = 0; k < n * w; ++k)\n        for (int i = 0;\
    \ i < n; ++i)\n            for (int j = 0; j < w; ++j) {\n                if (p[i][j]\
    \ == '1' &&\n                    ((i && a[i - 1][j] == '1') || (j && a[i][j -\
    \ 1] == '1') ||\n                     (i + 1 < n && a[i + 1][j] == '1') || (j\
    \ + 1 < w && a[i][j + 1] == '1')))\n                    a[i][j] = '1';\n     \
    \       }\n    return a;\n}\nvoid brick() {\n    int h = 2, w = 3;\n    for (int\
    \ s = 0; s < 64; ++s) {\n        auto p = bit(h, w, s);\n        if (stable(p)\
    \ != p)\n            continue;\n        for (int a = 0; a < 6; ++a)\n        \
    \    for (int b = 0; b < 6; ++b)\n                for (int c = 0; c < 6; ++c)\
    \ {\n                    auto q = p;\n                    std::vector<int> f;\n\
    \                    std::vector<Cell> hits;\n                    for (int k :\
    \ {a, b, c}) {\n                        hits.push_back({k / w, k % w});\n    \
    \                    q[k / w][k % w] = '0';\n                        auto x =\
    \ stable(q);\n                        int count = 0;\n                       \
    \ for (int i = 0; i < h; ++i)\n                            for (int j = 0; j <\
    \ w; ++j)\n                                count += q[i][j] != x[i][j];\n    \
    \                    q = x;\n                        f.push_back(count);\n   \
    \                 }\n                    auto v = falling_bricks_after_hits(p,\
    \ hits);\n                    ck(v.fell == f && v.final == q);\n             \
    \   }\n    }\n}\nvoid cascade() {\n    for (int s = 0; s < 19683; ++s) {\n   \
    \     auto a = mbit(3, 3, s, 3), p = a;\n        std::vector<std::set<int>> hits;\n\
    \        for (;;) {\n            std::set<int> z;\n            for (int i = 0;\
    \ i < 3; ++i) {\n                if (a[i][0] && a[i][0] == a[i][1] && a[i][1]\
    \ == a[i][2])\n                    for (int j = 0; j < 3; ++j)\n             \
    \           z.insert(3 * i + j);\n                if (a[0][i] && a[0][i] == a[1][i]\
    \ && a[1][i] == a[2][i])\n                    for (int j = 0; j < 3; ++j)\n  \
    \                      z.insert(3 * j + i);\n            }\n            if (z.empty())\n\
    \                break;\n            hits.push_back(z);\n            for (int\
    \ j : z)\n                a[j / 3][j % 3] = 0;\n            for (int j = 0; j\
    \ < 3; ++j)\n                for (int k = 0; k < 3; ++k)\n                   \
    \ for (int i = 2; i > 0; --i)\n                        if (!a[i][j])\n       \
    \                     std::swap(a[i][j], a[i - 1][j]);\n        }\n        auto\
    \ v = match_three_cascade(p);\n        ck(v.stable == a && v.removed.size() ==\
    \ hits.size());\n        for (size_t i = 0; i < hits.size(); ++i) {\n        \
    \    std::set<int> cells;\n            for (auto c : v.removed[i])\n         \
    \       cells.insert(c.r * 3 + c.c);\n            ck(cells == hits[i]);\n    \
    \    }\n    }\n}\nvoid latin() {\n    std::vector<int> x{0, 1, 2};\n    std::vector<std::vector<int>>\
    \ perm;\n    do {\n        perm.push_back(x);\n    } while (std::next_permutation(x.begin(),\
    \ x.end()));\n    std::set<Matrix> good;\n    for (auto a : perm)\n        for\
    \ (auto b : perm)\n            for (auto c : perm) {\n                Matrix p\
    \ = {a, b, c};\n                bool ok = true;\n                for (int j =\
    \ 0; j < 3; ++j)\n                    if (std::set<int>{a[j], b[j], c[j]}.size()\
    \ != 3)\n                        ok = false;\n                if (ok) {\n    \
    \                good.insert(p);\n                    p.pop_back();\n        \
    \            good.insert(p);\n                    p.pop_back();\n            \
    \        good.insert(p);\n                }\n            }\n    for (int r = 1;\
    \ r <= 3; ++r) {\n        int z = 1;\n        for (int i = 0; i < 3 * r; ++i)\n\
    \            z *= 3;\n        for (int s = 0; s < z; ++s) {\n            auto\
    \ p = mbit(r, 3, s, 3);\n            auto result = latin_rectangle_completion(3,\
    \ p);\n            ck(bool(result) == bool(good.count(p)));\n            if (result)\n\
    \                ck(result->size() == 3 && good.count(*result) &&\n          \
    \         std::equal(p.begin(), p.end(), result->begin()));\n        }\n    }\n\
    \    ck(latin_rectangle_completion(8, {})->size() == 8);\n}\nvoid corners() {\n\
    \    Matrix base = {{0, 1, 2}, {3, 4, 5}, {6, 7, 8}};\n    auto turn = [](Matrix\
    \ a, int d) {\n        int i = d / 2, j = d % 2;\n        std::swap(a[i][j], a[i\
    \ + 1][j + 1]);\n        std::swap(a[i][j + 1], a[i + 1][j]);\n        return\
    \ a;\n    };\n    std::map<Matrix, int> ds{{base, 0}};\n    std::vector<Matrix>\
    \ q{base};\n    for (size_t i = 0; i < q.size(); ++i) {\n        int d = ds[q[i]];\n\
    \        if (d == 5)\n            continue;\n        for (int j = 0; j < 4; ++j)\
    \ {\n            auto v = turn(q[i], j);\n            if (ds.emplace(v, d + 1).second)\n\
    \                q.push_back(v);\n        }\n    }\n    for (auto [t, d] : ds)\n\
    \        for (int b : std::array<int, 2>{d, std::max(0, d - 1)}) {\n         \
    \   auto p = corner_half_turn_puzzle(base, t, b);\n            ck((p.verdict ==\
    \ HalfTurnVerdict::solved) == (d <= b));\n            if (d <= b) {\n        \
    \        auto v = base;\n                for (auto c : p.corners)\n          \
    \          v = turn(v, 2 * c.r + c.c);\n                ck(v == t && int(p.corners.size())\
    \ == d);\n            }\n        }\n}\nvoid rings() {\n    Matrix a(4, std::vector<std::int32_t>(4));\n\
    \    int k = 0;\n    for (auto &row : a)\n        for (auto &v : row)\n      \
    \      v = k++;\n    std::vector<std::vector<Cell>> pos = {\n        {{0, 0},\
    \ {0, 1}, {0, 2}, {0, 3}, {1, 3}, {2, 3}, {3, 3}, {3, 2}, {3, 1}, {3, 0}, {2,\
    \ 0}, {1, 0}},\n        {{1, 1}, {1, 2}, {2, 2}, {2, 1}}};\n    auto shift = [&](Matrix\
    \ v, int ring, int dir) {\n        auto p = v;\n        auto s = pos[ring];\n\
    \        int n = int(s.size());\n        for (int i = 0; i < n; ++i) {\n     \
    \       auto x = s[i], y = s[(i + dir + n) % n];\n            v[x.r][x.c] = p[y.r][y.c];\n\
    \        }\n        return v;\n    };\n    std::vector<Matrix> q{a};\n    std::map<Matrix,\
    \ int> ds{{a, 0}};\n    for (size_t i = 0; i < q.size(); ++i)\n        for (int\
    \ r : {0, 1})\n            for (int d : {-1, 1}) {\n                auto y = shift(q[i],\
    \ r, d);\n                if (ds.emplace(y, ds[q[i]] + 1).second)\n          \
    \          q.push_back(y);\n            }\n    for (auto [t, d] : ds) {\n    \
    \    auto p = matrix_ring_rotation_plan(a, t);\n        ck(p && p->moves == d);\n\
    \        auto v = a;\n        for (int r = 0; r < 2; ++r)\n            for (int\
    \ k_ = 0; k_ < std::abs(p->offsets[r]); ++k_)\n                v = shift(v, r,\
    \ p->offsets[r] > 0 ? 1 : -1);\n        ck(v == t);\n    }\n    ck(!matrix_ring_rotation_plan({{1,\
    \ 2, 3}}, {{3, 2, 1}}));\n}\nvoid routes() {\n    for (int mask = 0; mask < (1\
    \ << 12); mask += 59) {\n        int h = 3, w = 4, n = h * w;\n        auto f\
    \ = bit(h, w, mask);\n        for (auto &row : f)\n            for (auto &ch :\
    \ row)\n                ch = ch == '0' ? '.' : '#';\n        auto free = [&](int\
    \ r, int c) { return r >= 0 && r < h && c >= 0 && c < w && f[r][c] == '.'; };\n\
    \        std::array<int, 4> dr{-1, 0, 1, 0}, dc{0, 1, 0, -1};\n        using D\
    \ = std::pair<int, int>;\n        const D no = {999, 999};\n        std::vector<std::vector<D>>\
    \ dist(n, std::vector<D>(n, no));\n        auto roll = [&](int k, int d) {\n \
    \           int r = k / w, c = k % w, dd = 0;\n            while (free(r + dr[d],\
    \ c + dc[d])) {\n                r += dr[d];\n                c += dc[d];\n  \
    \              ++dd;\n            }\n            return std::pair{r * w + c, dd};\n\
    \        };\n        for (int i = 0; i < n; ++i)\n            if (free(i / w,\
    \ i % w)) {\n                dist[i][i] = {0, 0};\n                for (int d\
    \ = 0; d < 4; ++d) {\n                    auto [j, z] = roll(i, d);\n        \
    \            if (z)\n                        dist[i][j] = {z, 1};\n          \
    \      }\n            }\n        for (int k = 0; k < n; ++k)\n            for\
    \ (int i = 0; i < n; ++i)\n                for (int j = 0; j < n; ++j)\n     \
    \               dist[i][j] = std::min(dist[i][j], D{dist[i][k].first + dist[k][j].first,\n\
    \                                                        dist[i][k].second + dist[k][j].second});\n\
    \        for (int s = 0; s < n; ++s)\n            if (free(s / w, s % w)) {\n\
    \                using Pair = std::pair<int, int>;\n                std::map<Pair,\
    \ int> bd{{{s, s}, 0}};\n                std::queue<Pair> q;\n               \
    \ q.emplace(s, s);\n                while (!q.empty()) {\n                   \
    \ auto z = q.front();\n                    q.pop();\n                    auto\
    \ [a, b] = z;\n                    for (int d = 0; d < 4; ++d) {\n           \
    \             int loR = a / w, hiR = b / w, loC = a % w, hiC = b % w;\n      \
    \                  if (a == b) {\n                            int r1 = loR + dr[d],\
    \ c1 = loC + dc[d], r2 = r1 + dr[d], c2 = c1 + dc[d];\n                      \
    \      if (!free(r1, c1) || !free(r2, c2))\n                                continue;\n\
    \                            int x = r1 * w + c1, y = r2 * w + c2;\n         \
    \                   auto next = std::minmax(x, y);\n                         \
    \   Pair p = {next.first, next.second};\n                            if (bd.emplace(p,\
    \ bd[z] + 1).second)\n                                q.push(p);\n           \
    \             } else {\n                            bool along = (loR == hiR)\
    \ ? dc[d] != 0 : dr[d] != 0;\n                            int y1 = loR + dr[d],\
    \ y2 = hiR + dr[d], x1 = loC + dc[d], x2 = hiC + dc[d];\n                    \
    \        if (along) {\n                                int r = d <= 1 ? (d ==\
    \ 0 ? y1 : y2) : (d == 2 ? y2 : y1),\n                                    c =\
    \ d <= 1 ? (d == 0 ? x1 : x2) : (d == 2 ? x2 : x1);\n                        \
    \        if (!free(r, c))\n                                    continue;\n   \
    \                             Pair p = {r * w + c, r * w + c};\n             \
    \                   if (bd.emplace(p, bd[z] + 1).second)\n                   \
    \                 q.push(p);\n                            } else if (free(y1,\
    \ x1) && free(y2, x2)) {\n                                Pair p = {y1 * w + x1,\
    \ y2 * w + x2};\n                                if (bd.emplace(p, bd[z] + 1).second)\n\
    \                                    q.push(p);\n                            }\n\
    \                        }\n                    }\n                }\n       \
    \         for (int t = 0; t < n; ++t)\n                    if (free(t / w, t %\
    \ w)) {\n                        auto p = ice_stop_route(f, {s / w, s % w}, {t\
    \ / w, t % w});\n                        ck(bool(p) == (dist[s][t] != no));\n\
    \                        if (p) {\n                            int x = s, dd =\
    \ 0;\n                            for (char ch : p->commands) {\n            \
    \                    auto [y, v] = roll(x, int(std::string(\"URDL\").find(ch)));\n\
    \                                x = y;\n                                dd +=\
    \ v;\n                            }\n                            ck(x == t &&\
    \ dd == dist[s][t].first && p->distance == dd &&\n                           \
    \    int(p->commands.size()) == dist[s][t].second);\n                        }\n\
    \                        auto block = rolling_block_route(f, {s / w, s % w}, {t\
    \ / w, t % w});\n                        auto it = bd.find({t, t});\n        \
    \                ck(bool(block) == (it != bd.end()));\n                      \
    \  if (block)\n                            ck(int(block->size()) == it->second);\n\
    \                    }\n            }\n        std::map<std::pair<int, int>, int>\
    \ ids;\n        std::vector<DominoPose> poses;\n        for (int i = 0; i < n;\
    \ ++i)\n            for (int v : {0, 1})\n                if (free(i / w, i %\
    \ w) && free(i / w + v, i % w + 1 - v)) {\n                    ids.emplace(std::pair{i,\
    \ v}, int(poses.size()));\n                    poses.push_back({{i / w, i % w},\
    \ bool(v)});\n                }\n        for (int i = 0; i < int(poses.size());\
    \ ++i) {\n            std::queue<int> todo;\n            todo.push(i);\n     \
    \       std::vector<int> dst(poses.size(), -1);\n            dst[i] = 0;\n   \
    \         while (!todo.empty()) {\n                int a = todo.front();\n   \
    \             todo.pop();\n                auto x = poses[a];\n              \
    \  for (int j = 0; j < int(poses.size()); ++j) {\n                    auto y =\
    \ poses[j];\n                    bool arc = false;\n                    if (x.vertical\
    \ == y.vertical)\n                        arc = (x.anchor.r == y.anchor.r && x.anchor.c\
    \ + 1 == y.anchor.c) ||\n                              (x.anchor.r + 1 == y.anchor.r\
    \ && x.anchor.c == y.anchor.c);\n                    else if (x.anchor == y.anchor\
    \ && free(x.anchor.r + 1, x.anchor.c + 1))\n                        arc = true;\n\
    \                    if (arc && dst[j] < 0) {\n                        dst[j]\
    \ = dst[a] + 1;\n                        todo.push(j);\n                    }\n\
    \                }\n            }\n            for (int j = 0; j < int(poses.size());\
    \ ++j) {\n                auto p = corner_pivot_domino_route(f, poses[i], poses[j]);\n\
    \                ck(bool(p) == (dst[j] >= 0));\n                if (p)\n     \
    \               ck(int(p->size()) == dst[j]);\n            }\n        }\n    }\n\
    }\nint main() {\n    chocolate();\n    folds();\n    brick();\n    cascade();\n\
    \    latin();\n    corners();\n    rings();\n    routes();\n    ck(chocolate_full_line_cuts({\"\
    11\", \"11\"}, 1, 0).verdict == ChocolateVerdict::width_limit);\n    ck(corner_half_turn_puzzle({{0,\
    \ 1}, {2, 3}}, {{1, 0}, {2, 3}}, 5, 0).verdict ==\n       HalfTurnVerdict::state_limit);\n\
    \    ck(matching_paper_fold_plan({{1, 1}}, {{1}}, 0).verdict == FoldVerdict::axis_limit);\n\
    \    std::cout << \"grid batch 04: \" << checks << \" assertions passed\\n\";\n\
    }\n"
  dependsOn:
  - daily/algorithm/IceStopRoute.hpp
  - daily/algorithm/RollingBlockRoute.hpp
  - daily/algorithm/CornerPivotDominoRoute.hpp
  - daily/algorithm/ChocolateFullLineCuts.hpp
  - daily/algorithm/MatrixRingRotationPlan.hpp
  - daily/algorithm/CornerHalfTurnPuzzle.hpp
  - daily/algorithm/MatchThreeCascade.hpp
  - daily/algorithm/MatchingPaperFoldPlan.hpp
  - daily/algorithm/FallingBricksAfterHits.hpp
  - daily/algorithm/LatinRectangleCompletion.hpp
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: tests/sequence_grid_04.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid_04.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid_04.cpp
- /library/tests/sequence_grid_04.cpp.html
title: tests/sequence_grid_04.cpp
---
