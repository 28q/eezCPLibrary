---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_09.cpp
    title: tests/sequence_transport/batch2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_09.cpp
    title: tests/sequence_transport/official2_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TimeBudgetedCityTolls.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimeBudgetedCityTolls.hpp
  bundledCode: "#line 2 \"daily/algorithm/TimeBudgetedCityTolls.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TimeBudgetedCityTolls.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TimeBudgetedCityTolls.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct TimedTollRoad{int\
    \ a,b;std::uint32_t minutes;};\ninline std::optional<std::uint64_t> time_budgeted_city_tolls(const\
    \ std::vector<std::uint32_t>& fee,const std::vector<TimedTollRoad>& roads,\n \
    \   int s,int t,int time_limit,std::size_t max_cells=8000000){\n    using namespace\
    \ transport_detail;int n=size(fee.size());check(s>=0&&s<n&&t>=0&&t<n&&time_limit>=0);std::size_t\
    \ times=std::size_t(time_limit)+1;\n    if(times>max_cells/std::size_t(n))throw\
    \ std::length_error(\"city toll states\");\n    std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);for(auto\
    \ e:roads){\n        check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n&&e.minutes>0);g[e.a].emplace_back(e.b,e.minutes);g[e.b].emplace_back(e.a,e.minutes);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>dp(times*n,hi);dp[s]=fee[s];U\
    \ best=hi;\n    for(std::size_t time=0;time<times;++time){for(int u=0;u<n;++u){auto\
    \ x=dp[time*n+u];if(x==hi)continue;\n        for(auto[v,dt]:g[u])if(dt<times-time){auto&\
    \ a=dp[(time+dt)*n+v];a=std::min(a,x+fee[v]);}}\n        best=std::min(best,dp[time*n+t]);}\n\
    \    if(best==hi)return std::nullopt;\n    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimeBudgetedCityTolls.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TimeBudgetedCityTolls.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct TimedTollRoad{int a,b;std::uint32_t minutes;};\n\
    inline std::optional<std::uint64_t> time_budgeted_city_tolls(const std::vector<std::uint32_t>&\
    \ fee,const std::vector<TimedTollRoad>& roads,\n    int s,int t,int time_limit,std::size_t\
    \ max_cells=8000000){\n    using namespace transport_detail;int n=size(fee.size());check(s>=0&&s<n&&t>=0&&t<n&&time_limit>=0);std::size_t\
    \ times=std::size_t(time_limit)+1;\n    if(times>max_cells/std::size_t(n))throw\
    \ std::length_error(\"city toll states\");\n    std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);for(auto\
    \ e:roads){\n        check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n&&e.minutes>0);g[e.a].emplace_back(e.b,e.minutes);g[e.b].emplace_back(e.a,e.minutes);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>dp(times*n,hi);dp[s]=fee[s];U\
    \ best=hi;\n    for(std::size_t time=0;time<times;++time){for(int u=0;u<n;++u){auto\
    \ x=dp[time*n+u];if(x==hi)continue;\n        for(auto[v,dt]:g[u])if(dt<times-time){auto&\
    \ a=dp[(time+dt)*n+v];a=std::min(a,x+fee[v]);}}\n        best=std::min(best,dp[time*n+t]);}\n\
    \    if(best==hi)return std::nullopt;\n    return best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TimeBudgetedCityTolls.hpp
  requiredBy:
  - tests/sequence_transport/official2_09.cpp
  - tests/sequence_transport/batch2_09.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TimeBudgetedCityTolls.hpp
layout: document
title: "\u5236\u9650\u6642\u9593\u5185\u306B\u901A\u904E\u90FD\u5E02\u6599\u91D1\u304C\
  \u6700\u5C0F\u3068\u306A\u308B\u65C5\u7A0B\u3092\u9078\u3076"
---

## 問題

移動時間のある無向道路と都市別の訪問料金、到着制限時間から両端を含む最安の旅費を求める。

## API

`time_budgeted_city_tolls(fee, roads, s, t, time_limit, max_cells=8000000)`。`TimedTollRoad{a,b,minutes}` の時間は正。出発都市・到着都市を含み、再訪問時も `uint32_t` の都市料金を払う。上限セル数を超えれば `length_error`。

## 計算量

制限時間 $T$、$N$ 都市、$M$ 道路に対し時間 $O((T+1)(N+M))$、空間 $O((T+1)N+M)$。$T=0$ を許す。

## なぜ正しいか

ちょうど時刻 $t$ に各都市へ入る最安値を保持する。道路の時間は正なので、すべての遷移はより後の時刻にのみ届く。出発都市自身の料金から始め、到着都市の料金を遷移ごとに足し、終点で時刻の上限までの最小値を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TimeBudgetedCityTolls.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(time_budgeted_city_tolls({4,2,7},{{0,1,2},{1,2,2},{0,2,8}},0,2,4)==13);
}
~~~
{% endraw %}
