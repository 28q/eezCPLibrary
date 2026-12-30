---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_42.cpp
    title: tests/sequence_transport/batch2_42.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_42.cpp
    title: tests/sequence_transport/official2_42.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PartnerLossDepartureWaves.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PartnerLossDepartureWaves.hpp
  bundledCode: "#line 2 \"daily/algorithm/PartnerLossDepartureWaves.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PartnerLossDepartureWaves.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/PartnerLossDepartureWaves.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct PartnerLossDepartureWaves\
    \ {\n    static std::vector<int> rounds(int n,const std::vector<std::pair<int,int>>&\
    \ links,const std::vector<int>& seeds){\n        using transport_detail::check;check(n>=0);std::vector<std::vector<int>>\
    \ g(n);\n        auto legal=[n](int u){return u>=0&&u<n;};for(auto[u,v]:links){check(legal(u)&&legal(v)&&u!=v);g[u].push_back(v);g[v].push_back(u);}\n\
    \        for(auto& e:g){std::sort(e.begin(),e.end());check(std::adjacent_find(e.begin(),e.end())==e.end());}\n\
    \        std::vector<int> time(n,-1),q;std::vector<std::size_t> gone(n);\n   \
    \     for(int s:seeds){check(legal(s));if(time[s]<0){time[s]=0;q.push_back(s);}}\n\
    \        for(std::size_t i=0;i<q.size();++i){int u=q[i];for(int v:g[u])if(time[v]<0&&++gone[v]>=(g[v].size()+1)/2){time[v]=time[u]+1;q.push_back(v);}}\n\
    \        return time;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PartnerLossDepartureWaves.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PartnerLossDepartureWaves.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct PartnerLossDepartureWaves {\n    static std::vector<int> rounds(int\
    \ n,const std::vector<std::pair<int,int>>& links,const std::vector<int>& seeds){\n\
    \        using transport_detail::check;check(n>=0);std::vector<std::vector<int>>\
    \ g(n);\n        auto legal=[n](int u){return u>=0&&u<n;};for(auto[u,v]:links){check(legal(u)&&legal(v)&&u!=v);g[u].push_back(v);g[v].push_back(u);}\n\
    \        for(auto& e:g){std::sort(e.begin(),e.end());check(std::adjacent_find(e.begin(),e.end())==e.end());}\n\
    \        std::vector<int> time(n,-1),q;std::vector<std::size_t> gone(n);\n   \
    \     for(int s:seeds){check(legal(s));if(time[s]<0){time[s]=0;q.push_back(s);}}\n\
    \        for(std::size_t i=0;i<q.size();++i){int u=q[i];for(int v:g[u])if(time[v]<0&&++gone[v]>=(g[v].size()+1)/2){time[v]=time[u]+1;q.push_back(v);}}\n\
    \        return time;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PartnerLossDepartureWaves.hpp
  requiredBy:
  - tests/sequence_transport/official2_42.cpp
  - tests/sequence_transport/batch2_42.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PartnerLossDepartureWaves.hpp
layout: document
title: "\u524A\u9664\u6E08\u307F\u96A3\u63A5\u9802\u70B9\u6570\u304C\u521D\u671F\u6B21\
  \u6570\u306E\u534A\u5206\u4EE5\u4E0A\u3068\u306A\u308B\u540C\u6642\u524A\u9664\u6642\
  \u523B"
---

## 問題

初期離脱する地点と無向の提携関係が与えられる。元の相手の半数以上が去ると次の回に離脱する。各地点の最初の離脱回を求める。

## API

`rounds(n,pairs,seeds)`。同じ地点は重複して初期指定してもよい。自己辺、重複辺は不可。孤立地点は初期指定がなければ残留する。

## 計算量

重複辺検査を含め時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

初期離脱は第 0 回。提携先が離脱するたびに数え、初期相手数の半数切上げへ達した直後の回に離脱させる。時刻順にキューを処理するため、最初に閾値を満たす回が得られる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PartnerLossDepartureWaves.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((PartnerLossDepartureWaves::rounds(4,{{0,1},{1,2},{1,3}},{2,3})==std::vector<int>{2,1,0,0}));
}
~~~
{% endraw %}
