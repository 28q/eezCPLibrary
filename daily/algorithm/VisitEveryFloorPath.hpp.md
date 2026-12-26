---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_14.cpp
    title: tests/sequence_grid2_14.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_14_samples.cpp
    title: tests/sequence_grid2_14_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/VisitEveryFloorPath.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VisitEveryFloorPath.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/VisitEveryFloorPath.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/VisitEveryFloorPath.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VisitEveryFloorPath.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::uint64_t visit_every_floor_path(const Bits &g, Cell s, Cell t)\
    \ {\n  auto [h, w] = detail::shape(g);\n  std::vector<int> id(h * w, -1);\n  int\
    \ n = 0;\n  for (int i = 0; i < h * w; ++i) {\n    char c = g[i / w][i % w];\n\
    \    if (c == '.') {\n      id[i] = n++;\n      if (n > 20) {\n        throw std::invalid_argument(\"\
    at most 20 floor cells\");\n      }\n    } else if (c != '#') {\n      throw std::invalid_argument(\"\
    cell\");\n    }\n  }\n  auto valid = [&](Cell p) {\n    return p.r >= 0 && p.r\
    \ < h && p.c >= 0 && p.c < w && id[p.r * w + p.c] >= 0;\n  };\n  if (!valid(s)\
    \ || !valid(t)) {\n    throw std::invalid_argument(\"endpoints\");\n  }\n  std::vector<unsigned>\
    \ adj(n);\n  for (int v = 0; v < h * w; ++v) {\n    if (id[v] < 0) {\n      continue;\n\
    \    }\n    for (int d = 0; d < 4; ++d) {\n      Cell p{v / w + detail::dr[d],\
    \ v % w + detail::dc[d]};\n      if (valid(p)) {\n        adj[id[v]] |= 1u <<\
    \ id[p.r * w + p.c];\n      }\n    }\n  }\n  int source = id[s.r * w + s.c], goal\
    \ = id[t.r * w + t.c];\n  auto f = [&](auto &&self, int u, unsigned left) -> std::uint64_t\
    \ {\n    if (u == goal) {\n      return left == 0;\n    }\n    std::uint64_t count\
    \ = 0;\n    auto mask = adj[u] & left;\n    while (mask) {\n      unsigned b =\
    \ mask & -mask;\n      mask -= b;\n      count += self(self, std::countr_zero(b),\
    \ left ^ b);\n    }\n    return count;\n  };\n  return f(f, source, ((1u << n)\
    \ - 1) ^ (1u << source));\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/VisitEveryFloorPath.hpp
  requiredBy:
  - tests/sequence_grid2_14_samples.cpp
  - tests/sequence_grid2_14.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/VisitEveryFloorPath.hpp
layout: document
title: "\u969C\u5BB3\u306E\u306A\u3044\u5168\u30BB\u30EB\u3092\u4E00\u5EA6\u305A\u3064\
  \u901A\u3063\u3066\u7D42\u70B9\u306B\u7740\u304F\u6B69\u884C\u6570"
---

壁以外が20セル以下の盤で、指定開始点から指定終点へ4近傍移動する。全ての壁以外のセルをちょうど一度ずつ訪れる歩行の数を求める。

## API

`visit_every_floor_path(g,start,goal)`。.=空き、#=障害。終点で終わる使用可能セル1個の問題は1通り。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/VisitEveryFloorPath.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(visit_every_floor_path({"..",".."},{0,0},{1,0})==1);
}
~~~
{% endraw %}

## 正当性

使用済みセルをマスクにし、未訪問の隣への全ての遷移を調べる。終点は未訪問セルが残らない場合だけ成功する。連結していない未訪問領域を飛び越す手はなく、区別された経路の総数を返せばよい。

## 計算量・制約

$F\le20$ を空きセル数とし時間 $O(HW+3^F)$、領域 $O(HW+F)$。
