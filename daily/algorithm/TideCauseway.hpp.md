---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch08.cpp
    title: tests/sequence_transport/batch08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TideCauseway.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TideCauseway.hpp
  bundledCode: "#line 2 \"daily/algorithm/TideCauseway.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TideCauseway.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TideCauseway.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/TideCauseway.hpp\"\
    \nnamespace eez::daily {\n// Tide phase goes -k,-k+1,...,k-1, then wraps. Height\
    \ is the absolute signed phase.\ninline bool tide_causeway(std::span<const int>\
    \ depth, int k, int limit) {\n    using namespace transport_detail;\n    check(k\
    \ >= 0 && limit >= 0);\n    std::int64_t phase = -std::int64_t(k);\n    bool possible\
    \ = true;\n    for (int d : depth) {\n        check(d >= 0);\n        std::int64_t\
    \ room = std::int64_t(limit) - d;\n        if (room < 0)\n            possible\
    \ = false;\n        else if (room >= k)\n            phase = -std::int64_t(k);\n\
    \        else {\n            phase = std::max(-room, phase + 1);\n           \
    \ if (phase > room)\n                possible = false;\n        }\n    }\n   \
    \ return possible;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TideCauseway.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TideCauseway.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\nnamespace eez::daily {\n// Tide phase goes\
    \ -k,-k+1,...,k-1, then wraps. Height is the absolute signed phase.\ninline bool\
    \ tide_causeway(std::span<const int> depth, int k, int limit) {\n    using namespace\
    \ transport_detail;\n    check(k >= 0 && limit >= 0);\n    std::int64_t phase\
    \ = -std::int64_t(k);\n    bool possible = true;\n    for (int d : depth) {\n\
    \        check(d >= 0);\n        std::int64_t room = std::int64_t(limit) - d;\n\
    \        if (room < 0)\n            possible = false;\n        else if (room >=\
    \ k)\n            phase = -std::int64_t(k);\n        else {\n            phase\
    \ = std::max(-room, phase + 1);\n            if (phase > room)\n             \
    \   possible = false;\n        }\n    }\n    return possible;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TideCauseway.hpp
  requiredBy:
  - tests/sequence_transport/batch08.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TideCauseway.hpp
layout: document
title: "\u4E09\u89D2\u6CE2\u306E\u6642\u9593\u4F9D\u5B58\u5236\u7D04\u4ED8\u304D\u4E00\
  \u6B21\u5143\u9077\u79FB\u306E\u5230\u9054\u6027"
---

## 問題

地点ごとの基礎水深・三角波の潮位・許容水深が与えられる。毎秒待機または1地点進んで対岸まで安全に渡れるか求める。

## API

`tide_causeway(depth,k,limit)` は到達可否を返す。

岸は常時安全。水深と潮位振幅 k は非負で、出発前に任意に待てる。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(1)$。

## なぜ正しいか

常時安全な地点で位相を選び直せる。隣の危険地点での最早到着位相は前の位相の次と、その地点が干出する位相の遅い方。そこが再冠水後なら通れない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TideCauseway.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(tide_causeway(std::vector<int>{3,3},2,4));
}
~~~
{% endraw %}
