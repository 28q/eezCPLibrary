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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedLeagueMatchDays.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedLeagueMatchDays.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedLeagueMatchDays.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedLeagueMatchDays.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OrderedLeagueMatchDays.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::vector<std::vector<std::pair<int,int>>>>\
    \ ordered_league_match_days(const std::vector<std::vector<int>>& order){\n   \
    \ using namespace transport_detail;int n=size(order.size());std::vector<int>seen(n,-1),pos(n);\n\
    \    for(int i=0;i<n;++i){check(size(order[i].size())==n-1);for(int v:order[i]){check(v>=0&&v<n&&v!=i&&seen[v]!=i);seen[v]=i;}}\n\
    \    using P=std::pair<int,int>;std::vector<std::vector<P>>days;std::vector<P>today;std::vector<bool>booked(n);\n\
    \    auto ready=[&](int u){if(booked[u]||pos[u]==n-1)return;int v=order[u][pos[u]];\n\
    \        if(pos[v]<n-1&&order[v][pos[v]]==u){booked[u]=booked[v]=true;today.emplace_back(std::min(u,v),std::max(u,v));}};\n\
    \    for(int i=0;i<n;++i)ready(i);\n    while(!today.empty()){days.push_back(std::move(today));today.clear();\n\
    \        for(auto[u,v]:days.back()){++pos[u];++pos[v];booked[u]=booked[v]=false;}\n\
    \        for(auto[u,v]:days.back()){ready(u);ready(v);}}\n    for(int x:pos)if(x!=n-1)return\
    \ std::nullopt;\n    return days;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedLeagueMatchDays.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedLeagueMatchDays.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::optional<std::vector<std::vector<std::pair<int,int>>>>\
    \ ordered_league_match_days(const std::vector<std::vector<int>>& order){\n   \
    \ using namespace transport_detail;int n=size(order.size());std::vector<int>seen(n,-1),pos(n);\n\
    \    for(int i=0;i<n;++i){check(size(order[i].size())==n-1);for(int v:order[i]){check(v>=0&&v<n&&v!=i&&seen[v]!=i);seen[v]=i;}}\n\
    \    using P=std::pair<int,int>;std::vector<std::vector<P>>days;std::vector<P>today;std::vector<bool>booked(n);\n\
    \    auto ready=[&](int u){if(booked[u]||pos[u]==n-1)return;int v=order[u][pos[u]];\n\
    \        if(pos[v]<n-1&&order[v][pos[v]]==u){booked[u]=booked[v]=true;today.emplace_back(std::min(u,v),std::max(u,v));}};\n\
    \    for(int i=0;i<n;++i)ready(i);\n    while(!today.empty()){days.push_back(std::move(today));today.clear();\n\
    \        for(auto[u,v]:days.back()){++pos[u];++pos[v];booked[u]=booked[v]=false;}\n\
    \        for(auto[u,v]:days.back()){ready(u);ready(v);}}\n    for(int x:pos)if(x!=n-1)return\
    \ std::nullopt;\n    return days;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OrderedLeagueMatchDays.hpp
  requiredBy:
  - tests/sequence_transport/official2_09.cpp
  - tests/sequence_transport/batch2_09.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedLeagueMatchDays.hpp
layout: document
title: "\u5404\u9078\u624B\u306E\u5BFE\u6226\u9806\u3092\u5B88\u308B\u7DCF\u5F53\u305F\
  \u308A\u306E\u6700\u77ED\u958B\u50AC\u65E5\u7A0B"
---

## 問題

各選手に対戦相手の全順序が指定される。一人一日一試合までで全試合を行う最少の日数と各日の組合せを求める。

## API

`ordered_league_match_days(order)` を呼ぶ。各選手の行は自分以外の全選手の順列。日別の 0 始まりの選手番号ペアを返し、日数は戻り値の長さ。0 人・1 人なら 0 日。

## 計算量

$N$ 選手について時間・空間 $O(N^2)$（返す全対戦を含む）。

## なぜ正しいか

両選手が互いを次の対戦相手として待つ試合だけが、その日に実行可能である。実行可能な試合同士は選手を共有しないので全て同日に行える。任意の可能な日程でも、これらの試合を今日に前倒しして他の試合を妨げることはない。日ごとにこの貪欲選択を繰り返し、更新した選手の次の対戦だけを確認する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedLeagueMatchDays.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto d=ordered_league_match_days({{1,2},{0,2},{0,1}});
    assert(d && d->size()==3);
}
~~~
{% endraw %}
