---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch02.cpp
    title: tests/sequence_transport/batch02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BatchDumpSiding.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BatchDumpSiding.hpp
  bundledCode: "#line 2 \"daily/algorithm/BatchDumpSiding.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BatchDumpSiding.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BatchDumpSiding.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\n// Load a consecutive nonempty\
    \ block then empty the entire LIFO siding, with no interleaving.\ninline std::optional<std::vector<int>>\
    \ batch_dump_siding(std::span<const int> p,std::span<const int> q){\n    if(p.size()!=q.size())return\
    \ std::nullopt;\n    const auto n=static_cast<std::size_t>(transport_detail::size(p.size()));const\
    \ auto inf=n+1;\n    std::vector<std::size_t> best(n+1,inf),link(n+1),match(n+1);best[0]=0;\n\
    \    for(std::size_t j=1;j<=n;++j){\n        for(std::size_t i=0;i<n;++i)\n  \
    \          match[i]=(p[i]==q[j-1])?1+match[i+1]:0;\n        for(std::size_t i=0;i<j;++i)if(match[i]>=j-i\
    \ && best[i]<best[j]-1){\n            best[j]=best[i]+1;link[j]=i;\n        }\n\
    \    }\n    if(best[n]==inf)return std::nullopt;\n    std::vector<int> ends;for(auto\
    \ j=n;j>0;j=link[j])ends.push_back(static_cast<int>(j));\n    std::reverse(ends.begin(),ends.end());return\
    \ ends;\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BatchDumpSiding.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BatchDumpSiding.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\nnamespace eez::daily\
    \ {\n// Load a consecutive nonempty block then empty the entire LIFO siding, with\
    \ no interleaving.\ninline std::optional<std::vector<int>> batch_dump_siding(std::span<const\
    \ int> p,std::span<const int> q){\n    if(p.size()!=q.size())return std::nullopt;\n\
    \    const auto n=static_cast<std::size_t>(transport_detail::size(p.size()));const\
    \ auto inf=n+1;\n    std::vector<std::size_t> best(n+1,inf),link(n+1),match(n+1);best[0]=0;\n\
    \    for(std::size_t j=1;j<=n;++j){\n        for(std::size_t i=0;i<n;++i)\n  \
    \          match[i]=(p[i]==q[j-1])?1+match[i+1]:0;\n        for(std::size_t i=0;i<j;++i)if(match[i]>=j-i\
    \ && best[i]<best[j]-1){\n            best[j]=best[i]+1;link[j]=i;\n        }\n\
    \    }\n    if(best[n]==inf)return std::nullopt;\n    std::vector<int> ends;for(auto\
    \ j=n;j>0;j=link[j])ends.push_back(static_cast<int>(j));\n    std::reverse(ends.begin(),ends.end());return\
    \ ends;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BatchDumpSiding.hpp
  requiredBy:
  - tests/sequence_transport/batch02.cpp
  timestamp: '2026-12-25 01:52:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BatchDumpSiding.hpp
layout: document
title: "\u30B9\u30BF\u30C3\u30AF\u3078\u306E\u633F\u5165\u30FB\u5168\u8981\u7D20\u4E00\
  \u62EC\u524A\u9664\u306B\u3088\u308B\u6307\u5B9A\u5217\u5909\u63DB"
---

## 問題

到着順 $P$ と目標 $Q$ が与えられる。連続する何台かを積み、スタックを空になるまで出す操作だけで $Q$ を作る最少の出庫バッチ数を求める。

## API

`batch_dump_siding(p,q)` は可否・バッチの終端（最少バッチ分割）を返す。

返り値は各半開区間の右端。各区間は空でなく、左端は直前の右端か0。重複番号可。両列が空なら空の計画。

## 計算量

$N$ は入力要素数。 時間 $O(N^2)$、領域 $O(N)$。

## なぜ正しいか

バッチ [i,j) が合法なのは片方を反転して二つの区間が等しいときに限る。各 j で P[i] から右、Q[j-1] から左の一致長をひとつ前の列から線形更新する。有効区間を辺とする添字DPの最短路が最少バッチ数。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BatchDumpSiding.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,2,3,4}, q{2,1,4,3};
    auto s=batch_dump_siding(p,q); assert(s && *s==std::vector<int>({2,4}));
}
~~~
{% endraw %}
