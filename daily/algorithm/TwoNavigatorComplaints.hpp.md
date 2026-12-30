---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_02.cpp
    title: tests/sequence_transport/batch2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoNavigatorComplaints.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoNavigatorComplaints.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoNavigatorComplaints.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoNavigatorComplaints.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TwoNavigatorComplaints.hpp\"\
    \n#include <functional>\n#include <queue>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct NavigatorRoad{int u,v;std::uint32_t a,b;};\ninline int two_navigator_complaints(int\
    \ n,std::span<const NavigatorRoad> roads,int s,int t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);size(roads.size());\n\
    \    std::vector<std::vector<int>> out(n),back(n);int id=0;\n    for(auto [u,v,a,b]:roads){check(u>=0&&u<n&&v>=0&&v<n&&a>0&&b>0);out[u].push_back(id);back[v].push_back(id++);}\n\
    \    constexpr U inf=std::numeric_limits<U>::max();\n    auto sp=[&](const auto&\
    \ adj,int source,bool reverse,auto weight){\n        using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<>>\
    \ q;\n        std::vector<U> d(n,inf);d[source]=0;q.emplace(0,source);\n     \
    \   while(!q.empty()){auto [x,u]=q.top();q.pop();if(d[u]!=x)continue;\n      \
    \      for(int j:adj[u]){auto e=roads[j];int v=reverse?e.u:e.v;U y=x+weight(e);\n\
    \                if(y<d[v]){d[v]=y;q.emplace(y,v);}}\n        }return d;\n   \
    \ };\n    auto a=sp(back,t,true,[](auto e){return e.a;});\n    if(a[s]==inf)return\
    \ -1;\n    auto b=sp(back,t,true,[](auto e){return e.b;});\n    auto d=sp(out,s,false,[&](auto\
    \ e){\n        if(a[e.v]==inf)return 2;\n        return int(a[e.u]!=a[e.v]+e.a)+int(b[e.u]!=b[e.v]+e.b);\n\
    \    });\n    if(d[t]>static_cast<U>(std::numeric_limits<int>::max()))throw std::overflow_error(\"\
    navigation penalties\");\n    return static_cast<int>(d[t]);\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoNavigatorComplaints.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoNavigatorComplaints.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <queue>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct NavigatorRoad{int u,v;std::uint32_t\
    \ a,b;};\ninline int two_navigator_complaints(int n,std::span<const NavigatorRoad>\
    \ roads,int s,int t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);size(roads.size());\n\
    \    std::vector<std::vector<int>> out(n),back(n);int id=0;\n    for(auto [u,v,a,b]:roads){check(u>=0&&u<n&&v>=0&&v<n&&a>0&&b>0);out[u].push_back(id);back[v].push_back(id++);}\n\
    \    constexpr U inf=std::numeric_limits<U>::max();\n    auto sp=[&](const auto&\
    \ adj,int source,bool reverse,auto weight){\n        using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<>>\
    \ q;\n        std::vector<U> d(n,inf);d[source]=0;q.emplace(0,source);\n     \
    \   while(!q.empty()){auto [x,u]=q.top();q.pop();if(d[u]!=x)continue;\n      \
    \      for(int j:adj[u]){auto e=roads[j];int v=reverse?e.u:e.v;U y=x+weight(e);\n\
    \                if(y<d[v]){d[v]=y;q.emplace(y,v);}}\n        }return d;\n   \
    \ };\n    auto a=sp(back,t,true,[](auto e){return e.a;});\n    if(a[s]==inf)return\
    \ -1;\n    auto b=sp(back,t,true,[](auto e){return e.b;});\n    auto d=sp(out,s,false,[&](auto\
    \ e){\n        if(a[e.v]==inf)return 2;\n        return int(a[e.u]!=a[e.v]+e.a)+int(b[e.u]!=b[e.v]+e.b);\n\
    \    });\n    if(d[t]>static_cast<U>(std::numeric_limits<int>::max()))throw std::overflow_error(\"\
    navigation penalties\");\n    return static_cast<int>(d[t]);\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TwoNavigatorComplaints.hpp
  requiredBy:
  - tests/sequence_transport/batch2_02.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoNavigatorComplaints.hpp
layout: document
title: "\u4E8C\u3064\u306E\u8FBA\u8CBB\u7528\u4F53\u7CFB\u306E\u6700\u77ED\u8DEF\u304B\
  \u3089\u306E\u9038\u8131\u6570\u5408\u8A08\u306E\u6700\u77ED\u8DEF"
---

## 問題

各有向辺には二種類の費用がある。それぞれの費用で見て、現在の頂点から終点への最短路に含まれない辺を選ぶと逸脱数を 1 増やす。 二体系の逸脱数合計の最小値を求める。

## API

`two_navigator_complaints(n,roads,s,t)` は警告数、到達不能は −1。`NavigatorRoad{u,v,a,b}` は有向で、各費用は正の32ビット値。最短路が複数あるとき、そのいずれかに続ける辺なら警告なし。

## 計算量

$O(N+M\log M)$ 時間、$O(N+M)$ 領域。

## なぜ正しいか

各案内別に終点から逆グラフで最短距離を求める。$u\to v$ がその案内で採用可能なのは $d(u)=w(u,v)+d(v)$ の時に限る。各辺の違反数は0・1・2の静的重みになり、残りは前向き最短路でよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoNavigatorComplaints.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<NavigatorRoad> r{{0,1,2,5},{0,2,3,1},{2,1,1,1}};
    assert(two_navigator_complaints(3,r,0,1)==1);
}
~~~
{% endraw %}
