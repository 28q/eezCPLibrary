---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_32.cpp
    title: tests/sequence_transport/batch2_32.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_32.cpp
    title: tests/sequence_transport/official2_32.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalHubSpanningCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalHubSpanningCost.hpp
  bundledCode: "#line 2 \"daily/algorithm/IntervalHubSpanningCost.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalHubSpanningCost.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/IntervalHubSpanningCost.hpp\"\
    \n#include <set>\n#include <optional>\n\nnamespace eez::daily {\nstruct IntervalHubSpanningCost\
    \ {\n    using U=std::uint64_t;struct Hub{int left,right;std::uint32_t price;};\n\
    \    static std::optional<U> minimum(int n,std::span<const Hub> hubs){\n     \
    \   using namespace transport_detail;check(n>0);(void)size(hubs.size());std::vector<Hub>a(hubs.begin(),hubs.end());\n\
    \        for(auto h:a)check(0<=h.left&&h.left<=h.right&&h.right<n);\n        std::sort(a.begin(),a.end(),[](auto\
    \ x,auto y){return x.price<y.price;});\n        std::set<int> boundaries;for(int\
    \ i=1;i<n;++i)boundaries.emplace_hint(boundaries.end(),i);\n        U sum=0;for(auto\
    \ h:a){sum=add(sum,h.price);for(auto it=boundaries.upper_bound(h.left);it!=boundaries.end()&&*it<=h.right;){sum=add(sum,h.price);it=boundaries.erase(it);}}\n\
    \        if(!boundaries.empty())return {};\n        return sum;\n    }\n};\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalHubSpanningCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalHubSpanningCost.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <set>\n#include <optional>\n\n\
    namespace eez::daily {\nstruct IntervalHubSpanningCost {\n    using U=std::uint64_t;struct\
    \ Hub{int left,right;std::uint32_t price;};\n    static std::optional<U> minimum(int\
    \ n,std::span<const Hub> hubs){\n        using namespace transport_detail;check(n>0);(void)size(hubs.size());std::vector<Hub>a(hubs.begin(),hubs.end());\n\
    \        for(auto h:a)check(0<=h.left&&h.left<=h.right&&h.right<n);\n        std::sort(a.begin(),a.end(),[](auto\
    \ x,auto y){return x.price<y.price;});\n        std::set<int> boundaries;for(int\
    \ i=1;i<n;++i)boundaries.emplace_hint(boundaries.end(),i);\n        U sum=0;for(auto\
    \ h:a){sum=add(sum,h.price);for(auto it=boundaries.upper_bound(h.left);it!=boundaries.end()&&*it<=h.right;){sum=add(sum,h.price);it=boundaries.erase(it);}}\n\
    \        if(!boundaries.empty())return {};\n        return sum;\n    }\n};\n}\
    \ // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/IntervalHubSpanningCost.hpp
  requiredBy:
  - tests/sequence_transport/batch2_32.cpp
  - tests/sequence_transport/official2_32.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IntervalHubSpanningCost.hpp
layout: document
title: "\u533A\u9593\u306E\u5168\u9802\u70B9\u3068\u63A5\u7D9A\u3059\u308B\u8FFD\u52A0\
  \u9802\u70B9\u4ED8\u304D\u30B0\u30E9\u30D5\u306E\u6700\u5C0F\u5168\u57DF\u6728"
---

## 問題

並んだ駅と複数の中継駅が与えられる。各中継駅が対応する区間内の全駅へ一定費用で接続できるとき、全駅と全中継駅を結ぶ最小費用を求める。

## API

`minimum(n, hubs)` の `Hub{left,right,price}` は 0 始まり閉区間。各中継駅自身も接続対象。元駅は一駅以上、費用は非負整数。結果は `optional<uint64_t>`。

## 計算量

元駅数 $N$、中継駅数 $Q$ として時間 $O((N+Q)\log(N+Q))$、空間 $O(N+Q)$。

## なぜ正しいか

費用が安い中継駅から Kruskal 法で処理する。既に連結された元駅の成分は連続区間を保つ。新中継駅には最低一本の接続が要り、さらに指定区間の内部に残る成分境界一つごとに一辺必要。それらの境界を集合から消すと各境界は全体を通して一度しか処理しない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IntervalHubSpanningCost.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=IntervalHubSpanningCost;std::vector<P::Hub> h{{0,1,5},{1,2,2}};
    assert(P::minimum(3,h)==14);
}
~~~
{% endraw %}
