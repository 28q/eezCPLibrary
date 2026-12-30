---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch01.cpp
    title: tests/sequence_transport/batch01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LineRepairDepots.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineRepairDepots.hpp
  bundledCode: "#line 2 \"daily/algorithm/LineRepairDepots.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LineRepairDepots.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LineRepairDepots.hpp\"\
    \n#include <deque>\n#include <optional>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n// Assign robots to factories of fixed capacity on a line; minimize total\
    \ distance.\ninline std::optional<std::int64_t> line_repair_depots(std::span<const\
    \ std::int32_t> robots,\n        std::vector<std::pair<std::int32_t,int>> factories)\
    \ {\n    using namespace transport_detail;using I=std::int64_t;\n    const int\
    \ n=size(robots.size());std::vector<std::int32_t>a(robots.begin(),robots.end());\n\
    \    std::sort(a.begin(),a.end());std::sort(factories.begin(),factories.end());\n\
    \    const I inf=std::numeric_limits<I>::max();std::vector<I> dp(std::size_t(n)+1,inf),next(dp);dp[0]=0;\n\
    \    for(auto [x,k]:factories){\n        check(k>=0);if(!k) continue;\n      \
    \  std::deque<std::pair<std::size_t,I>> deq;I pref=0;\n        for(std::size_t\
    \ j=0;j<dp.size();++j){\n            if(j){I d=I(x)-a[j-1];pref+=std::max(d,-d);}\n\
    \            while(!deq.empty() && j-deq.front().first>static_cast<std::size_t>(k))deq.pop_front();\n\
    \            if(dp[j]!=inf){I val=dp[j]-pref;while(!deq.empty() && deq.back().second>=val)deq.pop_back();\n\
    \                deq.emplace_back(j,val);}\n            next[j]=deq.empty()?inf:pref+deq.front().second;\n\
    \        }\n        dp.swap(next);\n    }\n    if(dp[n]==inf)return std::nullopt;\n\
    \    return dp[n];\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineRepairDepots.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LineRepairDepots.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <deque>\n#include <optional>\n\
    #include <utility>\n\nnamespace eez::daily {\n// Assign robots to factories of\
    \ fixed capacity on a line; minimize total distance.\ninline std::optional<std::int64_t>\
    \ line_repair_depots(std::span<const std::int32_t> robots,\n        std::vector<std::pair<std::int32_t,int>>\
    \ factories) {\n    using namespace transport_detail;using I=std::int64_t;\n \
    \   const int n=size(robots.size());std::vector<std::int32_t>a(robots.begin(),robots.end());\n\
    \    std::sort(a.begin(),a.end());std::sort(factories.begin(),factories.end());\n\
    \    const I inf=std::numeric_limits<I>::max();std::vector<I> dp(std::size_t(n)+1,inf),next(dp);dp[0]=0;\n\
    \    for(auto [x,k]:factories){\n        check(k>=0);if(!k) continue;\n      \
    \  std::deque<std::pair<std::size_t,I>> deq;I pref=0;\n        for(std::size_t\
    \ j=0;j<dp.size();++j){\n            if(j){I d=I(x)-a[j-1];pref+=std::max(d,-d);}\n\
    \            while(!deq.empty() && j-deq.front().first>static_cast<std::size_t>(k))deq.pop_front();\n\
    \            if(dp[j]!=inf){I val=dp[j]-pref;while(!deq.empty() && deq.back().second>=val)deq.pop_back();\n\
    \                deq.emplace_back(j,val);}\n            next[j]=deq.empty()?inf:pref+deq.front().second;\n\
    \        }\n        dp.swap(next);\n    }\n    if(dp[n]==inf)return std::nullopt;\n\
    \    return dp[n];\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LineRepairDepots.hpp
  requiredBy:
  - tests/sequence_transport/batch01.cpp
  timestamp: '2026-12-25 01:47:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LineRepairDepots.hpp
layout: document
title: "\u4E00\u6B21\u5143\u70B9\u306E\u5BB9\u91CF\u4ED8\u304D\u5272\u5F53\u306B\u3088\
  \u308B\u7D76\u5BFE\u5DEE\u548C\u6700\u5C0F\u5316"
---

## 問題

数直線上のロボットと受入台数に上限がある工場が与えられる。全台を工場へ割り当てたときの総移動距離の最小値を求める。

## API

`line_repair_depots(robots,factories)` は最小総移動距離（定員が足りなければ不可能）を返す。

座標は int32_t。各工場は (位置, 非負の定員)。返り値は optional<int64_t>。重複位置、定員0、ロボット0台に対応する。手順は返さない。

## 計算量

$N$ はロボットの台数、$F$ は工場数。 時間 $O(N\log N+F\log F+NF)$、補助領域 $O(N+F)$。

## なぜ正しいか

数直線上の交差する2組は行先を交換しても総距離が増えない。位置順の各工場へ連続した範囲を渡すDPを作り、その工場までの距離の累積和で遷移の差分を分離する。定員幅の滑る最小値を単調キューで更新する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LineRepairDepots.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> robots{0,4,6};
    auto d=line_repair_depots(robots,{{2,2},{6,2}});
    assert(d && *d==4);
}
~~~
{% endraw %}
