---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_32.cpp
    title: tests/sequence_grid2_32.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_32_samples.cpp
    title: tests/sequence_grid2_32_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DynamicCornerSquareMultiset.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DynamicCornerSquareMultiset.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DynamicCornerSquareMultiset.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DynamicCornerSquareMultiset.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DynamicCornerSquareMultiset.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nclass DynamicCornerSquareMultiset {\n  std::map<int, std::map<int, int>>\
    \ rows;\n  int total = 0;\n\npublic:\n  void add(Cell p) {\n    if (total >= 1000000)\
    \ {\n      throw std::length_error(\"point inventory\");\n    }\n    ++rows[p.r][p.c];\n\
    \    ++total;\n  }\n  bool erase(Cell p) {\n    auto r = rows.find(p.r);\n   \
    \ if (r == rows.end()) {\n      return false;\n    }\n    auto c = r->second.find(p.c);\n\
    \    if (c == r->second.end()) {\n      return false;\n    }\n    if (--c->second\
    \ == 0) {\n      r->second.erase(c);\n    }\n    if (r->second.empty()) {\n  \
    \    rows.erase(r);\n    }\n    --total;\n    return true;\n  }\n  std::int64_t\
    \ count(Cell p) const {\n    auto it = rows.find(p.r);\n    if (it == rows.end())\
    \ {\n      return 0;\n    }\n    std::int64_t ans = 0;\n    for (auto [x, m] :\
    \ it->second) {\n      std::int64_t dx = std::int64_t(x) - p.c;\n      if (dx\
    \ == 0) {\n        continue;\n      }\n      for (auto y : {std::int64_t(p.r)\
    \ + dx, std::int64_t(p.r) - dx}) {\n        if (y < INT32_MIN || y > INT32_MAX)\
    \ {\n          continue;\n        }\n        auto r = rows.find(int(y));\n   \
    \     if (r == rows.end()) {\n          continue;\n        }\n        auto a =\
    \ r->second.find(x), b = r->second.find(p.c);\n        if (a != r->second.end()\
    \ && b != r->second.end()) {\n          ans += std::int64_t(m) * a->second * b->second;\n\
    \        }\n      }\n    }\n    return ans;\n  }\n};\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DynamicCornerSquareMultiset.hpp
  requiredBy:
  - tests/sequence_grid2_32.cpp
  - tests/sequence_grid2_32_samples.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DynamicCornerSquareMultiset.hpp
layout: document
title: "\u70B9\u306E\u8FFD\u52A0\u30FB\u524A\u9664\u3092\u631F\u307F\u3001\u6307\u5B9A\
  \u9802\u70B9\u3092\u6301\u3064\u8EF8\u5E73\u884C\u6B63\u65B9\u5F62\u306E\u9078\u3073\
  \u65B9\u3092\u6570\u3048\u308B"
---

格子点の多重集合を更新しながら、指定の点を一角とし、残る三角を登録点から一個ずつ選んで正の辺長の軸平行正方形を作る総数を問い合わせる。指定点は集合外でもよい。

## API

`DynamicCornerSquareMultiset` の `add(p)`, `erase(p)`（存在すれば1個消して true）, `count(p)`。登録点は同時に100万個以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DynamicCornerSquareMultiset.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    DynamicCornerSquareMultiset v; v.add({0,1}); v.add({1,0}); v.add({1,1}); assert(v.count({0,0})==1); assert(v.erase({1,0}) && v.count({0,0})==0);
}
~~~
{% endraw %}

## 正当性

指定頂点と同行の別の角を選ぶと、水平辺の長さで残る2点の列が決まり、行は上下の二択。それぞれ3頂点の登録個数の積を加える。各正方形は指定点に対する水平隣点をちょうど一つ持ち、重複計上されない。

## 計算量・制約

異なる登録点数 $N$、問合せ行の異なる列数 $D$ として更新 $O(\log N)$、問合せ $O((D+1)\log N)$、空間 $O(N)$。
