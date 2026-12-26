---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_13.cpp
    title: tests/sequence_grid2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_13_samples.cpp
    title: tests/sequence_grid2_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RookStoneCut.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RookStoneCut.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RookStoneCut.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RookStoneCut.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RookStoneCut.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include \"../graph/MaxFlow.hpp\"\
    \nnamespace eez::daily::board {\ninline std::optional<std::vector<Cell>> rook_stone_cut(const\
    \ Bits &g) {\n  auto [h, w] = detail::shape(g);\n  if (std::int64_t(h) + w > std::numeric_limits<int>::max()\
    \ - 3) {\n    throw std::length_error(\"flow index\");\n  }\n  Cell s{-1, -1},\
    \ t = s;\n  std::vector<Cell> cells;\n  for (int r = 0; r < h; ++r) {\n    for\
    \ (int c = 0; c < w; ++c) {\n      char v = g[r][c];\n      if (v == 'o') {\n\
    \        cells.push_back({r, c});\n      } else if (v == 'S' || v == 'T') {\n\
    \        Cell &p = v == 'S' ? s : t;\n        if (p.r != -1) {\n          throw\
    \ std::invalid_argument(\"repeated marker\");\n        }\n        p = {r, c};\n\
    \      } else if (v != '.') {\n        throw std::invalid_argument(\"cell\");\n\
    \      }\n    }\n  }\n  if (s.r < 0 || t.r < 0) {\n    throw std::invalid_argument(\"\
    missing marker\");\n  }\n  if (s.r == t.r || s.c == t.c) {\n    return std::nullopt;\n\
    \  }\n  int source = h + w, sink = source + 1;\n  eez::daily::MaxFlow f(sink +\
    \ 1);\n  long long inf = static_cast<long long>(cells.size()) + 1;\n  for (auto\
    \ p : cells) {\n    f.add_edge(p.r, h + p.c, 1);\n    f.add_edge(h + p.c, p.r,\
    \ 1);\n  }\n  f.add_edge(source, s.r, inf);\n  f.add_edge(source, h + s.c, inf);\n\
    \  f.add_edge(t.r, sink, inf);\n  f.add_edge(h + t.c, sink, inf);\n  f.flow(source,\
    \ sink);\n  auto side = f.min_cut(source);\n  std::vector<Cell> result;\n  for\
    \ (auto p : cells) {\n    if (side[p.r] != side[h + p.c]) {\n      result.push_back(p);\n\
    \    }\n  }\n  return result;\n}\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: daily/algorithm/RookStoneCut.hpp
  requiredBy:
  - tests/sequence_grid2_13_samples.cpp
  - tests/sequence_grid2_13.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RookStoneCut.hpp
layout: document
title: "\u540C\u884C\u30FB\u540C\u5217\u3078\u8DF3\u3079\u308B\u8DB3\u5834\u304B\u3089\
  \u6700\u5C11\u4F55\u500B\u3092\u5916\u305B\u3070\u4E8C\u5730\u70B9\u3092\u5206\u96E2\
  \u3067\u304D\u308B\u304B"
---

S,T と普通の足場、空白からなる盤を与える。同行または同列にある足場へ距離を問わず跳べる。S,T 以外から取り除く足場の最少個数と具体的な取り除き方を求める。

## API

`rook_stone_cut(g)`。S,T は各1個、o=普通の足場、.=空。最初から非連結なら空リストに成功する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RookStoneCut.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto c=rook_stone_cut({"So",".T"});
    assert(c && (*c==std::vector<Cell>{{0,1}}));
}
~~~
{% endraw %}

## 正当性

行と列を頂点とし、足場のある交点が行頂点と列頂点をつなぐ辺だと捉える。普通の足場を外すことが容量1の無向辺を切ることに等しい。S の2頂点を始点に、T の2頂点を終点に連結して最小カットを取り、その両側にまたがる足場を返す。

## 計算量・制約

$V=H+W$、普通の足場数 $P$ として時間 $O(HW+V^2(P+1))$、領域 $O(HW+V+P)$（Dinic の一般上界）。
