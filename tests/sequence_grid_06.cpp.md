---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CastleWallMerge.hpp
    title: "\u4E00\u8FBA\u8FFD\u52A0\u5F8C\u306E\u6700\u5927\u9023\u7D50\u6210\u5206\
      \u30B5\u30A4\u30BA"
  - icon: ':warning:'
    path: daily/algorithm/ColumnQueensReposition.hpp
    title: "\u5217\u3092\u5909\u3048\u305A\u306B\u30AF\u30A4\u30FC\u30F3\u306E\u885D\
      \u7A81\u3092\u89E3\u6D88\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DecrementalGridExitCosts.hpp
    title: "\u901A\u884C\u6599\u3092\u9806\u306B\u96F6\u3078\u4E0B\u3052\u308B\u683C\
      \u5B50\u306E\u8131\u51FA\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/ExamSeatingLayout.hpp
    title: "\u6A2A\u30FB\u659C\u3081\u96A3\u63A5\u3092\u7981\u6B62\u3059\u308B\u683C\
      \u5B50\u6700\u5927\u91CD\u307F\u72EC\u7ACB\u96C6\u5408"
  - icon: ':warning:'
    path: daily/algorithm/IslandBridgeFill.hpp
    title: "\u4E8C\u3064\u306E\u56DB\u9023\u7D50\u6210\u5206\u9593\u3092\u9023\u7D50\
      \u3059\u308B\u6700\u5C110\u21921\u5909\u66F4"
  - icon: ':warning:'
    path: daily/algorithm/IslandDisconnectPlan.hpp
    title: "\u4E8C\u5024\u30BB\u30EB\u96C6\u5408\u306E\u56DB\u9023\u7D50\u6210\u5206\
      \u6570\u30921\u4EE5\u5916\u306B\u3059\u308B\u6700\u5C11\u9802\u70B9\u524A\u9664"
  - icon: ':warning:'
    path: daily/algorithm/KeyDoorGatherRoute.hpp
    title: "\u30E9\u30D9\u30EB\u96C6\u5408\u306E\u53CE\u96C6\u72B6\u614B\u3068\u9032\
      \u5165\u6761\u4EF6\u4ED8\u304D\u683C\u5B50\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/QuotaDominoRectangle.hpp
    title: "\u6A2A\u5411\u304D\u679A\u6570\u3092\u6307\u5B9A\u3057\u3066\u30C9\u30DF\
      \u30CE\u3067\u6577\u304D\u8A70\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SparseQueenLampBoard.hpp
    title: "\u884C\u30FB\u5217\u30FB\u5BFE\u89D2\u7DDA\u306E\u70B9\u5B58\u5728\u7167\
      \u4F1A\u3068\u516B\u8FD1\u508D\u30FB\u81EA\u8EAB\u306E\u70B9\u524A\u9664"
  - icon: ':warning:'
    path: daily/algorithm/TerrainEscapeFill.hpp
    title: "\u5168\u30BB\u30EB\u304B\u3089\u5883\u754C\u3078\u306E\u5024\u975E\u5897\
      \u52A0\u7D4C\u8DEF\u3092\u4FDD\u8A3C\u3059\u308B\u6700\u5C0F\u70B9\u52A0\u7B97"
  - icon: ':heavy_check_mark:'
    path: daily/graph/Lowlink.hpp
    title: "\u6A4B\u30FB\u95A2\u7BC0\u70B9\u30FB\u4E8C\u8FBA\u9023\u7D50\u6210\u5206"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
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
  code: "#include \"../daily/algorithm/ColumnQueensReposition.hpp\"\n#include \"../daily/algorithm/CastleWallMerge.hpp\"\
    \n#include \"../daily/algorithm/TerrainEscapeFill.hpp\"\n#include \"../daily/algorithm/IslandBridgeFill.hpp\"\
    \n#include \"../daily/algorithm/IslandDisconnectPlan.hpp\"\n#include \"../daily/algorithm/KeyDoorGatherRoute.hpp\"\
    \n#include \"../daily/algorithm/DecrementalGridExitCosts.hpp\"\n#include \"../daily/algorithm/QuotaDominoRectangle.hpp\"\
    \n#include \"../daily/algorithm/SparseQueenLampBoard.hpp\"\n#include \"../daily/algorithm/ExamSeatingLayout.hpp\"\
    \n#include <array>\n#include <cassert>\n#include <iostream>\n#include <numeric>\n\
    #include <set>\nusing namespace eez::daily::board;\nint checks;\nvoid ck(bool\
    \ v) {\n    ++checks;\n    assert(v);\n}\nBits bits(int h, int w, int m) {\n \
    \   Bits a(h, std::string(w, '0'));\n    for (int i = 0; i < h; ++i)\n       \
    \ for (int j = 0; j < w; ++j)\n            a[i][j] += ((m >> (i * w + j)) & 1);\n\
    \    return a;\n}\nint pc(int v) { return std::popcount(static_cast<unsigned>(v));\
    \ }\nint groups(int m, int h, int w) {\n    int count = 0;\n    for (int k = 0;\
    \ k < h * w; ++k)\n        if ((m >> k) & 1) {\n            int s = 1 << k;\n\
    \            for (int i = 0; i < h * w; ++i)\n                for (int u = 0;\
    \ u < h * w; ++u)\n                    if ((s >> u) & 1)\n                   \
    \     for (int v = 0; v < h * w; ++v)\n                            if (((m >>\
    \ v) & 1) && std::abs(v / w - u / w) + std::abs(v % w - u % w) == 1)\n       \
    \                         s |= 1 << v;\n            m &= ~s;\n            ++count;\n\
    \        }\n    return count;\n}\nvoid islands() {\n    std::array<int, 512> g{};\n\
    \    for (int i = 0; i < 512; ++i)\n        g[i] = groups(i, 3, 3);\n    for (int\
    \ s = 0; s < 512; ++s) {\n        auto p = bits(3, 3, s);\n        int best =\
    \ 10;\n        for (int t = 0; t < 512; ++t)\n            if ((t & s) == t &&\
    \ g[t] != 1)\n                best = std::min(best, pc(s ^ t));\n        auto\
    \ del = island_disconnect_plan(p);\n        ck(int(del.size()) == best);\n   \
    \     int m = s;\n        for (auto c : del) {\n            int k = c.r * 3 +\
    \ c.c;\n            ck((m >> k) & 1);\n            m ^= 1 << k;\n        }\n \
    \       ck(g[m] != 1);\n        if (g[s] != 2)\n            continue;\n      \
    \  best = 10;\n        for (int t = 0; t < 512; ++t)\n            if ((t & s)\
    \ == s && g[t] == 1)\n                best = std::min(best, pc(s ^ t));\n    \
    \    auto add = island_bridge_fill(p);\n        ck(int(add.size()) == best);\n\
    \        m = s;\n        for (auto c : add) {\n            int k = c.r * 3 + c.c;\n\
    \            ck(!((m >> k) & 1));\n            m ^= 1 << k;\n        }\n     \
    \   ck(g[m] == 1);\n    }\n}\nvoid terrain() {\n    for (int s = 0; s < 19683;\
    \ s += 2) {\n        int k = s;\n        Matrix z(3, std::vector<std::int32_t>(3));\n\
    \        for (auto &r : z)\n            for (auto &x : r) {\n                x\
    \ = k % 3 - 1;\n                k /= 3;\n            }\n        auto p = terrain_escape_fill(z);\n\
    \        std::int64_t vol = 0;\n        for (int i = 0; i < 3; ++i)\n        \
    \    for (int j = 0; j < 3; ++j) {\n                int y = z[i][j];\n       \
    \         if (i == 1 && j == 1)\n                    y = std::max(y, std::min({z[0][1],\
    \ z[1][0], z[1][2], z[2][1]}));\n                ck(y == p.level[i][j]);\n   \
    \             vol += y - z[i][j];\n            }\n        ck(p.volume == vol);\n\
    \    }\n    Matrix large(5, std::vector<std::int32_t>(5, INT32_MAX));\n    for\
    \ (int i = 1; i < 4; ++i)\n        for (int j = 1; j < 4; ++j)\n            large[i][j]\
    \ = INT32_MIN;\n    auto p = terrain_escape_fill(large);\n    ck(p.volume == 9LL\
    \ * UINT32_MAX);\n}\nvoid queens() {\n    for (int n = 1; n <= 7; ++n)\n     \
    \   for (int z = 0; z < 24; ++z) {\n            std::vector<int> a(n), p(n);\n\
    \            std::vector<std::uint32_t> cost(n);\n            Bits g(n, std::string(n,\
    \ '1'));\n            for (int i = 0; i < n; ++i) {\n                a[i] = (i\
    \ + z * i + z) % n;\n                p[i] = i;\n                cost[i] = (i *\
    \ i + z) % 7;\n                if (z % 4)\n                    g[(i * i + z) %\
    \ n][i] = '0';\n            }\n            int best = 999;\n            do {\n\
    \                bool ok = true;\n                int sum = 0;\n             \
    \   for (int j = 0; j < n; ++j) {\n                    if (g[p[j]][j] != '1')\n\
    \                        ok = false;\n                    sum += a[j] == p[j]\
    \ ? 0 : int(cost[j]);\n                    for (int i = 0; i < j; ++i)\n     \
    \                   if (std::abs(p[i] - p[j]) == j - i)\n                    \
    \        ok = false;\n                }\n                if (ok)\n           \
    \         best = std::min(best, sum);\n            } while (std::next_permutation(p.begin(),\
    \ p.end()));\n            auto v = column_queens_reposition(a, g, cost);\n   \
    \         ck(bool(v) == (best < 999));\n            if (v) {\n               \
    \ ck(v->cost == std::uint64_t(best));\n                for (int j = 0; j < n;\
    \ ++j) {\n                    ck(g[v->row[j]][j] == '1');\n                  \
    \  for (int i = 0; i < j; ++i)\n                        ck(v->row[j] != v->row[i]\
    \ && std::abs(v->row[j] - v->row[i]) != j - i);\n                }\n         \
    \   }\n        }\n}\nvoid dominos() {\n    for (int h = 0; h <= 5; ++h)\n    \
    \    for (int w = 0; w <= 5; ++w) {\n            std::set<int> good;\n       \
    \     auto enumerate = [&](auto &&self, unsigned used, int k) -> void {\n    \
    \            int t = 0;\n                while (t < h * w && ((used >> t) & 1))\n\
    \                    ++t;\n                if (t == h * w) {\n               \
    \     good.insert(k);\n                    return;\n                }\n      \
    \          if (t % w + 1 < w && !((used >> (t + 1)) & 1))\n                  \
    \  self(self, used | (3U << t), k + 1);\n                if (t / w + 1 < h &&\
    \ !((used >> (t + w)) & 1))\n                    self(self, used | (1U << t) |\
    \ (1U << (t + w)), k);\n            };\n            enumerate(enumerate, 0, 0);\n\
    \            for (int k = -1; k <= h * w / 2 + 1; ++k) {\n                auto\
    \ v = quota_domino_rectangle(h, w, k);\n                ck(bool(v) == bool(good.count(k)));\n\
    \                if (v) {\n                    int cnt = 0;\n                \
    \    std::vector<int> covered(h * w);\n                    for (auto [s, t] :\
    \ *v) {\n                        ck(std::abs(s.r - t.r) + std::abs(s.c - t.c)\
    \ == 1);\n                        ++covered.at(s.r * w + s.c);\n             \
    \           ++covered.at(t.r * w + t.c);\n                        cnt += s.r ==\
    \ t.r;\n                    }\n                    ck(cnt == k && std::all_of(covered.begin(),\
    \ covered.end(), [](int x) { return x == 1; }));\n                }\n        \
    \    }\n        }\n}\nvoid castle() {\n    std::vector<std::pair<int, int>> e;\n\
    \    for (int i = 0; i < 6; ++i)\n        for (int j = 0; j < i; ++j)\n      \
    \      if (std::abs(i / 3 - j / 3) + std::abs(i % 3 - j % 3) == 1)\n         \
    \       e.emplace_back(j, i);\n    for (int mask = 0; mask < (1 << int(e.size()));\
    \ ++mask) {\n        Matrix a(2, std::vector<std::int32_t>(3));\n        for (int\
    \ k = 0; k < int(e.size()); ++k)\n            if ((mask >> k) & 1) {\n       \
    \         auto [x, y] = e[k];\n                a[x / 3][x % 3] |= (y == x + 1\
    \ ? 4 : 8);\n                a[y / 3][y % 3] |= (y == x + 1 ? 1 : 2);\n      \
    \      }\n        auto stats = [&](int m) {\n            std::array<int, 6> comp{0,\
    \ 1, 2, 3, 4, 5};\n            for (int k = 0; k < int(e.size()); ++k)\n     \
    \           if (!((m >> k) & 1)) {\n                    auto [x, y] = e[k];\n\
    \                    int v = comp[y], u = comp[x];\n                    for (auto\
    \ &z : comp)\n                        if (z == v)\n                          \
    \  z = u;\n                }\n            std::map<int, int> sz;\n           \
    \ int mx = 0;\n            for (int u : comp)\n                mx = std::max(mx,\
    \ ++sz[u]);\n            return std::pair{int(sz.size()), mx};\n        };\n \
    \       auto p = castle_wall_merge(a);\n        auto [count, orig] = stats(mask);\n\
    \        int best = orig;\n        for (int k = 0; k < int(e.size()); ++k)\n \
    \           best = std::max(best, stats(mask & ~(1 << k)).second);\n        ck(p.rooms\
    \ == count && p.largest_before == orig && p.largest_after == best);\n        if\
    \ (p.removed) {\n            auto [x, y] = *p.removed;\n            int k = 0;\n\
    \            while (e[k] != std::pair{x.r * 3 + x.c, y.r * 3 + y.c})\n       \
    \         ++k;\n            ck((mask >> k & 1) && stats(mask & ~(1 << k)).second\
    \ == best);\n        }\n    }\n}\nvoid exitcost() {\n    for (int z = 1; z <=\
    \ 60; ++z) {\n        int h = 3 + z % 4, w = 3 + (z / 4) % 5;\n        DecrementalGridExitCosts\
    \ g(h, w);\n        std::vector<int> a(h * w, 1);\n        for (int k = 0; k <\
    \ h * w * 2; ++k) {\n            int rm = (z + k * k + z * k * 11) % (h * w);\n\
    \            std::vector<int> ds(h * w, 99);\n            for (int r = 0; r <\
    \ h; ++r)\n                for (int c = 0; c < w; ++c)\n                    if\
    \ (!r || !c || r + 1 == h || c + 1 == w)\n                        ds[r * w + c]\
    \ = 0;\n            for (int rep = 0; rep < h * w; ++rep)\n                for\
    \ (int i = 0; i < h * w; ++i)\n                    for (int j : std::array<int,\
    \ 4>{i - w, i + w, i - 1, i + 1})\n                        if (j >= 0 && j < h\
    \ * w && std::abs(i / w - j / w) + std::abs(i % w - j % w) == 1)\n           \
    \                 ds[i] = std::min(ds[i], ds[j] + a[j]);\n            for (int\
    \ i = 0; i < h * w; ++i)\n                ck(g.cost({i / w, i % w}) == ds[i]);\n\
    \            auto [changed, old] = g.erase({rm / w, rm % w});\n            ck(changed\
    \ == bool(a[rm]) && old == ds[rm]);\n            a[rm] = 0;\n        }\n    }\n\
    }\nvoid lamps() {\n    SparseQueenLampBoard g(10);\n    std::set<std::pair<int,\
    \ int>> live;\n    for (int i = 0; i < 400; ++i) {\n        int r = (i * i + 3\
    \ * i + 9) % 10, c = (7 * i + 4) % 10;\n        ck(g.enable({r, c}) == live.emplace(r,\
    \ c).second);\n        int t = (3 * i + i * i) % 10, u = (i * 9 + 7) % 10;\n \
    \       bool light = false;\n        for (auto [y, x] : live)\n            if\
    \ (y == t || x == u || std::abs(x - u) == std::abs(y - t))\n                light\
    \ = true;\n        ck(g.query_and_extinguish({t, u}) == light);\n        for (int\
    \ y = t - 1; y <= t + 1; ++y)\n            for (int x = u - 1; x <= u + 1; ++x)\n\
    \                live.erase({y, x});\n    }\n    SparseQueenLampBoard large(INT32_MAX);\n\
    \    large.enable({INT32_MAX - 1, INT32_MAX - 1});\n    ck(large.query_and_extinguish({0,\
    \ 0}));\n}\nvoid seating() {\n    for (int m = 0; m < 512; ++m) {\n        auto\
    \ a = bits(3, 3, m);\n        std::vector<std::vector<std::uint32_t>> w(3, std::vector<std::uint32_t>(3));\n\
    \        for (int i = 0; i < 9; ++i)\n            w[i / 3][i % 3] = (i * i + m)\
    \ % 7;\n        auto ok = [&](int x) {\n            for (int i = 0; i < 9; ++i)\n\
    \                for (int j = 0; j < i; ++j)\n                    if (((x >> i)\
    \ & (x >> j) & 1) && std::abs(i % 3 - j % 3) == 1 &&\n                       \
    \ std::abs(i / 3 - j / 3) <= 1)\n                        return false;\n     \
    \       return true;\n        };\n        auto val = [&](int x) {\n          \
    \  int v = 0;\n            for (int i = 0; i < 9; ++i)\n                if ((x\
    \ >> i) & 1)\n                    v += w[i / 3][i % 3];\n            return v;\n\
    \        };\n        int best = 0;\n        for (int x = m;; x = (x - 1) & m)\
    \ {\n            if (ok(x))\n                best = std::max(best, val(x));\n\
    \            if (!x)\n                break;\n        }\n        auto v = exam_seating_layout(a,\
    \ w);\n        ck(v.profit == std::uint64_t(best));\n        int x = 0;\n    \
    \    for (auto c : v.chosen)\n            x |= 1 << (c.r * 3 + c.c);\n       \
    \ ck((x & m) == x && ok(x) && val(x) == best);\n    }\n}\nvoid keys() {\n    for\
    \ (int s = 0; s < 1024; ++s) {\n        int t = s;\n        Bits f(2, std::string(3,\
    \ '.'));\n        for (int i = 1; i < 6; ++i) {\n            f[i / 3][i % 3] =\
    \ \".aA#\"[t % 4];\n            t /= 4;\n        }\n        f[1][2] = 'b';\n \
    \       unsigned goal = 2;\n        for (auto const &r : f)\n            if (r.find('a')\
    \ != std::string::npos)\n                goal |= 1;\n        std::array<int, 24>\
    \ d;\n        d.fill(99);\n        d[0] = 0;\n        std::queue<int> q;\n   \
    \     q.push(0);\n        int best = 99;\n        while (!q.empty()) {\n     \
    \       int u = q.front();\n            q.pop();\n            unsigned mask =\
    \ u % 4;\n            int p = u / 4;\n            if (mask == goal)\n        \
    \        best = std::min(best, d[u]);\n            for (int v = 0; v < 6; ++v)\
    \ {\n                if (std::abs(v / 3 - p / 3) + std::abs(v % 3 - p % 3) !=\
    \ 1)\n                    continue;\n                char c = f[v / 3][v % 3];\n\
    \                if (c == '#' || (c == 'A' && !(mask & 1)))\n                \
    \    continue;\n                int y = 4 * v + int(mask | (c == 'a' ? 1U : c\
    \ == 'b' ? 2U : 0U));\n                if (d[y] == 99) {\n                   \
    \ d[y] = d[u] + 1;\n                    q.push(y);\n                }\n      \
    \      }\n        }\n        auto ans = key_door_gather_route(f, {0, 0});\n  \
    \      ck((ans.verdict == KeyDoorVerdict::solved) == (best != 99));\n        if\
    \ (best < 99) {\n            ck(int(ans.commands.size()) == best);\n         \
    \   int y = 0, x = 0;\n            unsigned mask = 0;\n            for (char c\
    \ : ans.commands) {\n                y += (c == 'D') - (c == 'U');\n         \
    \       x += (c == 'R') - (c == 'L');\n                ck(y >= 0 && x >= 0 &&\
    \ y < 2 && x < 3);\n                char v = f[y][x];\n                ck(v !=\
    \ '#' && (v != 'A' || (mask & 1)));\n                mask |= v == 'a' ? 1 : v\
    \ == 'b' ? 2 : 0;\n            }\n            ck(mask == goal);\n        }\n \
    \   }\n}\nint main() {\n    islands();\n    terrain();\n    queens();\n    dominos();\n\
    \    castle();\n    exitcost();\n    lamps();\n    seating();\n    keys();\n \
    \   std::cout << \"grid batch 06: \" << checks << \" assertions passed\\n\";\n\
    }\n"
  dependsOn:
  - daily/algorithm/ColumnQueensReposition.hpp
  - daily/algorithm/CastleWallMerge.hpp
  - daily/algorithm/TerrainEscapeFill.hpp
  - daily/algorithm/IslandBridgeFill.hpp
  - daily/algorithm/IslandDisconnectPlan.hpp
  - daily/graph/Lowlink.hpp
  - daily/algorithm/KeyDoorGatherRoute.hpp
  - daily/algorithm/DecrementalGridExitCosts.hpp
  - daily/algorithm/QuotaDominoRectangle.hpp
  - daily/algorithm/SparseQueenLampBoard.hpp
  - daily/algorithm/ExamSeatingLayout.hpp
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: tests/sequence_grid_06.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid_06.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid_06.cpp
- /library/tests/sequence_grid_06.cpp.html
title: tests/sequence_grid_06.cpp
---
