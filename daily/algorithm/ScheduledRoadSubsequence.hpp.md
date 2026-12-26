---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_10.cpp
    title: tests/sequence_transport/batch2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_10.cpp
    title: tests/sequence_transport/official2_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ScheduledRoadSubsequence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScheduledRoadSubsequence.hpp
  bundledCode: "#line 2 \"daily/algorithm/ScheduledRoadSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ScheduledRoadSubsequence.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ScheduledRoadSubsequence.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct ScheduledRoad{int\
    \ from,to;std::int32_t cost;};\nstruct ScheduledSubpath{std::int64_t cost;std::vector<int>positions;};\n\
    inline std::optional<ScheduledSubpath> scheduled_road_subsequence(int n,const\
    \ std::vector<ScheduledRoad>&edges,const std::vector<int>& permits,int source,int\
    \ target){\n    using namespace transport_detail;check(source>=0&&source<n&&target>=0&&target<n);int\
    \ m=size(edges.size()),k=size(permits.size());\n    for(auto e:edges)check(e.from>=0&&e.from<n&&e.to>=0&&e.to<n);\n\
    \    constexpr auto hi=std::numeric_limits<std::int64_t>::max();std::vector<std::int64_t>d(n,hi);d[source]=0;\n\
    \    std::vector<int>end(n,-1);std::vector<std::pair<int,int>>witness;for(int\
    \ i=0;i<k;++i){int id=permits[i];check(id>=0&&id<m);auto e=edges[id];\n      \
    \  if(d[e.from]!=hi&&d[e.from]+e.cost<d[e.to]){auto cost=d[e.from]+e.cost;int\
    \ prev=end[e.from];end[e.to]=size(witness.size());witness.emplace_back(i,prev);d[e.to]=cost;}}\n\
    \    if(d[target]==hi)return std::nullopt;\n    ScheduledSubpath out{d[target],{}};for(int\
    \ j=end[target];j>=0;j=witness[j].second)out.positions.push_back(witness[j].first);\n\
    \    std::reverse(out.positions.begin(),out.positions.end());return out;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScheduledRoadSubsequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ScheduledRoadSubsequence.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct ScheduledRoad{int from,to;std::int32_t cost;};\n\
    struct ScheduledSubpath{std::int64_t cost;std::vector<int>positions;};\ninline\
    \ std::optional<ScheduledSubpath> scheduled_road_subsequence(int n,const std::vector<ScheduledRoad>&edges,const\
    \ std::vector<int>& permits,int source,int target){\n    using namespace transport_detail;check(source>=0&&source<n&&target>=0&&target<n);int\
    \ m=size(edges.size()),k=size(permits.size());\n    for(auto e:edges)check(e.from>=0&&e.from<n&&e.to>=0&&e.to<n);\n\
    \    constexpr auto hi=std::numeric_limits<std::int64_t>::max();std::vector<std::int64_t>d(n,hi);d[source]=0;\n\
    \    std::vector<int>end(n,-1);std::vector<std::pair<int,int>>witness;for(int\
    \ i=0;i<k;++i){int id=permits[i];check(id>=0&&id<m);auto e=edges[id];\n      \
    \  if(d[e.from]!=hi&&d[e.from]+e.cost<d[e.to]){auto cost=d[e.from]+e.cost;int\
    \ prev=end[e.from];end[e.to]=size(witness.size());witness.emplace_back(i,prev);d[e.to]=cost;}}\n\
    \    if(d[target]==hi)return std::nullopt;\n    ScheduledSubpath out{d[target],{}};for(int\
    \ j=end[target];j>=0;j=witness[j].second)out.positions.push_back(witness[j].first);\n\
    \    std::reverse(out.positions.begin(),out.positions.end());return out;\n}\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ScheduledRoadSubsequence.hpp
  requiredBy:
  - tests/sequence_transport/batch2_10.cpp
  - tests/sequence_transport/official2_10.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ScheduledRoadSubsequence.hpp
layout: document
title: "\u6307\u793A\u30EA\u30B9\u30C8\u306E\u90E8\u5206\u5217\u3060\u3051\u3092\u4F7F\
  \u3044\u76EE\u7684\u5730\u3078\u5230\u9054\u3059\u308B\u6700\u5B89\u306E\u8FBA\u5217"
---

## 問題

有向辺の時系列の利用権から任意の部分列を選んで歩き、指定の終点への最小費用と採用時刻の証拠を返す。

## API

`scheduled_road_subsequence(n, edges, permits, source, target)`。`ScheduledRoad{from,to,cost}` の費用は符号付き 32 bit、許可列は 0 始まりの辺 ID。`optional<ScheduledSubpath>` の `.cost` と `.positions` を返す。負辺を許す。

## 計算量

$N$ 都市、$M$ 辺、$K$ 個の利用機会に対して時間・空間 $O(N+M+K)$（入力を含む）。

## なぜ正しいか

先頭から $i$ 個の機会までに各都市へ着く最安値を持つ。次の辺 $(u,v)$ を使うなら、直前の $u$ の値に費用を足して $v$ を緩和する。使わない状態はそのまま。許可列の一要素を重ねて使うことはなく、負辺や自己ループでも成立する。改善ごとに前の証拠への永続リンクを一件作り、後の更新で証拠が上書きされないようにする。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ScheduledRoadSubsequence.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=scheduled_road_subsequence(3,{{0,1,4},{1,2,-6}}, {1,0,1},0,2);
    assert(r && r->cost==-2 && r->positions==std::vector<int>({1,2}));
}
~~~
{% endraw %}
