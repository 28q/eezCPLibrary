---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_01.cpp
    title: tests/sequence_transport/batch2_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CalendarRidePasses.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CalendarRidePasses.hpp
  bundledCode: "#line 2 \"daily/algorithm/CalendarRidePasses.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CalendarRidePasses.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/CalendarRidePasses.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct CalendarRidePlan {std::int64_t\
    \ cost;std::vector<std::pair<int,int>> buys;};\ninline CalendarRidePlan calendar_ride_passes(std::span<const\
    \ int> days,std::span<const std::pair<int,int>> passes) {\n    using namespace\
    \ transport_detail;\n    int n=size(days.size()),t=size(passes.size());check(t>0);\n\
    \    for(int i=1;i<n;++i)check(days[i-1]<days[i]);\n    for(auto [d,p]:passes)check(d>0&&p>=0);\n\
    \    std::vector<int> end(t,n),chosen(n),next(n);\n    std::vector<std::int64_t>\
    \ dp(static_cast<std::size_t>(n)+1);\n    for(int i=n;i-->0;){\n        dp[i]=std::numeric_limits<std::int64_t>::max();\n\
    \        for(int j=0;j<t;++j){\n            auto [d,p]=passes[j];auto after=std::int64_t(days[i])+d;\n\
    \            while(end[j]>i+1&&days[end[j]-1]>=after)--end[j];\n            auto\
    \ cost=p+dp[end[j]];\n            if(cost<dp[i]){dp[i]=cost;chosen[i]=j;next[i]=end[j];}\n\
    \        }\n    }\n    CalendarRidePlan ans{dp[0],{}}; for(int i=0;i<n;i=next[i])ans.buys.emplace_back(i,chosen[i]);\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CalendarRidePasses.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CalendarRidePasses.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct CalendarRidePlan {std::int64_t cost;std::vector<std::pair<int,int>>\
    \ buys;};\ninline CalendarRidePlan calendar_ride_passes(std::span<const int> days,std::span<const\
    \ std::pair<int,int>> passes) {\n    using namespace transport_detail;\n    int\
    \ n=size(days.size()),t=size(passes.size());check(t>0);\n    for(int i=1;i<n;++i)check(days[i-1]<days[i]);\n\
    \    for(auto [d,p]:passes)check(d>0&&p>=0);\n    std::vector<int> end(t,n),chosen(n),next(n);\n\
    \    std::vector<std::int64_t> dp(static_cast<std::size_t>(n)+1);\n    for(int\
    \ i=n;i-->0;){\n        dp[i]=std::numeric_limits<std::int64_t>::max();\n    \
    \    for(int j=0;j<t;++j){\n            auto [d,p]=passes[j];auto after=std::int64_t(days[i])+d;\n\
    \            while(end[j]>i+1&&days[end[j]-1]>=after)--end[j];\n            auto\
    \ cost=p+dp[end[j]];\n            if(cost<dp[i]){dp[i]=cost;chosen[i]=j;next[i]=end[j];}\n\
    \        }\n    }\n    CalendarRidePlan ans{dp[0],{}}; for(int i=0;i<n;i=next[i])ans.buys.emplace_back(i,chosen[i]);\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/CalendarRidePasses.hpp
  requiredBy:
  - tests/sequence_transport/batch2_01.cpp
  timestamp: '2026-12-27 01:59:52+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CalendarRidePasses.hpp
layout: document
title: "\u5229\u7528\u65E5\u3092\u8986\u3046\u671F\u9593\u4E57\u8ECA\u5238\u306E\u6700\
  \u5B89\u8CFC\u5165\u8A08\u753B"
---

## 問題

利用日が昇順に並び、有効日数と価格の異なる期間券を何枚でも購入できる。全利用日を覆う料金の最小値と、購入日・券種を求める。

## API

`calendar_ride_passes(days,passes)` は `cost` と `(利用日インデックス,券種ID)` の `buys` を返す。`days` は狭義昇順の符号付き32ビット整数、券種 `(duration,price)` は正の日数、非負の符号付き32ビット価格。少なくとも1種類。購入日を含む連続 `duration` 日間に有効。

## 計算量

利用日数 $N$、券種数 $T$ として $O(NT+T)$ 時間、$O(N+T)$ 領域。日付の幅には依存しない。

## なぜ正しいか

最初の未被覆日を覆う券は、その日に買っても残りへの被覆は悪化しない。そこで各券をその日に買い、次の未被覆日からの最安料金を加える。逆順 DP で各券種の次の未被覆位置は左へしか動かず、各ポインタ更新は全体で線形。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CalendarRidePasses.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> d{1,4,6,7,8,20};
    std::vector<std::pair<int,int>> p{{1,2},{7,7},{30,15}};
    assert(calendar_ride_passes(d,p).cost==11);
}
~~~
{% endraw %}
