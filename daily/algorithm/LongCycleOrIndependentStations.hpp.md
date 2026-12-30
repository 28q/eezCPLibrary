---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_41.cpp
    title: tests/sequence_transport/batch2_41.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_41.cpp
    title: tests/sequence_transport/official2_41.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LongCycleOrIndependentStations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongCycleOrIndependentStations.hpp
  bundledCode: "#line 2 \"daily/algorithm/LongCycleOrIndependentStations.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/LongCycleOrIndependentStations.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LongCycleOrIndependentStations.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct LongCycleOrIndependentStations\
    \ {\n    struct Result{bool cycle;std::vector<int> vertices;};\n    static Result\
    \ find(int n,const std::vector<std::pair<int,int>>& edges){\n        using transport_detail::check;check(n>=5);std::vector<std::vector<int>>\
    \ g(n);\n        for(auto [u,v]:edges){check(u>=0&&v>=0&&u<n&&v<n&&u!=v);g[u].push_back(v);g[v].push_back(u);}\n\
    \        for(auto& a:g){std::sort(a.begin(),a.end());check(std::adjacent_find(a.begin(),a.end())==a.end());}\n\
    \        std::vector<int> p(n,-1),d(n,-1),st{0},post;std::vector<std::size_t>\
    \ at(n);d[0]=0;\n        while(!st.empty()){int u=st.back();if(at[u]==g[u].size()){post.push_back(u);st.pop_back();continue;}\n\
    \            int v=g[u][at[u]++];if(d[v]>=0)continue;p[v]=u;d[v]=d[u]+1;st.push_back(v);}\n\
    \        check(post.size()==g.size());int k=1;while(1LL*k*k<n)++k;\n        for(int\
    \ v:post)for(int u:g[v])if(d[v]-d[u]>=k-1){std::vector<int>a{v};\n           \
    \ for(int w=v;w!=u;){w=p[w];a.push_back(w);}return {true,std::move(a)};}\n   \
    \     std::vector<bool> blocked(n);std::vector<int>a;\n        for(int v:post)if(!blocked[v]){a.push_back(v);if(int(a.size())==k)break;for(int\
    \ u:g[v])blocked[u]=true;}\n        return {false,std::move(a)};\n    }\n};\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongCycleOrIndependentStations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LongCycleOrIndependentStations.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct LongCycleOrIndependentStations {\n    struct Result{bool cycle;std::vector<int>\
    \ vertices;};\n    static Result find(int n,const std::vector<std::pair<int,int>>&\
    \ edges){\n        using transport_detail::check;check(n>=5);std::vector<std::vector<int>>\
    \ g(n);\n        for(auto [u,v]:edges){check(u>=0&&v>=0&&u<n&&v<n&&u!=v);g[u].push_back(v);g[v].push_back(u);}\n\
    \        for(auto& a:g){std::sort(a.begin(),a.end());check(std::adjacent_find(a.begin(),a.end())==a.end());}\n\
    \        std::vector<int> p(n,-1),d(n,-1),st{0},post;std::vector<std::size_t>\
    \ at(n);d[0]=0;\n        while(!st.empty()){int u=st.back();if(at[u]==g[u].size()){post.push_back(u);st.pop_back();continue;}\n\
    \            int v=g[u][at[u]++];if(d[v]>=0)continue;p[v]=u;d[v]=d[u]+1;st.push_back(v);}\n\
    \        check(post.size()==g.size());int k=1;while(1LL*k*k<n)++k;\n        for(int\
    \ v:post)for(int u:g[v])if(d[v]-d[u]>=k-1){std::vector<int>a{v};\n           \
    \ for(int w=v;w!=u;){w=p[w];a.push_back(w);}return {true,std::move(a)};}\n   \
    \     std::vector<bool> blocked(n);std::vector<int>a;\n        for(int v:post)if(!blocked[v]){a.push_back(v);if(int(a.size())==k)break;for(int\
    \ u:g[v])blocked[u]=true;}\n        return {false,std::move(a)};\n    }\n};\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LongCycleOrIndependentStations.hpp
  requiredBy:
  - tests/sequence_transport/official2_41.cpp
  - tests/sequence_transport/batch2_41.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LongCycleOrIndependentStations.hpp
layout: document
title: "\u221AN \u500B\u4EE5\u4E0A\u306E\u72EC\u7ACB\u96C6\u5408\u307E\u305F\u306F\
  \u9577\u3055\u221AN\u4EE5\u4E0A\u306E\u5358\u7D14\u9589\u8DEF\u69CB\u6210"
---

## 問題

単純連結無向グラフで、頂点数の平方根切上げ個の独立頂点か、それ以上の長さの単純閉路を求める。

## API

`find(n,edges)`。$N\ge5$ の単純連結無向グラフ。`Result{cycle,vertices}` のフラグが真なら閉路、偽なら独立集合。

## 計算量

重複辺検査を含め時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

DFS の非木辺は祖先・子孫を結ぶ。深さの差が $K-1$ 以上なら必要長の閉路が作れる。なければ帰りがけ順の頂点を選び、その隣を除く。残る隣は距離 $K-2$ 以内の祖先だけなので、一回の選択で消えるのは高々 $K-1$ 点。$N>(K-1)^2$ なので $K$ 点を選べる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LongCycleOrIndependentStations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=LongCycleOrIndependentStations::find(5,{{0,1},{0,2},{0,3},{0,4}});
    assert(!r.cycle && r.vertices.size()==3);
}
~~~
{% endraw %}
