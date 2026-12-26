---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_04.cpp
    title: tests/sequence_transport/batch2_04.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_04.cpp
    title: tests/sequence_transport/official2_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RouteOrderedTrade.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RouteOrderedTrade.hpp
  bundledCode: "#line 2 \"daily/algorithm/RouteOrderedTrade.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RouteOrderedTrade.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/RouteOrderedTrade.hpp\"\
    \n#include <optional>\n#include <tuple>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::tuple<std::int64_t,int,int>> route_ordered_trade(std::span<const\
    \ std::int32_t> prices,std::span<const std::pair<int,int>> roads){\n    using\
    \ namespace transport_detail;int n=size(prices.size());std::vector<std::vector<int>>g(n);for(auto\
    \ [u,v]:roads){check(u>=0&&u<v&&v<n);g[u].push_back(v);}\n    std::vector<int>buy(n,-1);using\
    \ A=std::tuple<std::int64_t,int,int>;std::optional<A>ans;\n    auto better=[&](int\
    \ u,int v){return v<0||std::pair{prices[u],u}<std::pair{prices[v],v};};\n    for(int\
    \ u=0;u<n;++u){int b=buy[u];if(b>=0){A cur{std::int64_t(prices[u])-prices[b],-b,-u};if(!ans||cur>*ans)ans=cur;}\n\
    \        if(better(u,b))b=u;\n        for(int v:g[u])if(better(b,buy[v]))buy[v]=b;}\n\
    \    if(ans){std::get<1>(*ans)=-std::get<1>(*ans);std::get<2>(*ans)=-std::get<2>(*ans);}return\
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RouteOrderedTrade.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RouteOrderedTrade.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <tuple>\n\
    #include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::tuple<std::int64_t,int,int>>\
    \ route_ordered_trade(std::span<const std::int32_t> prices,std::span<const std::pair<int,int>>\
    \ roads){\n    using namespace transport_detail;int n=size(prices.size());std::vector<std::vector<int>>g(n);for(auto\
    \ [u,v]:roads){check(u>=0&&u<v&&v<n);g[u].push_back(v);}\n    std::vector<int>buy(n,-1);using\
    \ A=std::tuple<std::int64_t,int,int>;std::optional<A>ans;\n    auto better=[&](int\
    \ u,int v){return v<0||std::pair{prices[u],u}<std::pair{prices[v],v};};\n    for(int\
    \ u=0;u<n;++u){int b=buy[u];if(b>=0){A cur{std::int64_t(prices[u])-prices[b],-b,-u};if(!ans||cur>*ans)ans=cur;}\n\
    \        if(better(u,b))b=u;\n        for(int v:g[u])if(better(b,buy[v]))buy[v]=b;}\n\
    \    if(ans){std::get<1>(*ans)=-std::get<1>(*ans);std::get<2>(*ans)=-std::get<2>(*ans);}return\
    \ ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RouteOrderedTrade.hpp
  requiredBy:
  - tests/sequence_transport/batch2_04.cpp
  - tests/sequence_transport/official2_04.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RouteOrderedTrade.hpp
layout: document
title: "\u524D\u5411\u304D\u8857\u9053\u3067\u79FB\u52D5\u524D\u5F8C\u306B\u4E00\u5EA6\
  \u305A\u3064\u53D6\u5F15\u3059\u308B\u3068\u304D\u306E\u6700\u5927\u5DEE\u76CA"
---

## 問題

番号が増加する道を少なくとも一度通り、先の街で購入し後の街で売却する最大差益とその二地点。

## API

`route_ordered_trade(prices,roads)`。全辺 `(u,v)` に対し $0\le u<v<N$。少なくとも一道路を通る売買の `(利益,買う都市,売る都市)` を返す。同率は購入都市、売却都市の順に小さい方。道がなければ `nullopt`。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

都市を番号順に処理すると、そこから買わずに到着した場合の最安購入元を、すべての先行都市から既に受け取っている。そこで売る候補を評価してから、今買う候補も足して次の都市へ伝える。負の利益も有効な取引として扱う。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RouteOrderedTrade.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>p{7,3,1};std::vector<std::pair<int,int>>e{{0,2},{1,2}};
    assert(std::get<0>(*route_ordered_trade(p,e))==-2);
}
~~~
{% endraw %}
