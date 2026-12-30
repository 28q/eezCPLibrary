---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_08.cpp
    title: tests/sequence_grid_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ObstacleBishopRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ObstacleBishopRoute.hpp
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
    \ daily/algorithm/detail/grid_operation_base.inc: line 2: #pragma once found in\
    \ a non-first line\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ObstacleBishopRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ObstacleBishopRoute.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include \"detail/board_maze_cells.inc\"\
    \n\nnamespace eez::daily::board {\nstruct BishopRoute {\n    int moves;\n    std::uint32_t\
    \ ways;\n    std::vector<Cell> stops;\n};\ninline std::optional<BishopRoute> obstacle_bishop_route(const\
    \ Bits &g, Cell a, Cell b,\n                                                 \
    \       std::uint32_t mod = 1000000007) {\n    detail::MazeCells board(g);\n \
    \   int st = board.open(a), ed = board.open(b), n = static_cast<int>(board.cells.size());\n\
    \    if (!mod)\n        throw std::invalid_argument(\"positive modulus required\"\
    );\n    std::vector<std::array<int, 2>> id(n);\n    std::vector<std::vector<int>>\
    \ seg[2];\n    for (int u = 0; u < n; ++u) {\n        auto [r, c] = board.cells[u];\n\
    \        for (int d = 0; d < 2; ++d) {\n            int y = c + (d ? 1 : -1),\n\
    \                prev = r > 0 && y >= 0 && y < board.w ? board.index[(r - 1) *\
    \ board.w + y] : -1;\n            if (prev == -1) {\n                id[u][d]\
    \ = static_cast<int>(seg[d].size());\n                seg[d].emplace_back();\n\
    \            } else\n                id[u][d] = id[prev][d];\n            seg[d][id[u][d]].push_back(u);\n\
    \        }\n    }\n    std::vector<int> dist(n, -1), parent(n, -1), q{st}, slevel[2];\n\
    \    std::vector<std::uint32_t> ways(n), sw[2];\n    for (int d = 0; d < 2; ++d)\
    \ {\n        slevel[d].assign(seg[d].size(), -1);\n        sw[d].resize(seg[d].size());\n\
    \    }\n    dist[st] = 0;\n    ways[st] = 1 % mod;\n    for (std::size_t at =\
    \ 0; at < q.size();) {\n        auto e = q.size();\n        std::vector<std::pair<int,\
    \ int>> live;\n        for (auto k = at; k < e; ++k) {\n            int u = q[k];\n\
    \            for (int d = 0; d < 2; ++d) {\n                int x = id[u][d];\n\
    \                if (slevel[d][x] < 0) {\n                    slevel[d][x] = dist[u];\n\
    \                    live.emplace_back(d, x);\n                }\n           \
    \     if (slevel[d][x] == dist[u])\n                    sw[d][x] = (std::uint64_t(sw[d][x])\
    \ + ways[u]) % mod;\n            }\n        }\n        for (auto [d, x] : live)\
    \ {\n            int rep = -1;\n            for (int v : seg[d][x])\n        \
    \        if (dist[v] == slevel[d][x]) {\n                    rep = v;\n      \
    \              break;\n                }\n            for (int v : seg[d][x])\
    \ {\n                if (dist[v] < 0) {\n                    dist[v] = slevel[d][x]\
    \ + 1;\n                    parent[v] = rep;\n                    q.push_back(v);\n\
    \                }\n                if (dist[v] == slevel[d][x] + 1)\n       \
    \             ways[v] = (std::uint64_t(ways[v]) + sw[d][x]) % mod;\n         \
    \   }\n        }\n        at = e;\n    }\n    if (dist[ed] < 0)\n        return\
    \ std::nullopt;\n    BishopRoute result{dist[ed], ways[ed], {}};\n    for (int\
    \ x = ed; x >= 0; x = parent[x])\n        result.stops.push_back(board.cells[x]);\n\
    \    std::reverse(result.stops.begin(), result.stops.end());\n    return result;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ObstacleBishopRoute.hpp
  requiredBy:
  - tests/sequence_grid_08.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ObstacleBishopRoute.hpp
layout: document
title: "\u969C\u5BB3\u7269\u4ED8\u304D\u683C\u5B50\u306E\u5BFE\u89D2\u76F4\u9032\u6700\
  \u77ED\u56DE\u6570\u3068\u6700\u77ED\u7740\u5730\u70B9\u5217\u6570"
---

斜め四方向に壁の直前までの任意の正の距離だけ滑れる。二点の間の最少移動回数と、最短の着地点列の個数を求める。

## API

`obstacle_bishop_route(board,start,goal,mod=1000000007)`（名前空間 `eez::daily::board`）

`#` が壁、`.` が床。始点・終点は床。`nullopt` は到達不能。`moves`, `ways`（正の法における剰余）, `stops`（両端を含む一例）を持つ。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ObstacleBishopRoute.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=obstacle_bishop_route({"...","...","..."},{0,0},{0,2}); assert(r && r->moves==2 && r->ways==1);
}
~~~
{% endraw %}

## 判定の根拠

斜めの連続床列ごとに最初に触れるBFS層の全通り数を集計し、次層へ一度だけ配る。二点を含む対角線は高々一本で二重計数しない。同じ対角線内で二回続けて移動する経路は最短ではない。

## 計算量と契約

前処理・探索・領域は $O(HW)$。数え上げの法が1でも経路復元は可能。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
