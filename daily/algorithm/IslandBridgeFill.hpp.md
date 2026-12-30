---
data:
  _extendedDependsOn: []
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IslandBridgeFill.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IslandBridgeFill.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IslandBridgeFill.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IslandBridgeFill.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\n//\
    \ Exactly two four-connected islands. Flip a minimum number of sea cells to connect\
    \ them.\ninline std::vector<Cell> island_bridge_fill(const Bits &p) {\n    auto\
    \ [h, w] = detail::bits(p);\n    std::vector<int> land(h * w, -1);\n    int groups\
    \ = 0;\n    std::vector<int> q;\n    auto nbr = [&](int x, auto f) {\n       \
    \ int i = x / w, j = x % w;\n        for (int d = 0; d < 4; ++d) {\n         \
    \   int r = i + detail::dr[d], c = j + detail::dc[d];\n            if (r >= 0\
    \ && c >= 0 && r < h && c < w)\n                f(r * w + c);\n        }\n   \
    \ };\n    for (int x = 0; x < h * w; ++x)\n        if (p[x / w][x % w] == '1'\
    \ && land[x] < 0) {\n            int g = groups++;\n            std::vector<int>\
    \ v{x};\n            land[x] = g;\n            for (std::size_t i = 0; i < v.size();\
    \ ++i)\n                nbr(v[i], [&](int y) {\n                    if (p[y /\
    \ w][y % w] == '1' && land[y] < 0) {\n                        land[y] = g;\n \
    \                       v.push_back(y);\n                    }\n             \
    \   });\n            if (!g)\n                q = std::move(v);\n        }\n \
    \   if (groups != 2)\n        throw std::invalid_argument(\"bridge requires exactly\
    \ two islands\");\n    std::vector<int> par(h * w, -1);\n    for (int x : q)\n\
    \        par[x] = x;\n    int end = -1;\n    for (std::size_t i = 0; i < q.size()\
    \ && end < 0; ++i) {\n        int x = q[i];\n        nbr(x, [&](int y) {\n   \
    \         if (land[y] == 1) {\n                end = x;\n                return;\n\
    \            }\n            if (par[y] < 0) {\n                par[y] = x;\n \
    \               q.push_back(y);\n            }\n        });\n    }\n    std::vector<Cell>\
    \ ans;\n    for (int v = end; land[v] != 0; v = par[v])\n        ans.push_back({v\
    \ / w, v % w});\n    std::reverse(ans.begin(), ans.end());\n    return ans;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IslandBridgeFill.hpp
  requiredBy:
  - tests/sequence_grid_06.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IslandBridgeFill.hpp
layout: document
title: "\u4E8C\u3064\u306E\u56DB\u9023\u7D50\u6210\u5206\u9593\u3092\u9023\u7D50\u3059\
  \u308B\u6700\u5C110\u21921\u5909\u66F4"
---

陸地がちょうど二つの四連結成分を作る二値盤面に対し、海をできるだけ少なく陸に変えて二島を連結にする。

## API

`island_bridge_fill(p)`（名前空間 `eez::daily::board`）

返り値は埋め立てる海セルの列。島数が二でなければ `invalid_argument`。陸は `1`、海は `0`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IslandBridgeFill.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=island_bridge_fill({"1001"});
    assert(p.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

まず島を識別し、一方の全陸セルを同時に始点として幅優先探索する。他方に初めて隣接したセルまでの親列が橋。ある埋立てで連結になるなら、必ず元の二島の間に埋立てセルのみを内部に持つ経路があるため、最短経路の海セル数より少なくはできない。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
