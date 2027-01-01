---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_03.cpp
    title: tests/sequence_transport/batch2_03.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_03.cpp
    title: tests/sequence_transport/official2_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DownhillEnjoymentTrip.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DownhillEnjoymentTrip.hpp
  bundledCode: "#line 2 \"daily/algorithm/DownhillEnjoymentTrip.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DownhillEnjoymentTrip.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DownhillEnjoymentTrip.hpp\"\
    \n#include <functional>\n#include <queue>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::int64_t,int> best_downhill_trip(std::span<const std::int32_t>\
    \ h,std::span<const std::pair<int,int>> roads,int start){\n    using namespace\
    \ transport_detail;int n=size(h.size());check(start>=0&&start<n);\n    std::vector<std::vector<int>>g(n);for(auto\
    \ [u,v]:roads){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);g[v].push_back(u);}\n\
    \    using I=std::int64_t;using P=std::pair<I,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;\n\
    \    std::vector<I>d(n,std::numeric_limits<I>::max());d[start]=0;q.emplace(0,start);\n\
    \    while(!q.empty()){auto [x,u]=q.top();q.pop();if(d[u]!=x)continue;for(int\
    \ v:g[u]){I step=std::max<I>(0,I(h[v])-h[u]);\n        if(x+step<d[v]){d[v]=x+step;q.emplace(d[v],v);}}}\n\
    \    P ans{0,start};for(int v=0;v<n;++v)if(d[v]!=std::numeric_limits<I>::max()){\n\
    \        I score=I(h[start])-h[v]-d[v];if(score>ans.first||(score==ans.first&&v<ans.second))ans={score,v};}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DownhillEnjoymentTrip.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DownhillEnjoymentTrip.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <queue>\n\
    #include <utility>\n\nnamespace eez::daily {\ninline std::pair<std::int64_t,int>\
    \ best_downhill_trip(std::span<const std::int32_t> h,std::span<const std::pair<int,int>>\
    \ roads,int start){\n    using namespace transport_detail;int n=size(h.size());check(start>=0&&start<n);\n\
    \    std::vector<std::vector<int>>g(n);for(auto [u,v]:roads){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);g[v].push_back(u);}\n\
    \    using I=std::int64_t;using P=std::pair<I,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;\n\
    \    std::vector<I>d(n,std::numeric_limits<I>::max());d[start]=0;q.emplace(0,start);\n\
    \    while(!q.empty()){auto [x,u]=q.top();q.pop();if(d[u]!=x)continue;for(int\
    \ v:g[u]){I step=std::max<I>(0,I(h[v])-h[u]);\n        if(x+step<d[v]){d[v]=x+step;q.emplace(d[v],v);}}}\n\
    \    P ans{0,start};for(int v=0;v<n;++v)if(d[v]!=std::numeric_limits<I>::max()){\n\
    \        I score=I(h[start])-h[v]-d[v];if(score>ans.first||(score==ans.first&&v<ans.second))ans={score,v};}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DownhillEnjoymentTrip.hpp
  requiredBy:
  - tests/sequence_transport/batch2_03.cpp
  - tests/sequence_transport/official2_03.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DownhillEnjoymentTrip.hpp
layout: document
title: "\u4E0A\u6607\u3068\u4E0B\u964D\u306E\u8FBA\u8A55\u4FA1\u304C\u7570\u306A\u308B\
  \u30B0\u30E9\u30D5\u3067\u6700\u5927\u5F97\u70B9\u306E\u7D42\u70B9\u3092\u9078\u629E"
---

## 問題

任意地点で終了可能。下りは標高差だけ得、上りはその倍失う移動の最大得点。

## API

`best_downhill_trip(height,roads,start)` は `(最大満足度, 最小番号の最適終了点)`。標高は `int32_t`、道は無向、移動しなくてもよい。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

経路上の獲得点は始点と終点の標高差から上り区間の標高差の総和を引いたものである。後者の各辺寄与は非負なので、通常の最短路で各終点の最適値を得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DownhillEnjoymentTrip.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>h{10,12,0};std::vector<std::pair<int,int>>e{{0,1},{1,2}};
    assert(best_downhill_trip(h,e,0).first==8);
}
~~~
{% endraw %}
