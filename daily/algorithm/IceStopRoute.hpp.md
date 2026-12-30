---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_04.cpp
    title: tests/sequence_grid_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IceStopRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IceStopRoute.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IceStopRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IceStopRoute.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include \"detail/board_maze_cells.inc\"\
    \n#include <tuple>\nnamespace eez::daily::board {\nstruct IceRoute {\n    std::int64_t\
    \ distance;\n    std::string commands;\n};\n// A direction moves until the last\
    \ free cell before a wall; target must be a stop.\ninline std::optional<IceRoute>\
    \ ice_stop_route(const Bits &field, Cell start, Cell goal) {\n    detail::MazeCells\
    \ g(field);\n    int s = g.open(start), t = g.open(goal);\n    auto stop = g.to;\n\
    \    for (int i = 0; i < g.h; ++i)\n        for (int j = 0; j < g.w;) {\n    \
    \        if (field[i][j] == '#') {\n                ++j;\n                continue;\n\
    \            }\n            int l = j;\n            while (j < g.w && field[i][j]\
    \ == '.')\n                ++j;\n            for (int c = l; c < j; ++c) {\n \
    \               int x = g.index[i * g.w + c];\n                stop[x][3] = g.index[i\
    \ * g.w + l];\n                stop[x][1] = g.index[i * g.w + j - 1];\n      \
    \      }\n        }\n    for (int j = 0; j < g.w; ++j)\n        for (int i = 0;\
    \ i < g.h;) {\n            if (field[i][j] == '#') {\n                ++i;\n \
    \               continue;\n            }\n            int t_ = i;\n          \
    \  while (i < g.h && field[i][j] == '.')\n                ++i;\n            for\
    \ (int r = t_; r < i; ++r) {\n                int x = g.index[r * g.w + j];\n\
    \                stop[x][0] = g.index[t_ * g.w + j];\n                stop[x][2]\
    \ = g.index[(i - 1) * g.w + j];\n            }\n        }\n    using D = std::pair<std::int64_t,\
    \ int>;\n    using Item = std::pair<D, int>;\n    const D inf{INT64_MAX, INT32_MAX};\n\
    \    std::vector<D> dist(g.cells.size(), inf);\n    std::vector<std::pair<int,\
    \ int>> par(g.cells.size(), {-1, -1});\n    std::priority_queue<Item, std::vector<Item>,\
    \ std::greater<Item>> q;\n    dist[s] = {0, 0};\n    q.emplace(dist[s], s);\n\
    \    while (!q.empty()) {\n        auto [v, x] = q.top();\n        q.pop();\n\
    \        if (v != dist[x])\n            continue;\n        if (x == t)\n     \
    \       break;\n        for (int d = 0; d < 4; ++d) {\n            int y = stop[x][d];\n\
    \            if (y == x)\n                continue;\n            auto a = g.cells[x],\
    \ b = g.cells[y];\n            D n{v.first + std::abs(a.r - b.r) + std::abs(a.c\
    \ - b.c), v.second + 1};\n            if (n < dist[y]) {\n                dist[y]\
    \ = n;\n                par[y] = {x, d};\n                q.emplace(n, y);\n \
    \           }\n        }\n    }\n    if (dist[t] == inf)\n        return {};\n\
    \    std::string seq;\n    for (int x = t; x != s; x = par[x].first)\n       \
    \ seq.push_back(\"URDL\"[par[x].second]);\n    std::reverse(seq.begin(), seq.end());\n\
    \    return IceRoute{dist[t].first, std::move(seq)};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IceStopRoute.hpp
  requiredBy:
  - tests/sequence_grid_04.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IceStopRoute.hpp
layout: document
title: "\u58C1\u30FB\u76E4\u7AEF\u3067\u505C\u6B62\u3059\u308B\u76F4\u9032\u79FB\u52D5\
  \u306E\u6700\u77ED\u683C\u5B50\u8DEF"
---

壁付きの格子で、一方向を選ぶと次の壁または盤端の直前まで滑る。始点から終点にちょうど停止する経路のうち、移動セル数が最小のものを求める。

## API

`ice_stop_route(field,start,goal)`（名前空間 `eez::daily::board`）

床は `.`、壁は `#`。`optional<IceRoute>` の `distance,commands`。移動距離が同じなら指示回数も最小。途中で目標を通過するだけでは不可。到達不能は `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IceStopRoute.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=ice_stop_route({"...."},{0,0},{0,3});
    assert(p && p->distance==3 && p->commands=="R");
}
~~~
{% endraw %}

## 判定の根拠

各床について、その横・縦の連続した床区間の端点を先に求める。一回の移動先はそのうち一つで、費用は端点までの距離と指示一回の組。辞書順コストで Dijkstra を行えば要求の二段階の最適性が得られる。

## 計算量と契約

床数 $F\ge2$ として時間 $O(HW+F\log F)$、空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
