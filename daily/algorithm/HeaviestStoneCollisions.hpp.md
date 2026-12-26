---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_01.cpp
    title: tests/multiset_expansion_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HeaviestStoneCollisions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HeaviestStoneCollisions.hpp
  bundledCode: "#line 2 \"daily/algorithm/HeaviestStoneCollisions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/HeaviestStoneCollisions.hpp.html\n\
    #include <cstdint>\n#include <queue>\n#include <span>\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t heaviest_collision_remainder(std::span<const std::uint32_t>\
    \ stones){\n    std::priority_queue<std::uint32_t> q(stones.begin(),stones.end());\n\
    \    while(q.size()>1){\n        auto h=q.top(); q.pop(); auto l=q.top(); q.pop();\n\
    \        if(h!=l) q.push(h-l);\n    }\n    return q.empty()?0:q.top();\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HeaviestStoneCollisions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HeaviestStoneCollisions.hpp.html\n\
    #include <cstdint>\n#include <queue>\n#include <span>\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t heaviest_collision_remainder(std::span<const std::uint32_t>\
    \ stones){\n    std::priority_queue<std::uint32_t> q(stones.begin(),stones.end());\n\
    \    while(q.size()>1){\n        auto h=q.top(); q.pop(); auto l=q.top(); q.pop();\n\
    \        if(h!=l) q.push(h-l);\n    }\n    return q.empty()?0:q.top();\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/HeaviestStoneCollisions.hpp
  requiredBy:
  - tests/multiset_expansion_01.cpp
  timestamp: '2026-12-27 02:01:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HeaviestStoneCollisions.hpp
layout: document
title: "\u6BCE\u56DE\u3044\u3061\u3070\u3093\u91CD\u3044\u4E8C\u77F3\u3092\u885D\u7A81\
  \u3055\u305B\u308B"
---

石の重さの多重集合に対し、毎回最も重い二石を取り除く。差が正ならその重さの石を戻す。 最後に残る重さ（なければ 0）を求める。

## API

`heaviest_collision_remainder(stones)` は非負32ビットの重さを返す。空・全消滅なら 0。任意の組を選んで最小化する `LastStoneDiscrepancy.hpp` とは異なる。

~~~cpp
#include "daily/algorithm/HeaviestStoneCollisions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,7,4,1,8,1};
    assert(heaviest_collision_remainder(a)==1);
}
~~~

## 正当性と計算量

最大ヒープから二度取り出した重さは、規則の選ぶ二石と等しい。同じ重さの石の選び方は多重集合の更新結果を変えない。差のみを戻して同じ操作を繰り返す。

石数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
