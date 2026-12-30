---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_10.cpp
    title: tests/sequence_grid_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PursuitBoundaryEscape.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PursuitBoundaryEscape.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PursuitBoundaryEscape.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PursuitBoundaryEscape.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include \"detail/board_maze_cells.inc\"\
    \nnamespace eez::daily::board {\ninline std::optional<std::string> pursuit_boundary_escape(const\
    \ Bits &terrain, Cell runner,\n                                              \
    \            const std::vector<Cell> &pursuers) {\n    detail::MazeCells b(terrain);\n\
    \    int st = b.open(runner), n = b.cells.size();\n    std::vector<int> arrival(n,\
    \ std::numeric_limits<int>::max()), q, dist(n, -1), par(n, -1);\n    for (auto\
    \ p : pursuers) {\n        int u = b.open(p);\n        if (arrival[u]) {\n   \
    \         arrival[u] = 0;\n            q.push_back(u);\n        }\n    }\n   \
    \ for (size_t k = 0; k < q.size(); ++k) {\n        int u = q[k];\n        for\
    \ (int v : b.to[u])\n            if (v >= 0 && arrival[v] == std::numeric_limits<int>::max())\
    \ {\n                arrival[v] = arrival[u] + 1;\n                q.push_back(v);\n\
    \            }\n    }\n    if (arrival[st] == 0)\n        return std::nullopt;\n\
    \    q = {st};\n    dist[st] = 0;\n    std::vector<char> ch(n);\n    for (size_t\
    \ k = 0; k < q.size(); ++k) {\n        int u = q[k];\n        auto [r, c] = b.cells[u];\n\
    \        if (r == 0 || c == 0 || r == b.h - 1 || c == b.w - 1) {\n           \
    \ std::string z;\n            for (; par[u] >= 0; u = par[u])\n              \
    \  z += ch[u];\n            std::reverse(z.begin(), z.end());\n            return\
    \ z;\n        }\n        for (int d = 0; d < 4; ++d) {\n            int v = b.to[u][d];\n\
    \            if (v >= 0 && dist[v] < 0 && dist[u] + 1 < arrival[v]) {\n      \
    \          dist[v] = dist[u] + 1;\n                par[v] = u;\n             \
    \   ch[v] = \"URDL\"[d];\n                q.push_back(v);\n            }\n   \
    \     }\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PursuitBoundaryEscape.hpp
  requiredBy:
  - tests/sequence_grid_10.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PursuitBoundaryEscape.hpp
layout: document
title: "\u8907\u6570\u59CB\u70B9\u306E\u6700\u65E9\u5230\u9054\u6642\u523B\u3092\u53B3\
  \u5BC6\u306B\u4E0B\u56DE\u308B\u5883\u754C\u3078\u306E\u6700\u77ED\u8DEF"
---

壁付きの盤で主人公と複数の追手が同時に毎手一歩ずつ動く。追手が待つ場合も含め、同じ時刻に同じマスを使わずに境界に達する最短経路を求める。

## API

`pursuit_boundary_escape(terrain,runner,pursuers)`（名前空間 `eez::daily::board`）

`#` は壁、`.` は床。全初期位置は床。境界到着で終了し外へ出る一手は数えない。開始時の重なりも不可能。返値は `URDL` の移動列または `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PursuitBoundaryEscape.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=pursuit_boundary_escape({"...","...","..."},{1,1},{{0,0}}); assert(p && p->size()==1);
}
~~~
{% endraw %}

## 判定の根拠

追手の多点BFSで各マスを使用できなくなる最初の時刻を得る。主人公の到着時刻がそれより厳密に早い遷移だけを探索する。到着が早いほど将来使える辺は減らない。

## 計算量と契約

追手の数を $M$ として時間 $O(HW+M)$、追加領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
