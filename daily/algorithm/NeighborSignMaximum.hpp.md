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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSignMaximum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborSignMaximum.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborSignMaximum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSignMaximum.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ SignPair {\n    Cell first, second;\n};\nstruct NeighborSignPlan {\n    std::int64_t\
    \ sum;\n    std::vector<SignPair> steps;\n};\ninline NeighborSignPlan neighbor_sign_maximum(const\
    \ Matrix &g) {\n    auto [h, w] = detail::shape(g);\n    if (!h || !w)\n     \
    \   return {0, {}};\n    int parity = 0, least = 0;\n    std::int64_t total =\
    \ 0, minimum = std::numeric_limits<std::int64_t>::max();\n    std::vector<char>\
    \ need(h * w);\n    for (int i = 0; i < h; ++i)\n        for (int j = 0; j < w;\
    \ ++j) {\n            std::int64_t x = g[i][j], m = x < 0 ? -x : x;\n        \
    \    total += m;\n            int v = i * w + j;\n            need[v] = x < 0;\n\
    \            parity ^= need[v];\n            if (m < minimum) {\n            \
    \    minimum = m;\n                least = v;\n            }\n        }\n    if\
    \ (parity) {\n        need[least] ^= 1;\n        total -= 2 * minimum;\n    }\n\
    \    NeighborSignPlan z{total, {}};\n    for (int v = h * w - 1; v; --v)\n   \
    \     if (need[v]) {\n            int u = v % w ? v - 1 : v - w;\n           \
    \ z.steps.push_back({{v / w, v % w}, {u / w, u % w}});\n            need[u] ^=\
    \ 1;\n        }\n    return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NeighborSignMaximum.hpp
  requiredBy:
  - tests/sequence_grid_10.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NeighborSignMaximum.hpp
layout: document
title: "\u96A3\u308A\u5408\u3046\u4E8C\u6570\u306E\u7B26\u53F7\u53CD\u8EE2\u3067\u76E4\
  \u9762\u548C\u3092\u6700\u5927\u5316"
---

整数盤で、辺を共有する二マスの符号を同時に反転できる。達成可能な最大の盤面和と、それを実現する操作列を求める。

## API

`neighbor_sign_maximum(P)`（名前空間 `eez::daily::board`）

入力は `int32_t`。`sum` は符号付き64ビット、`steps` は反転する隣接対。値が0のマスも操作可能。手数ではなく和を最適化する。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NeighborSignMaximum.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=neighbor_sign_maximum({{-8,0},{1,2}}); assert(p.sum==11);
}
~~~
{% endraw %}

## 判定の根拠

符号変更の偶奇は偶数である必要がある。負数が奇数なら絶対値最小のマス一つだけ例外にすれば上界を達成し、0なら損失はない。全域木の葉側から必要な偶奇を親へ渡すと各辺一回以内で実現できる。

## 計算量と契約

時間・領域 $O(HW+H)$。`INT32_MIN` も64ビットに拡張してから絶対値を取る。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
