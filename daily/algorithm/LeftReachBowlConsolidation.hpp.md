---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_09.cpp
    title: tests/sequence_transport/batch2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_09.cpp
    title: tests/sequence_transport/official2_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LeftReachBowlConsolidation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftReachBowlConsolidation.hpp
  bundledCode: "#line 2 \"daily/algorithm/LeftReachBowlConsolidation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftReachBowlConsolidation.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LeftReachBowlConsolidation.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\ninline std::optional<int> left_reach_bowl_consolidation(const\
    \ std::vector<int>& reach,const std::vector<int>& occupied){\n    using namespace\
    \ transport_detail;check(reach.size()==occupied.size());bits(occupied);int n=size(reach.size()),prev=0,ans=0;\n\
    \    for(int i=0;i<n;++i){check(reach[i]>=0&&reach[i]<=i);if(!i||!occupied[i])continue;\n\
    \        int lo=i,hi=i;while(lo>prev){int next=lo;for(int v=lo;v<=hi;++v)next=std::min(next,v-reach[v]);\n\
    \            if(next==lo)return std::nullopt;\n            hi=lo-1;lo=std::max(next,prev);++ans;}prev=i;}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftReachBowlConsolidation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeftReachBowlConsolidation.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\ninline std::optional<int> left_reach_bowl_consolidation(const std::vector<int>&\
    \ reach,const std::vector<int>& occupied){\n    using namespace transport_detail;check(reach.size()==occupied.size());bits(occupied);int\
    \ n=size(reach.size()),prev=0,ans=0;\n    for(int i=0;i<n;++i){check(reach[i]>=0&&reach[i]<=i);if(!i||!occupied[i])continue;\n\
    \        int lo=i,hi=i;while(lo>prev){int next=lo;for(int v=lo;v<=hi;++v)next=std::min(next,v-reach[v]);\n\
    \            if(next==lo)return std::nullopt;\n            hi=lo-1;lo=std::max(next,prev);++ans;}prev=i;}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LeftReachBowlConsolidation.hpp
  requiredBy:
  - tests/sequence_transport/official2_09.cpp
  - tests/sequence_transport/batch2_09.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LeftReachBowlConsolidation.hpp
layout: document
title: "\u4F4D\u7F6E\u5225\u306E\u5DE6\u65B9\u533A\u9593\u3078\u306E\u4E00\u62EC\u79FB\
  \u9001\u3067\u5148\u982D\u306B\u5168\u91CF\u3092\u96C6\u7D04\u3059\u308B\u6700\u5C11\
  \u56DE\u6570"
---

## 問題

位置ごとの左への可動幅と初期の豆の有無に対し、一つの椀の任意個をその左の許容区間へ分配し全量を先頭へ集める最少操作数。

## API

`left_reach_bowl_consolidation(reach, occupied)`。`reach[i]` は $0$ 以上 $i$ 以下、`occupied` は最初に一粒以上あるかの 0/1 列。個数は答えに影響しない。到達不能は `nullopt`。空列は 0。

## 計算量

時間 $O(N)$、空間 $O(1)$（入力列を除く）。

## なぜ正しいか

隣接する初期の非空位置を小さい方から $j,i$ とする（0 は常に目標）。$i$ の豆が初めて $j$ 以下へ渡る一歩は、着地点が区間なので $j$ に変更できる。$j>0$ も必ず一度操作するため、両方をそこでまとめても損はない。従って各区間で $i$ から $j$ へ至る最少手数を足す。$k$ 手以内に到達可能な位置は $i$ から左端まで連続するので、新たに届いた帯のみを走査して次の左端を求められる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LeftReachBowlConsolidation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(left_reach_bowl_consolidation({0,1,2,1,1},{0,0,1,0,1})==3);
}
~~~
{% endraw %}
