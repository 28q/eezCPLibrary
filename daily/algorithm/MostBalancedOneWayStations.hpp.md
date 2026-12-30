---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_26.cpp
    title: tests/sequence_transport/batch2_26.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_26.cpp
    title: tests/sequence_transport/official2_26.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MostBalancedOneWayStations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MostBalancedOneWayStations.hpp
  bundledCode: "#line 2 \"daily/algorithm/MostBalancedOneWayStations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MostBalancedOneWayStations.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MostBalancedOneWayStations.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct MostBalancedOneWayStations\
    \ {\n    struct Result{int count;std::vector<std::pair<int,int>> oriented;};\n\
    \    static Result solve(int n,std::span<const std::pair<int,int>> roads){\n \
    \       using namespace transport_detail;check(n>=0&&n<std::numeric_limits<int>::max());int\
    \ m=size(roads.size());\n        using Arc=std::pair<int,std::size_t>;std::vector<std::vector<Arc>>\
    \ g(n+1);\n        std::size_t ids=0;auto link=[&](int u,int v){g[u].emplace_back(v,ids);g[v].emplace_back(u,ids++);};\n\
    \        for(auto [u,v]:roads){check(0<=u&&u<n&&0<=v&&v<n);link(u,v);}\n     \
    \   int count=n;for(int u=0;u<n;++u)if(g[u].size()%2){--count;link(u,n);}\n  \
    \      std::vector<char> used(ids);std::vector<std::pair<int,int>> ans(m);\n \
    \       for(int root=0;root<=n;++root){std::vector<int> st{root};\n          \
    \  while(!st.empty()){\n                int u=st.back();if(g[u].empty()){st.pop_back();continue;}\n\
    \                auto [v,id]=g[u].back();g[u].pop_back();if(used[id])continue;used[id]=1;\n\
    \                if(id<roads.size())ans[id]={u,v};\n                st.push_back(v);\n\
    \            }\n        }\n        return {count,std::move(ans)};\n    }\n};\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MostBalancedOneWayStations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MostBalancedOneWayStations.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct MostBalancedOneWayStations {\n    struct Result{int count;std::vector<std::pair<int,int>>\
    \ oriented;};\n    static Result solve(int n,std::span<const std::pair<int,int>>\
    \ roads){\n        using namespace transport_detail;check(n>=0&&n<std::numeric_limits<int>::max());int\
    \ m=size(roads.size());\n        using Arc=std::pair<int,std::size_t>;std::vector<std::vector<Arc>>\
    \ g(n+1);\n        std::size_t ids=0;auto link=[&](int u,int v){g[u].emplace_back(v,ids);g[v].emplace_back(u,ids++);};\n\
    \        for(auto [u,v]:roads){check(0<=u&&u<n&&0<=v&&v<n);link(u,v);}\n     \
    \   int count=n;for(int u=0;u<n;++u)if(g[u].size()%2){--count;link(u,n);}\n  \
    \      std::vector<char> used(ids);std::vector<std::pair<int,int>> ans(m);\n \
    \       for(int root=0;root<=n;++root){std::vector<int> st{root};\n          \
    \  while(!st.empty()){\n                int u=st.back();if(g[u].empty()){st.pop_back();continue;}\n\
    \                auto [v,id]=g[u].back();g[u].pop_back();if(used[id])continue;used[id]=1;\n\
    \                if(id<roads.size())ans[id]={u,v};\n                st.push_back(v);\n\
    \            }\n        }\n        return {count,std::move(ans)};\n    }\n};\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MostBalancedOneWayStations.hpp
  requiredBy:
  - tests/sequence_transport/batch2_26.cpp
  - tests/sequence_transport/official2_26.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MostBalancedOneWayStations.hpp
layout: document
title: "\u5165\u6B21\u6570\u3068\u51FA\u6B21\u6570\u304C\u4E00\u81F4\u3059\u308B\u9802\
  \u70B9\u3092\u6700\u5927\u5316\u3059\u308B\u8FBA\u5411\u304D\u4ED8\u3051"
---

## 問題

無向道路すべてに一方向を割り当て、入次数と出次数が等しい駅を最多にする向きの一例を求める。

## API

`MostBalancedOneWayStations::solve(n, edges)` は `Result{count, oriented}` を返す。孤立駅も入次数＝出次数に含め、多重辺・自己辺・非連結を許す。駅は 0 始まり。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

次数が奇数の駅は平衡不能。各奇数駅と仮想駅を結べば全頂点の次数が偶数になる。未使用辺で閉じた歩道をたどり向き付ければ各閉路で入出が等しくなり、仮想辺を消しても元の偶数駅は平衡のまま。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MostBalancedOneWayStations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,1},{1,2}};
    auto r=MostBalancedOneWayStations::solve(4,e);
    assert(r.count==2 && r.oriented.size()==2);
}
~~~
{% endraw %}
