---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_40.cpp
    title: tests/sequence_transport/batch2_40.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_40.cpp
    title: tests/sequence_transport/official2_40.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicForcedFlightFares.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicForcedFlightFares.hpp
  bundledCode: "#line 2 \"daily/algorithm/PeriodicForcedFlightFares.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicForcedFlightFares.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/PeriodicForcedFlightFares.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct PeriodicForcedFlightFares\
    \ {\n    struct Arc {int from,to; std::vector<std::uint32_t> fare;};\n    static\
    \ std::optional<std::uint64_t> minimum(int n,const std::vector<Arc>& arcs,int\
    \ s,int t,int days) {\n        using transport_detail::check;\n        check(0<=s\
    \ && s<n && 0<=t && t<n && days>=0);\n        for(const auto& e:arcs) check(e.from>=0\
    \ && e.from<n && e.to>=0 && e.to<n && e.from!=e.to && !e.fare.empty());\n    \
    \    using U=std::uint64_t;\n        const U inf=std::numeric_limits<U>::max();\n\
    \        std::vector<U> cur(n,inf),next(n); cur[s]=0;\n        for(int d=0;d<days;++d)\
    \ {\n            std::fill(next.begin(),next.end(),inf);\n            for(const\
    \ auto& e:arcs) if(auto w=e.fare[d%e.fare.size()];w && cur[e.from]!=inf)\n   \
    \             next[e.to]=std::min(next[e.to],cur[e.from]+w);\n            cur.swap(next);\n\
    \        }\n        if(cur[t]==inf) return std::nullopt;\n        return cur[t];\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicForcedFlightFares.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicForcedFlightFares.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct PeriodicForcedFlightFares {\n    struct Arc {int from,to; std::vector<std::uint32_t>\
    \ fare;};\n    static std::optional<std::uint64_t> minimum(int n,const std::vector<Arc>&\
    \ arcs,int s,int t,int days) {\n        using transport_detail::check;\n     \
    \   check(0<=s && s<n && 0<=t && t<n && days>=0);\n        for(const auto& e:arcs)\
    \ check(e.from>=0 && e.from<n && e.to>=0 && e.to<n && e.from!=e.to && !e.fare.empty());\n\
    \        using U=std::uint64_t;\n        const U inf=std::numeric_limits<U>::max();\n\
    \        std::vector<U> cur(n,inf),next(n); cur[s]=0;\n        for(int d=0;d<days;++d)\
    \ {\n            std::fill(next.begin(),next.end(),inf);\n            for(const\
    \ auto& e:arcs) if(auto w=e.fare[d%e.fare.size()];w && cur[e.from]!=inf)\n   \
    \             next[e.to]=std::min(next[e.to],cur[e.from]+w);\n            cur.swap(next);\n\
    \        }\n        if(cur[t]==inf) return std::nullopt;\n        return cur[t];\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PeriodicForcedFlightFares.hpp
  requiredBy:
  - tests/sequence_transport/batch2_40.cpp
  - tests/sequence_transport/official2_40.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PeriodicForcedFlightFares.hpp
layout: document
title: "\u66DC\u65E5\u3054\u3068\u306B\u5909\u308F\u308B\u904B\u8CC3\u3067\u6BCE\u65E5\
  \u9055\u3046\u90FD\u5E02\u3078\u6E21\u308B\u6700\u5B89\u984D"
---

## 問題

有向路線ごとに運賃と運休日の周期がある。指定した日数の間、毎日一便で他の都市へ移動し、最終日に目的都市へ着く最少旅費を求める。

## API

`minimum(n, arcs, s, t, days)`。`Arc{from,to,fare}` の `fare[0]` は初日の運賃、0 は欠航。都市は 0 始まり、自己便不可。到達不能は `nullopt`。0 日なら出発地にのみ無料で到着する。

## 計算量

都市数 $N$、便数 $M$、日数 $D$ に対し時間 $O(D(N+M)+M)$、補助空間 $O(N)$。

## なぜ正しいか

日ごとの最少額を都市別に保持する。次の日に運航される便だけを使い、前日の出発都市から最少額を更新する。表を新しくするので、暗黙の待機は起こらない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PeriodicForcedFlightFares.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using F = PeriodicForcedFlightFares;
    std::vector<F::Arc> a{{0,1,{9,0}},{1,2,{0,2}}};
    assert(F::minimum(3,a,0,2,2) == 11);
}
~~~
{% endraw %}
