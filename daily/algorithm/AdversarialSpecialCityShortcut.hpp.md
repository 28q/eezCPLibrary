---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_11.cpp
    title: tests/sequence_transport/batch2_11.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_11.cpp
    title: tests/sequence_transport/official2_11.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialSpecialCityShortcut.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialSpecialCityShortcut.hpp
  bundledCode: "#line 2 \"daily/algorithm/AdversarialSpecialCityShortcut.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialSpecialCityShortcut.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/AdversarialSpecialCityShortcut.hpp\"\
    \n#include <queue>\n#include <utility>\n\nnamespace eez::daily {\nstruct SpecialCityRoad{int\
    \ distance,a,b;};\ninline SpecialCityRoad adversarial_special_city_shortcut(int\
    \ n,const std::vector<std::pair<int,int>>&roads,std::vector<int>special,int s,int\
    \ t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n&&special.size()>=2);std::vector<bool>seen(n);\n\
    \    for(int v:special){check(v>=0&&v<n&&!seen[v]);seen[v]=true;}std::vector<std::vector<int>>g(n);for(auto[a,b]:roads){\n\
    \        check(a>=0&&a<n&&b>=0&&b<n);g[a].push_back(b);g[b].push_back(a);}\n \
    \   auto bfs=[&](int st){std::vector<int>d(n,-1),q{st};d[st]=0;for(std::size_t\
    \ i=0;i<q.size();++i)for(int u:g[q[i]])if(d[u]<0){d[u]=d[q[i]]+1;q.push_back(u);}return\
    \ d;};\n    auto a=bfs(s),b=bfs(t);for(int x:a)check(x>=0);\n    std::sort(special.begin(),special.end(),[&](int\
    \ x,int y){int dx=a[x]-b[x],dy=a[y]-b[y];return dx!=dy?dx<dy:x<y;});\n    int\
    \ top=special[0];SpecialCityRoad out{-1,-1,-1};for(std::size_t i=1;i<special.size();++i){int\
    \ v=special[i];int val=static_cast<int>(std::min<std::int64_t>(a[t],std::int64_t(a[top])+1+b[v]));\n\
    \        if(val>out.distance)out={val,top,v};\n        if(a[v]>a[top])top=v;}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialSpecialCityShortcut.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialSpecialCityShortcut.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <queue>\n#include <utility>\n\n\
    namespace eez::daily {\nstruct SpecialCityRoad{int distance,a,b;};\ninline SpecialCityRoad\
    \ adversarial_special_city_shortcut(int n,const std::vector<std::pair<int,int>>&roads,std::vector<int>special,int\
    \ s,int t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n&&special.size()>=2);std::vector<bool>seen(n);\n\
    \    for(int v:special){check(v>=0&&v<n&&!seen[v]);seen[v]=true;}std::vector<std::vector<int>>g(n);for(auto[a,b]:roads){\n\
    \        check(a>=0&&a<n&&b>=0&&b<n);g[a].push_back(b);g[b].push_back(a);}\n \
    \   auto bfs=[&](int st){std::vector<int>d(n,-1),q{st};d[st]=0;for(std::size_t\
    \ i=0;i<q.size();++i)for(int u:g[q[i]])if(d[u]<0){d[u]=d[q[i]]+1;q.push_back(u);}return\
    \ d;};\n    auto a=bfs(s),b=bfs(t);for(int x:a)check(x>=0);\n    std::sort(special.begin(),special.end(),[&](int\
    \ x,int y){int dx=a[x]-b[x],dy=a[y]-b[y];return dx!=dy?dx<dy:x<y;});\n    int\
    \ top=special[0];SpecialCityRoad out{-1,-1,-1};for(std::size_t i=1;i<special.size();++i){int\
    \ v=special[i];int val=static_cast<int>(std::min<std::int64_t>(a[t],std::int64_t(a[top])+1+b[v]));\n\
    \        if(val>out.distance)out={val,top,v};\n        if(a[v]>a[top])top=v;}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AdversarialSpecialCityShortcut.hpp
  requiredBy:
  - tests/sequence_transport/batch2_11.cpp
  - tests/sequence_transport/official2_11.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdversarialSpecialCityShortcut.hpp
layout: document
title: "\u6307\u5B9A\u90FD\u5E02\u540C\u58EB\u306B\u4E00\u672C\u65B0\u8A2D\u3057\u305F\
  \u3042\u3068\u306E\u6700\u77ED\u8DDD\u96E2\u3092\u3067\u304D\u308B\u3060\u3051\u9577\
  \u304F\u4FDD\u3064"
---

## 問題

二つの特別都市の間に必ず無重み辺を新設する。新設後の始点終点間最短距離が最大になる接続と距離を返す。

## API

`adversarial_special_city_shortcut(n, roads, special, s, t)`。無向連結グラフ、相異なる特別都市を二つ以上要する。既存辺と同じ両端への追加を許す。返り値は `SpecialCityRoad{distance,a,b}`。

## 計算量

$M$ 道路、$K$ 特別都市に対して時間 $O(N+M+K\log K)$、空間 $O(N+M+K)$。

## なぜ正しいか

始点・終点からの距離 $a_v,b_v$ を BFS で求める。特別都市を $a_v-b_v$ の昇順に並べると、先にある $u$ と後の $v$ を新設道路で結んで通る最短候補は $a_u+1+b_v$ で、反対向き以下になる。各 $v$ で既出 $a_u$ の最大値を使い、元の最短距離との小さい方が最大になる組を返せばよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AdversarialSpecialCityShortcut.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=adversarial_special_city_shortcut(5,{{0,1},{1,2},{2,3},{3,4}},{0,2,3},0,4);
    assert(r.distance==4);
}
~~~
{% endraw %}
