---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/Lowlink.hpp
    title: "\u6A4B\u30FB\u95A2\u7BC0\u70B9\u30FB\u4E8C\u8FBA\u9023\u7D50\u6210\u5206"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_06.cpp
    title: tests/sequence_grid_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IslandDisconnectPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IslandDisconnectPlan.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IslandDisconnectPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IslandDisconnectPlan.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include \"../graph/Lowlink.hpp\"\
    \nnamespace eez::daily::board {\n// Delete fewest land cells to make the number\
    \ of four-connected islands different from one.\ninline std::vector<Cell> island_disconnect_plan(const\
    \ Bits &p) {\n    auto [h, w] = detail::bits(p);\n    std::vector<int> id(h *\
    \ w, -1);\n    std::vector<Cell> cell;\n    for (int i = 0; i < h; ++i)\n    \
    \    for (int j = 0; j < w; ++j)\n            if (p[i][j] == '1') {\n        \
    \        id[i * w + j] = static_cast<int>(cell.size());\n                cell.push_back({i,\
    \ j});\n            }\n    if (cell.empty())\n        return {};\n    std::vector<std::pair<int,\
    \ int>> edges;\n    std::vector<std::vector<int>> nb(cell.size());\n    for (int\
    \ i = 0; i < static_cast<int>(cell.size()); ++i) {\n        auto x = cell[i];\n\
    \        for (int d : {1, 2}) {\n            int r = x.r + detail::dr[d], c =\
    \ x.c + detail::dc[d];\n            if (r >= h || c >= w || id[r * w + c] < 0)\n\
    \                continue;\n            int j = id[r * w + c];\n            edges.emplace_back(i,\
    \ j);\n            nb[i].push_back(j);\n            nb[j].push_back(i);\n    \
    \    }\n    }\n    std::vector<int> q{0};\n    std::vector<bool> seen(cell.size());\n\
    \    seen[0] = true;\n    for (std::size_t i = 0; i < q.size(); ++i)\n       \
    \ for (int y : nb[q[i]])\n            if (!seen[y]) {\n                seen[y]\
    \ = true;\n                q.push_back(y);\n            }\n    if (q.size() !=\
    \ cell.size())\n        return {};\n    if (cell.size() <= 2)\n        return\
    \ cell;\n    eez::daily::Lowlink low(static_cast<int>(cell.size()), edges);\n\
    \    for (int i = 0; i < static_cast<int>(cell.size()); ++i)\n        if (low.articulation[i])\n\
    \            return {cell[i]};\n    std::vector<Cell> out;\n    for (int x : nb[0])\n\
    \        out.push_back(cell[x]);\n    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/graph/Lowlink.hpp
  isVerificationFile: false
  path: daily/algorithm/IslandDisconnectPlan.hpp
  requiredBy:
  - tests/sequence_grid_06.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IslandDisconnectPlan.hpp
layout: document
title: "\u4E8C\u5024\u30BB\u30EB\u96C6\u5408\u306E\u56DB\u9023\u7D50\u6210\u5206\u6570\
  \u30921\u4EE5\u5916\u306B\u3059\u308B\u6700\u5C11\u9802\u70B9\u524A\u9664"
---

四近傍の二値盤面に対し、陸を一セルずつ海に変え、島の数を一以外（零を含む）にする最少の削除集合を求める。

## API

`island_disconnect_plan(p)`（名前空間 `eez::daily::board`）

空なら既に島数が一ではない。返るセル数は $0,1,2$ のいずれか。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IslandDisconnectPlan.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=island_disconnect_plan({"111"});
    assert(p.size()==1 && p[0].c==1);
}
~~~
{% endraw %}

## 判定の根拠

島が一個なら、陸が一・二セルの場合を除き、一手で分離できることは格子グラフに関節点があることと同値。関節点のない三セル以上の連結グラフでは、走査順最初の陸セルは上・左が空なので次数高々二。その隣接セルを消すと元のセルが孤立し、別の陸も残る（三セルの連結格子には必ず関節点がある）。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
