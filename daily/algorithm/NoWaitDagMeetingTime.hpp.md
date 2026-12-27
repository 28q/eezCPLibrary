---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_33.cpp
    title: tests/sequence_transport/batch2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_33.cpp
    title: tests/sequence_transport/official2_33.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NoWaitDagMeetingTime.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoWaitDagMeetingTime.hpp
  bundledCode: "#line 2 \"daily/algorithm/NoWaitDagMeetingTime.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NoWaitDagMeetingTime.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/NoWaitDagMeetingTime.hpp\"\
    \n#include <optional>\n#include <array>\n\nnamespace eez::daily {\nstruct NoWaitDagMeetingTime\
    \ {\n    struct Road{int from,to,time_a,time_b;};\n    static std::optional<int>\
    \ earliest(int n,std::span<const Road> roads,int s,int t,int horizon){\n     \
    \   using transport_detail::check;check(0<=s&&s<=t&&t<n&&horizon>=0);std::size_t\
    \ lim=std::size_t(horizon)+1;\n        std::vector<std::vector<Road>>g(n);for(auto\
    \ e:roads){check(0<=e.from&&e.from<e.to&&e.to<n&&e.time_a>=0&&e.time_b>=0);g[e.from].push_back(e);}\n\
    \        std::vector<std::vector<std::array<bool,2>>>dp(n,std::vector<std::array<bool,2>>(lim));dp[s][0]={true,true};\n\
    \        for(int u=s;u<t;++u)for(auto e:g[u])for(int i=0;i<2;++i){auto w=std::size_t(i?e.time_b:e.time_a);\n\
    \            if(w<lim)for(std::size_t j=0;j<lim-w;++j)if(dp[u][j][i])dp[e.to][j+w][i]=true;}\n\
    \        for(std::size_t j=0;j<lim;++j)if(dp[t][j][0]&&dp[t][j][1])return int(j);\n\
    \        return {};\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoWaitDagMeetingTime.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoWaitDagMeetingTime.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <array>\n\
    \nnamespace eez::daily {\nstruct NoWaitDagMeetingTime {\n    struct Road{int from,to,time_a,time_b;};\n\
    \    static std::optional<int> earliest(int n,std::span<const Road> roads,int\
    \ s,int t,int horizon){\n        using transport_detail::check;check(0<=s&&s<=t&&t<n&&horizon>=0);std::size_t\
    \ lim=std::size_t(horizon)+1;\n        std::vector<std::vector<Road>>g(n);for(auto\
    \ e:roads){check(0<=e.from&&e.from<e.to&&e.to<n&&e.time_a>=0&&e.time_b>=0);g[e.from].push_back(e);}\n\
    \        std::vector<std::vector<std::array<bool,2>>>dp(n,std::vector<std::array<bool,2>>(lim));dp[s][0]={true,true};\n\
    \        for(int u=s;u<t;++u)for(auto e:g[u])for(int i=0;i<2;++i){auto w=std::size_t(i?e.time_b:e.time_a);\n\
    \            if(w<lim)for(std::size_t j=0;j<lim-w;++j)if(dp[u][j][i])dp[e.to][j+w][i]=true;}\n\
    \        for(std::size_t j=0;j<lim;++j)if(dp[t][j][0]&&dp[t][j][1])return int(j);\n\
    \        return {};\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/NoWaitDagMeetingTime.hpp
  requiredBy:
  - tests/sequence_transport/batch2_33.cpp
  - tests/sequence_transport/official2_33.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NoWaitDagMeetingTime.hpp
layout: document
title: "\u7570\u306A\u308B\u6240\u8981\u6642\u9593\u306E\u4E8C\u4EBA\u304C\u5F85\u305F\
  \u305A\u306B\u540C\u6642\u5230\u7740\u3059\u308B\u6700\u77ED\u6642\u523B"
---

## 問題

前向きの経路網の各辺に二人分の所要時間が与えられる。二人が同じ駅を同時に出発し、途中で待たず経路を別々に選び、同じ終点に同時に着ける最早時刻を求める。

## API

`earliest(n, roads, s, t, horizon)`。`Road{from,to,time_a,time_b}` は番号増加方向、所要時間は非負整数。指定時刻上限の範囲内で厳密。上限外は探索しない。

## 計算量

上限を $H$ として時間 $O((N+M)(H+1))$、空間 $O(N(H+1)+M)$。上限 0 でも 0 時刻の遷移を扱う。

## なぜ正しいか

各人について駅番号順に、到達時刻にその辺の所要時間を足して次の駅へ伝える。待てないので、それ以前の時刻を埋めない。二人の経路は独立に選べるため、終点の二つの真偽表に共通する最初の時刻が答え。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NoWaitDagMeetingTime.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=NoWaitDagMeetingTime;std::vector<P::Road> e{{0,2,1,2},{0,1,1,2},{1,2,1,2}};
    assert(P::earliest(3,e,0,2,10)==2);
}
~~~
{% endraw %}
