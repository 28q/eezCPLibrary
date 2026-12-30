---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_27.cpp
    title: tests/sequence_transport/batch2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_27.cpp
    title: tests/sequence_transport/official2_27.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ShortestCommutePassengerCoverage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ShortestCommutePassengerCoverage.hpp
  bundledCode: "#line 2 \"daily/algorithm/ShortestCommutePassengerCoverage.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ShortestCommutePassengerCoverage.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ShortestCommutePassengerCoverage.hpp\"\
    \n#include <utility>\n#include <bit>\n\nnamespace eez::daily {\nstruct ShortestCommutePassengerCoverage\
    \ {\n    static int solve(int n,std::span<const std::pair<int,int>> edges,int\
    \ s,std::span<const int> drivers,std::span<const int> riders){\n        using\
    \ namespace transport_detail;check(0<=s&&s<n&&riders.size()<=10);std::vector<std::vector<int>>\
    \ g(n);\n        for(auto [u,v]:edges){check(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);g[v].push_back(u);}\n\
    \        std::vector<int> q{s},d(n,-1),tag(n);d[s]=0;\n        for(std::size_t\
    \ i=0;i<q.size();++i)for(int v:g[q[i]])if(d[v]<0){d[v]=d[q[i]]+1;q.push_back(v);}\n\
    \        check(size(q.size())==n);int k=0;for(int u:riders){check(0<=u&&u<n);if(u!=s)tag[u]|=1<<k++;}\n\
    \        int lim=1<<k;std::vector<std::vector<char>> path(n,std::vector<char>(lim));path[s][0]=1;\n\
    \        for(int u:q)for(int v:g[u])if(d[v]==d[u]+1)for(int mask=0;mask<lim;++mask)if(path[u][mask])path[v][mask|tag[v]]=1;\n\
    \        std::vector<char> cover(lim);cover[0]=1;\n        for(int u:drivers){check(0<=u&&u<n);auto\
    \ next=cover;for(int a=0;a<lim;++a)if(cover[a])\n                for(int b=0;b<lim;++b)if(path[u][b])next[a|b]=1;\n\
    \            cover.swap(next);}\n        int best=k;for(int a=0;a<lim;++a)if(cover[a])best=std::min(best,k-std::popcount(unsigned(a)));return\
    \ best;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ShortestCommutePassengerCoverage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ShortestCommutePassengerCoverage.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n#include <bit>\n\n\
    namespace eez::daily {\nstruct ShortestCommutePassengerCoverage {\n    static\
    \ int solve(int n,std::span<const std::pair<int,int>> edges,int s,std::span<const\
    \ int> drivers,std::span<const int> riders){\n        using namespace transport_detail;check(0<=s&&s<n&&riders.size()<=10);std::vector<std::vector<int>>\
    \ g(n);\n        for(auto [u,v]:edges){check(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);g[v].push_back(u);}\n\
    \        std::vector<int> q{s},d(n,-1),tag(n);d[s]=0;\n        for(std::size_t\
    \ i=0;i<q.size();++i)for(int v:g[q[i]])if(d[v]<0){d[v]=d[q[i]]+1;q.push_back(v);}\n\
    \        check(size(q.size())==n);int k=0;for(int u:riders){check(0<=u&&u<n);if(u!=s)tag[u]|=1<<k++;}\n\
    \        int lim=1<<k;std::vector<std::vector<char>> path(n,std::vector<char>(lim));path[s][0]=1;\n\
    \        for(int u:q)for(int v:g[u])if(d[v]==d[u]+1)for(int mask=0;mask<lim;++mask)if(path[u][mask])path[v][mask|tag[v]]=1;\n\
    \        std::vector<char> cover(lim);cover[0]=1;\n        for(int u:drivers){check(0<=u&&u<n);auto\
    \ next=cover;for(int a=0;a<lim;++a)if(cover[a])\n                for(int b=0;b<lim;++b)if(path[u][b])next[a|b]=1;\n\
    \            cover.swap(next);}\n        int best=k;for(int a=0;a<lim;++a)if(cover[a])best=std::min(best,k-std::popcount(unsigned(a)));return\
    \ best;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ShortestCommutePassengerCoverage.hpp
  requiredBy:
  - tests/sequence_transport/batch2_27.cpp
  - tests/sequence_transport/official2_27.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ShortestCommutePassengerCoverage.hpp
layout: document
title: "\u7D42\u70B9\u3078\u306E\u6700\u77ED\u7D4C\u8DEF\u96C6\u5408\u306E\u9078\u629E\
  \u3067\u6307\u5B9A\u9802\u70B9\u88AB\u8986\u6570\u3092\u6700\u5927\u5316"
---

## 問題

全員が一つの駅から出発する。各運転者が自宅への最短路を一本ずつ選び、その途中の駅に住む同乗者を最も多く送り届けるとき、残る人数を求める。

## API

`ShortestCommutePassengerCoverage::solve(n, edges, start, drivers, riders)`。`drivers` と `riders` は人ごとの居住駅番号、重複や出発駅と同じ居住駅も可。道路網は連結無向・単位長、`riders.size() <= 10`。出発駅に住む同乗者は送迎不要。

## 計算量

非自宅の同乗者数を $K$、運転者数を $F$ として時間 $O((N+M)2^K+F4^K)$、空間 $O(N2^K+M)$。

## なぜ正しいか

出発駅からの BFS 距離が一つ増える向きだけが最短路に使える。その DAG 上で一経路が通過した同乗者集合をビット集合として伝播する。各運転者は自宅で実現可能な集合の一つだけを選べるから、運転者を一人ずつ加え、送迎済み集合との和集合を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ShortestCommutePassengerCoverage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,1},{0,2},{1,3},{2,3}};
    assert(ShortestCommutePassengerCoverage::solve(4,e,0,std::vector<int>{3},std::vector<int>{1,2})==1);
}
~~~
{% endraw %}
