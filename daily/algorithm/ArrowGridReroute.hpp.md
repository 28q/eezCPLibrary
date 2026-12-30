---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_05.cpp
    title: tests/sequence_grid_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ArrowGridReroute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ArrowGridReroute.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ArrowGridReroute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ArrowGridReroute.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ ArrowChange {\n    Cell cell;\n    char direction;\n};\nstruct ArrowPlan {\n\
    \    std::vector<Cell> path;\n    std::vector<ArrowChange> changes;\n};\n// Assign\
    \ a different arrow on selected floor cells once. Following the final arrows must\
    \ reach the target.\ninline std::optional<ArrowPlan> arrow_grid_reroute(const\
    \ Bits &field, Cell start, Cell goal) {\n    auto [h, w] = detail::shape(field);\n\
    \    for (auto const &row : field)\n        for (auto ch : row)\n            if\
    \ (ch != '#' && ch != 'U' && ch != 'R' && ch != 'D' && ch != 'L')\n          \
    \      throw std::invalid_argument(\"invalid floor arrow\");\n    auto ok = [&](Cell\
    \ p) { return p.r >= 0 && p.r < h && p.c >= 0 && p.c < w && field[p.r][p.c] !=\
    \ '#'; };\n    if (!ok(start) || !ok(goal))\n        throw std::invalid_argument(\"\
    invalid arrow endpoints\");\n    auto id = [&](Cell p) { return p.r * w + p.c;\
    \ };\n    using D = std::pair<int, int>;\n    using Q = std::pair<D, int>;\n \
    \   D inf{INT32_MAX, INT32_MAX};\n    std::vector<D> dist(h * w, inf);\n    std::vector<int>\
    \ par(h * w, -1);\n    std::priority_queue<Q, std::vector<Q>, std::greater<Q>>\
    \ q;\n    dist[id(start)] = {0, 0};\n    q.emplace(dist[id(start)], id(start));\n\
    \    while (!q.empty()) {\n        auto [cost, k] = q.top();\n        q.pop();\n\
    \        if (cost != dist[k])\n            continue;\n        if (k == id(goal))\n\
    \            break;\n        Cell x{k / w, k % w};\n        for (int d = 0; d\
    \ < 4; ++d) {\n            Cell y{x.r + detail::dr[d], x.c + detail::dc[d]};\n\
    \            if (!ok(y))\n                continue;\n            D v{cost.first\
    \ + (field[x.r][x.c] != \"URDL\"[d]), cost.second + 1};\n            if (v < dist[id(y)])\
    \ {\n                dist[id(y)] = v;\n                par[id(y)] = d;\n     \
    \           q.emplace(v, id(y));\n            }\n        }\n    }\n    if (dist[id(goal)]\
    \ == inf)\n        return {};\n    ArrowPlan out;\n    for (Cell y = goal;;) {\n\
    \        out.path.push_back(y);\n        if (y == start)\n            break;\n\
    \        int d = par[id(y)];\n        y.r -= detail::dr[d];\n        y.c -= detail::dc[d];\n\
    \        if (field[y.r][y.c] != \"URDL\"[d])\n            out.changes.push_back({y,\
    \ \"URDL\"[d]});\n    }\n    std::reverse(out.path.begin(), out.path.end());\n\
    \    std::reverse(out.changes.begin(), out.changes.end());\n    return out;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ArrowGridReroute.hpp
  requiredBy:
  - tests/sequence_grid_05.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ArrowGridReroute.hpp
layout: document
title: "\u683C\u5B50\u306E\u6A5F\u80FD\u30B0\u30E9\u30D5\u3067\u6307\u5B9A\u7D42\u70B9\
  \u3078\u5230\u9054\u3055\u305B\u308B\u6700\u5C11\u65B9\u5411\u5909\u66F4"
---

上下左右の矢印と壁からなる格子に対し、いくつかのセルの矢印を一度ずつ書き換え、始点から矢印に従うと終点に着くようにする。最小の変更数を求める。

## API

`arrow_grid_reroute(field,start,goal)`（名前空間 `eez::daily::board`）

`optional<ArrowPlan>`。`path` は通るセル、`changes` は `{cell,direction}`。変更数を最小化し、同数なら経路長も最小化。壁は `#`、矢印は `URDL`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ArrowGridReroute.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=arrow_grid_reroute({"LLL"},{0,0},{0,2});
    assert(p && p->changes.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

固定変更で成功する経路は終点までループしない。一つのセルから出る辺は一回だけ使うので、元の矢印に沿う辺に費用零、それ以外の辺に一を置いた最短単純路と同値。変更数と移動数を辞書順に最小化し、違う向きを使ったセルだけを書き換える。

## 計算量と契約

セル数 $N=HW\ge2$ で時間 $O(N\log N)$、空間 $O(N)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
