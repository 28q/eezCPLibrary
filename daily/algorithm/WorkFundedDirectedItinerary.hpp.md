---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_35.cpp
    title: tests/sequence_transport/batch2_35.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_35.cpp
    title: tests/sequence_transport/official2_35.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WorkFundedDirectedItinerary.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WorkFundedDirectedItinerary.hpp
  bundledCode: "#line 2 \"daily/algorithm/WorkFundedDirectedItinerary.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WorkFundedDirectedItinerary.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/WorkFundedDirectedItinerary.hpp\"\
    \n#include <optional>\n#include <queue>\n#include <tuple>\n#include <functional>\n\
    \nnamespace eez::daily {\nstruct WorkFundedDirectedItinerary {\n    using I=std::int64_t;struct\
    \ Flight{int from,to;std::uint32_t fare;};\n    static std::optional<I> minimum(std::span<const\
    \ std::uint32_t> pay,std::span<const Flight> flights,int s,int t,std::uint32_t\
    \ initial){\n        using namespace transport_detail;int n=size(pay.size());check(0<=s&&s<n&&0<=t&&t<n);for(auto\
    \ w:pay)check(w>0);std::vector<std::vector<Flight>>g(n);\n        for(auto f:flights){check(0<=f.from&&f.from<n&&0<=f.to&&f.to<n);g[f.from].push_back(f);}\n\
    \        using Label=std::pair<I,I>;using Item=std::tuple<I,I,int,int>;const Label\
    \ inf{std::numeric_limits<I>::max(),0};\n        std::vector<std::vector<Label>>dist(n,std::vector<Label>(n,inf));std::priority_queue<Item,std::vector<Item>,std::greater<Item>>q;\n\
    \        dist[s][s]={0,-I(initial)};q.emplace(0,-I(initial),s,s);\n        while(!q.empty()){auto[worked,neg,u,rich]=q.top();q.pop();if(dist[u][rich]!=Label{worked,neg})continue;if(u==t)return\
    \ worked;\n            I rate=pay[rich],money=-neg;for(auto f:g[u]){I need=std::max<I>(0,I(f.fare)-money),extra=need/rate+(need%rate!=0);int\
    \ h=pay[f.to]>pay[rich]?f.to:rich;\n                Label alt{worked+extra,-(money+extra*rate-f.fare)};if(alt<dist[f.to][h]){dist[f.to][h]=alt;q.emplace(alt.first,alt.second,f.to,h);}}}\n\
    \        return {};\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WorkFundedDirectedItinerary.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WorkFundedDirectedItinerary.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <queue>\n\
    #include <tuple>\n#include <functional>\n\nnamespace eez::daily {\nstruct WorkFundedDirectedItinerary\
    \ {\n    using I=std::int64_t;struct Flight{int from,to;std::uint32_t fare;};\n\
    \    static std::optional<I> minimum(std::span<const std::uint32_t> pay,std::span<const\
    \ Flight> flights,int s,int t,std::uint32_t initial){\n        using namespace\
    \ transport_detail;int n=size(pay.size());check(0<=s&&s<n&&0<=t&&t<n);for(auto\
    \ w:pay)check(w>0);std::vector<std::vector<Flight>>g(n);\n        for(auto f:flights){check(0<=f.from&&f.from<n&&0<=f.to&&f.to<n);g[f.from].push_back(f);}\n\
    \        using Label=std::pair<I,I>;using Item=std::tuple<I,I,int,int>;const Label\
    \ inf{std::numeric_limits<I>::max(),0};\n        std::vector<std::vector<Label>>dist(n,std::vector<Label>(n,inf));std::priority_queue<Item,std::vector<Item>,std::greater<Item>>q;\n\
    \        dist[s][s]={0,-I(initial)};q.emplace(0,-I(initial),s,s);\n        while(!q.empty()){auto[worked,neg,u,rich]=q.top();q.pop();if(dist[u][rich]!=Label{worked,neg})continue;if(u==t)return\
    \ worked;\n            I rate=pay[rich],money=-neg;for(auto f:g[u]){I need=std::max<I>(0,I(f.fare)-money),extra=need/rate+(need%rate!=0);int\
    \ h=pay[f.to]>pay[rich]?f.to:rich;\n                Label alt{worked+extra,-(money+extra*rate-f.fare)};if(alt<dist[f.to][h]){dist[f.to][h]=alt;q.emplace(alt.first,alt.second,f.to,h);}}}\n\
    \        return {};\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/WorkFundedDirectedItinerary.hpp
  requiredBy:
  - tests/sequence_transport/official2_35.cpp
  - tests/sequence_transport/batch2_35.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WorkFundedDirectedItinerary.hpp
layout: document
title: "\u9802\u70B9\u3067\u4E00\u5B9A\u91CF\u3092\u81EA\u7531\u52A0\u7B97\u30FB\u8FBA\
  \u3067\u6B8B\u91CF\u3092\u6D88\u8CBB\u3059\u308B\u6700\u5C11\u52A0\u7B97\u56DE\u6570\
  \u7D4C\u8DEF"
---

## 問題

各駅の一回当たりの収入、片道の運賃、初期所持金が与えられる。今いる駅で何度でも働けるとき、指定した二駅間を移動するのに必要な最少勤務回数を求める。

## API

`minimum(pay, flights, source, target, initial)`。駅ごとの正の勤務収入、`Flight{from,to,fare}` を渡す。金額は非負 32 ビット。状態数が $N^2$ のため小中規模の網向け。

## 計算量

時間 $O((N^2+NM)\log(N+M))$、状態表 $O(N^2)$、道路・優先キューを含む空間 $O(N^2+NM)$。

## なぜ正しいか

通過した駅で過去に必要なだけ働いたことにできるため、運賃不足分は既訪最大収入の駅で補うのが最適。現在駅とその最高収入駅を状態にし、必要な分だけ事後計上する。少ない勤務回数を優先し、同数なら多い所持金を優先する。一回でも働いた状態の余剰は最高収入未満であり、同状態でより少ない回数の解は必要なら一回働いて差を埋められる。勤務なしの遷移では所持金は増えないため、この順の Dijkstra 探索ができる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WorkFundedDirectedItinerary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=WorkFundedDirectedItinerary;std::vector<std::uint32_t>p{2,10,1};std::vector<P::Flight>e{{0,1,3},{1,2,11}};
    assert(P::minimum(p,e,0,2,0)==3);
}
~~~
{% endraw %}
