---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_39.cpp
    title: tests/sequence_transport/batch2_39.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_39.cpp
    title: tests/sequence_transport/official2_39.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp
  bundledCode: "#line 2 \"daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct BoundedFreeRidesThroughAllowedStops\
    \ {\n    struct Road{int u,v;std::uint32_t length;};\n    static std::optional<std::uint64_t>\
    \ minimum(const std::vector<int>& through,const std::vector<Road>& roads,int s,int\
    \ t,std::uint64_t range,int tickets) {\n        using namespace transport_detail;int\
    \ n=size(through.size());bits(through);check(s>=0&&s<n&&t>=0&&t<n&&tickets>=0);\n\
    \        constexpr U inf=std::numeric_limits<U>::max();std::vector<std::vector<U>>paid(n,std::vector<U>(n,inf));for(int\
    \ i=0;i<n;++i)paid[i][i]=0;\n        for(auto [u,v,w]:roads){check(u>=0&&u<n&&v>=0&&v<n);paid[u][v]=paid[v][u]=std::min(paid[u][v],U(w));}auto\
    \ single=paid;\n        auto step=[&](auto& d,int k){for(int i=0;i<n;++i)if(d[i][k]!=inf)for(int\
    \ j=0;j<n;++j)if(d[k][j]!=inf)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);};\n \
    \       for(int v=0;v<n;++v){step(paid,v);if(through[v])step(single,v);}auto d=paid[s];\n\
    \        for(int k=0;k<std::min(n-1,tickets);++k){auto jumped=d;for(int i=0;i<n;++i)for(int\
    \ j=0;j<n;++j)\n                if(single[i][j]!=inf&&single[i][j]<=range)jumped[j]=std::min(jumped[j],d[i]);\n\
    \            auto next=jumped;for(int i=0;i<n;++i)if(jumped[i]!=inf)for(int j=0;j<n;++j)if(paid[i][j]!=inf)next[j]=std::min(next[j],jumped[i]+paid[i][j]);\n\
    \            if(next==d)break;\n            d.swap(next);}\n        if(d[t]==inf)return\
    \ std::nullopt;\n        return d[t];\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct BoundedFreeRidesThroughAllowedStops {\n    struct Road{int u,v;std::uint32_t\
    \ length;};\n    static std::optional<std::uint64_t> minimum(const std::vector<int>&\
    \ through,const std::vector<Road>& roads,int s,int t,std::uint64_t range,int tickets)\
    \ {\n        using namespace transport_detail;int n=size(through.size());bits(through);check(s>=0&&s<n&&t>=0&&t<n&&tickets>=0);\n\
    \        constexpr U inf=std::numeric_limits<U>::max();std::vector<std::vector<U>>paid(n,std::vector<U>(n,inf));for(int\
    \ i=0;i<n;++i)paid[i][i]=0;\n        for(auto [u,v,w]:roads){check(u>=0&&u<n&&v>=0&&v<n);paid[u][v]=paid[v][u]=std::min(paid[u][v],U(w));}auto\
    \ single=paid;\n        auto step=[&](auto& d,int k){for(int i=0;i<n;++i)if(d[i][k]!=inf)for(int\
    \ j=0;j<n;++j)if(d[k][j]!=inf)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);};\n \
    \       for(int v=0;v<n;++v){step(paid,v);if(through[v])step(single,v);}auto d=paid[s];\n\
    \        for(int k=0;k<std::min(n-1,tickets);++k){auto jumped=d;for(int i=0;i<n;++i)for(int\
    \ j=0;j<n;++j)\n                if(single[i][j]!=inf&&single[i][j]<=range)jumped[j]=std::min(jumped[j],d[i]);\n\
    \            auto next=jumped;for(int i=0;i<n;++i)if(jumped[i]!=inf)for(int j=0;j<n;++j)if(paid[i][j]!=inf)next[j]=std::min(next[j],jumped[i]+paid[i][j]);\n\
    \            if(next==d)break;\n            d.swap(next);}\n        if(d[t]==inf)return\
    \ std::nullopt;\n        return d[t];\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp
  requiredBy:
  - tests/sequence_transport/batch2_39.cpp
  - tests/sequence_transport/official2_39.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp
layout: document
title: "\u901A\u904E\u53EF\u80FD\u9802\u70B9\u30FB\u8DDD\u96E2\u5236\u9650\u4ED8\u304D\
  \u7121\u6599\u9077\u79FB\u56DE\u6570\u4E0A\u9650\u306E\u6700\u77ED\u8DEF"
---

## 問題

道路と、無料移動中に通過してよい中間駅が与えられる。通常は道路長を支払い、一回の距離上限以内の無料移動を高々指定回数使えるとき、最小支払距離を求める。

## API

`BoundedFreeRidesThroughAllowedStops::minimum(through,roads,s,t,range,tickets)`。`through[v]` は無料区間の中間駅にできるかを表す 0/1 値。どの駅も無料区間の端点にできる。通常移動は制限なし。`Road{u,v,length}` は無向、長さは `uint32_t`。

## 計算量

$K=\min(\text{tickets},N-1)$ として時間 $O(N^3+KN^2+M)$、空間 $O(N^2)$。

## なぜ正しいか

中間駅を制限した全対最短路が上限内の駅対はパス一枚で結べる。通常の全対最短路も別に求める。前段の到達費用から無料区間一本、さらに有料区間を任意に加えて更新する。すべて非負なので、無料・有料区間の端点列に繰り返しがあればその間を落とせる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using F=BoundedFreeRidesThroughAllowedStops;
    std::vector<int> allow{0,1,0};
    std::vector<F::Road> r{{0,1,2},{1,2,2}};
    assert(F::minimum(allow,r,0,2,4,1)==0);
}
~~~
{% endraw %}
