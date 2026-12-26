---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportHopMatrix.hpp
    title: daily/algorithm/detail/TransportHopMatrix.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_13.cpp
    title: tests/sequence_transport/batch2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_13.cpp
    title: tests/sequence_transport/official2_13.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FourCityWorldTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourCityWorldTour.hpp
  bundledCode: "#line 2 \"daily/algorithm/FourCityWorldTour.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FourCityWorldTour.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportHopMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportHopMatrix.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportHopMatrix.hpp\"\
    \n#include <utility>\nnamespace eez::daily::transport_detail {\ninline std::vector<std::vector<int>>\
    \ hop_matrix(int n,const std::vector<std::pair<int,int>>&arcs,bool directed,std::size_t\
    \ max_cells){\n    check(n>=0);if(n&&std::size_t(n)>max_cells/std::size_t(n))throw\
    \ std::length_error(\"hop matrix cells\");\n    std::vector<std::vector<int>>g(n),d(n,std::vector<int>(n,-1));for(auto[a,b]:arcs){check(a>=0&&a<n&&b>=0&&b<n);g[a].push_back(b);if(!directed)g[b].push_back(a);}\n\
    \    for(int s=0;s<n;++s){auto&r=d[s];std::vector<int>q{s};r[s]=0;for(std::size_t\
    \ i=0;i<q.size();++i)for(int w:g[q[i]])if(r[w]<0){r[w]=r[q[i]]+1;q.push_back(w);}}\n\
    \    return d;\n}\n}\n#line 4 \"daily/algorithm/FourCityWorldTour.hpp\"\n#include\
    \ <array>\n#include <optional>\n\nnamespace eez::daily {\nstruct WorldTourFour{std::int64_t\
    \ length;std::array<int,4>cities;};\ninline std::optional<WorldTourFour> four_city_world_tour(int\
    \ n,const std::vector<std::pair<int,int>>&arc,std::size_t max_cells=12000000){\n\
    \    using namespace transport_detail;auto d=hop_matrix(n,arc,true,max_cells);std::vector<std::array<int,3>>in(n,{-1,-1,-1}),out=in;\n\
    \    auto keep=[](auto&best,int fresh,auto score){for(int&z:best)if(z<0||score(fresh)>score(z)){std::swap(z,fresh);if(fresh<0)break;}};\n\
    \    for(int u=0;u<n;++u)for(int v=0;v<n;++v)if(u!=v&&d[u][v]>=0){keep(in[v],u,[&](int\
    \ x){return d[x][v];});keep(out[u],v,[&](int x){return d[u][x];});}\n    std::optional<WorldTourFour>best;for(int\
    \ b=0;b<n;++b)for(int c=0;c<n;++c)if(b!=c&&d[b][c]>=0){\n        for(int a:in[b])if(a>=0&&a!=c)for(int\
    \ x:out[c])if(x>=0&&x!=a&&x!=b){auto len=std::int64_t(d[a][b])+d[b][c]+d[c][x];\n\
    \            if(!best||best->length<len)best=WorldTourFour{len,{a,b,c,x}};}}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourCityWorldTour.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FourCityWorldTour.hpp.html\n\
    #include \"detail/TransportHopMatrix.hpp\"\n#include <array>\n#include <optional>\n\
    \nnamespace eez::daily {\nstruct WorldTourFour{std::int64_t length;std::array<int,4>cities;};\n\
    inline std::optional<WorldTourFour> four_city_world_tour(int n,const std::vector<std::pair<int,int>>&arc,std::size_t\
    \ max_cells=12000000){\n    using namespace transport_detail;auto d=hop_matrix(n,arc,true,max_cells);std::vector<std::array<int,3>>in(n,{-1,-1,-1}),out=in;\n\
    \    auto keep=[](auto&best,int fresh,auto score){for(int&z:best)if(z<0||score(fresh)>score(z)){std::swap(z,fresh);if(fresh<0)break;}};\n\
    \    for(int u=0;u<n;++u)for(int v=0;v<n;++v)if(u!=v&&d[u][v]>=0){keep(in[v],u,[&](int\
    \ x){return d[x][v];});keep(out[u],v,[&](int x){return d[u][x];});}\n    std::optional<WorldTourFour>best;for(int\
    \ b=0;b<n;++b)for(int c=0;c<n;++c)if(b!=c&&d[b][c]>=0){\n        for(int a:in[b])if(a>=0&&a!=c)for(int\
    \ x:out[c])if(x>=0&&x!=a&&x!=b){auto len=std::int64_t(d[a][b])+d[b][c]+d[c][x];\n\
    \            if(!best||best->length<len)best=WorldTourFour{len,{a,b,c,x}};}}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportHopMatrix.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FourCityWorldTour.hpp
  requiredBy:
  - tests/sequence_transport/official2_13.cpp
  - tests/sequence_transport/batch2_13.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FourCityWorldTour.hpp
layout: document
title: "\u4E92\u3044\u306B\u7570\u306A\u308B\u56DB\u90FD\u5E02\u3092\u9806\u306B\u7D50\
  \u3076\u6700\u77ED\u8DDD\u96E2\u306E\u5408\u8A08\u3092\u6700\u5927\u306B\u3059\u308B"
---

## 問題

有向道路の距離を最短通行本数とし、到達可能な四つの相異なる都市の旅程で三つの区間距離の合計を最大化する。

## API

`four_city_world_tour(n, arcs, max_cells=12000000)`。`optional<WorldTourFour>` の `.cities` は順に訪問する四都市、`.length` は三つの最短距離の合計。始終点の選択は自由。指定の四都市が異なれば、各区間途中の都市が別区間と重複してもよい。

## 計算量

$N$ 都市・$M$ 有向道路で時間 $O(N(N+M))$、空間 $O(N^2+M)$。距離表のセル上限超過は例外。

## なぜ正しいか

全都市から BFS して二点間距離を得る。二つの中間都市 $b,c$ を固定すると、始点 $a$ は $b$ の遠い到着元から、終点 $d$ は $c$ の遠い行先から選べる。$b$ 自身を除いた始点候補で使えないのは $c,d$ の高々二つなので上位三つで十分。終点も同様。各中間対についてこの高々 9 組を比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FourCityWorldTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=four_city_world_tour(4,{{0,1},{1,2},{2,3}});
    assert(r && r->length==3 && r->cities[0]==0);
}
~~~
{% endraw %}
