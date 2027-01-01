---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_06.cpp
    title: tests/sequence_transport/batch2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_06.cpp
    title: tests/sequence_transport/official2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoExplorerStampThreshold.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoExplorerStampThreshold.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoExplorerStampThreshold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoExplorerStampThreshold.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/data-structure/UnionFind.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 7 \"daily/data-structure/UnionFind.hpp\"\n#include <utility>\n\
    #line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit\
    \ UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}\n\n\
    \    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
    \ >= 0) {\n            const auto p = parent_[x];\n            if (parent_[p]\
    \ >= 0) parent_[x] = parent_[p];\n            x = p;\n        }\n        return\
    \ x;\n    }\n    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x)\
    \ == leader(y); }\n    bool merge(std::int32_t x, std::int32_t y) noexcept {\n\
    \        x = leader(x); y = leader(y);\n        if (x == y) return false;\n  \
    \      if (parent_[x] > parent_[y]) std::swap(x, y);\n        parent_[x] += parent_[y];\n\
    \        parent_[y] = x;\n        --components_;\n        return true;\n    }\n\
    \    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)];\
    \ }\n    std::uint32_t component_count() const noexcept { return components_;\
    \ }\n\n    std::vector<std::vector<std::int32_t>> groups() {\n        std::vector<std::vector<std::int32_t>>\
    \ result;\n        result.reserve(components_);\n        std::vector<std::int32_t>\
    \ id(parent_.size(), -1);\n        for (std::int32_t v = 0; std::size_t(v) < parent_.size();\
    \ ++v) {\n            const auto r = leader(v);\n            if (id[r] < 0) {\n\
    \                id[r] = static_cast<std::int32_t>(result.size());\n         \
    \       result.emplace_back().reserve(-parent_[r]);\n            }\n         \
    \   result[id[r]].push_back(v);\n        }\n        return result;\n    }\n\n\
    private:\n    static std::size_t checked(std::uint32_t n) {\n        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"UnionFind size\");\n        return n;\n\
    \    }\n    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n\
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/TwoExplorerStampThreshold.hpp\"\
    \n\nnamespace eez::daily {\nstruct StampVisit{int a,b,need;};\ninline std::vector<int>\
    \ two_explorer_thresholds(int n,std::span<const std::pair<int,int>>roads,std::span<const\
    \ StampVisit>queries){\n    using namespace transport_detail;int m=size(roads.size()),q=size(queries.size());check(n>=0&&m<std::numeric_limits<int>::max());\n\
    \    for(auto [u,v]:roads)check(u>=0&&u<n&&v>=0&&v<n);\n    for(auto [u,v,need]:queries)check(u>=0&&u<n&&v>=0&&v<n&&need>=0);\n\
    \    std::vector<int>lo(q,-1),hi(q,m+1),next(q);for(;;){bool any=false;std::vector<int>head(std::size_t(m)+1,-1);\n\
    \        for(int i=0;i<q;++i)if(std::int64_t(hi[i])-lo[i]>1){int day=int((std::int64_t(hi[i])+lo[i])/2);next[i]=head[day];head[day]=i;any=true;}\n\
    \        if(!any)break;\n        UnionFind ds(n);for(int day=0;day<=m;++day){if(day>0){auto\
    \ [u,v]=roads[day-1];ds.merge(u,v);}\n            for(int i=head[day];i!=-1;i=next[i]){auto\
    \ [a,b,k]=queries[i];int cnt=ds.size(a)+(ds.same(a,b)?0:ds.size(b));(cnt>=k?hi[i]:lo[i])=day;}}}\n\
    \    for(int& x:hi)if(x==m+1)x=-1;\n    return hi;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoExplorerStampThreshold.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoExplorerStampThreshold.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct StampVisit{int a,b,need;};\n\
    inline std::vector<int> two_explorer_thresholds(int n,std::span<const std::pair<int,int>>roads,std::span<const\
    \ StampVisit>queries){\n    using namespace transport_detail;int m=size(roads.size()),q=size(queries.size());check(n>=0&&m<std::numeric_limits<int>::max());\n\
    \    for(auto [u,v]:roads)check(u>=0&&u<n&&v>=0&&v<n);\n    for(auto [u,v,need]:queries)check(u>=0&&u<n&&v>=0&&v<n&&need>=0);\n\
    \    std::vector<int>lo(q,-1),hi(q,m+1),next(q);for(;;){bool any=false;std::vector<int>head(std::size_t(m)+1,-1);\n\
    \        for(int i=0;i<q;++i)if(std::int64_t(hi[i])-lo[i]>1){int day=int((std::int64_t(hi[i])+lo[i])/2);next[i]=head[day];head[day]=i;any=true;}\n\
    \        if(!any)break;\n        UnionFind ds(n);for(int day=0;day<=m;++day){if(day>0){auto\
    \ [u,v]=roads[day-1];ds.merge(u,v);}\n            for(int i=head[day];i!=-1;i=next[i]){auto\
    \ [a,b,k]=queries[i];int cnt=ds.size(a)+(ds.same(a,b)?0:ds.size(b));(cnt>=k?hi[i]:lo[i])=day;}}}\n\
    \    for(int& x:hi)if(x==m+1)x=-1;\n    return hi;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/TwoExplorerStampThreshold.hpp
  requiredBy:
  - tests/sequence_transport/official2_06.cpp
  - tests/sequence_transport/batch2_06.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoExplorerStampThreshold.hpp
layout: document
title: "\u8FBA\u306E\u9806\u6B21\u8FFD\u52A0\u3067\u4E8C\u9802\u70B9\u306E\u6240\u5C5E\
  \u9023\u7D50\u6210\u5206\u306E\u548C\u96C6\u5408\u30B5\u30A4\u30BA\u304C\u95BE\u5024\
  \u306B\u9054\u3059\u308B\u6642\u523B"
---

## 問題

道路が固定順に一つずつ開く。二人の始点と必要な相異なる訪問数から必要な最初の辺番号を求める。

## API

`two_explorer_thresholds(n,roads,queries)`。`StampVisit{a,b,need}` の二人が同じ始点でもよい。開通前に達成なら 0、不可能なら -1。入力順の道路本数を返す。

## 計算量

$M$ 本の道路と $Q$ 組について時間 $O((N+M+Q)\log(M+2)\alpha(N))$、空間 $O(N+M+Q)$。

## なぜ正しいか

ある開通時点で訪ねられる人数は二つの連結成分の和集合サイズであり、これは開通本数に対して単調。全クエリの二分探索中点を開通日でまとめ、同じ走査・同じ Union-Find で比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoExplorerStampThreshold.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>>e{{0,1},{2,3}};std::vector<StampVisit>q{{0,2,4},{0,0,3}};
    assert((two_explorer_thresholds(4,e,q)==std::vector<int>{2,-1}));
}
~~~
{% endraw %}
