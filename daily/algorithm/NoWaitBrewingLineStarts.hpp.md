---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_19.cpp
    title: tests/sequence_transport/batch2_19.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_19.cpp
    title: tests/sequence_transport/official2_19.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NoWaitBrewingLineStarts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoWaitBrewingLineStarts.hpp
  bundledCode: "#line 2 \"daily/algorithm/NoWaitBrewingLineStarts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NoWaitBrewingLineStarts.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/NoWaitBrewingLineStarts.hpp\"\
    \n\nnamespace eez::daily {\nstruct BrewingLinePlan {std::uint64_t finish;std::vector<std::uint64_t>\
    \ starts;};\ninline BrewingLinePlan no_wait_brewing_line_starts(const std::vector<std::uint32_t>&\
    \ skill,const std::vector<std::uint32_t>& weight){\n    using namespace transport_detail;check(weight.empty()\
    \ || !skill.empty());std::vector<U> occupied(skill.size());BrewingLinePlan result{0,{}};\n\
    \    for(U x:weight){U start=0,prefix=0;for(std::size_t i=0;i<skill.size();++i){if(occupied[i]>prefix)start=std::max(start,occupied[i]-prefix);prefix=add(prefix,x*skill[i]);}\n\
    \        result.starts.push_back(start);U at=start;for(std::size_t i=0;i<skill.size();++i){at=add(at,x*skill[i]);occupied[i]=at;}result.finish=at;}\n\
    \    return result;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoWaitBrewingLineStarts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoWaitBrewingLineStarts.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct BrewingLinePlan\
    \ {std::uint64_t finish;std::vector<std::uint64_t> starts;};\ninline BrewingLinePlan\
    \ no_wait_brewing_line_starts(const std::vector<std::uint32_t>& skill,const std::vector<std::uint32_t>&\
    \ weight){\n    using namespace transport_detail;check(weight.empty() || !skill.empty());std::vector<U>\
    \ occupied(skill.size());BrewingLinePlan result{0,{}};\n    for(U x:weight){U\
    \ start=0,prefix=0;for(std::size_t i=0;i<skill.size();++i){if(occupied[i]>prefix)start=std::max(start,occupied[i]-prefix);prefix=add(prefix,x*skill[i]);}\n\
    \        result.starts.push_back(start);U at=start;for(std::size_t i=0;i<skill.size();++i){at=add(at,x*skill[i]);occupied[i]=at;}result.finish=at;}\n\
    \    return result;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/NoWaitBrewingLineStarts.hpp
  requiredBy:
  - tests/sequence_transport/batch2_19.cpp
  - tests/sequence_transport/official2_19.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NoWaitBrewingLineStarts.hpp
layout: document
title: "\u5DE5\u7A0B\u9593\u5F85\u6A5F\u4E0D\u53EF\u30FB\u9806\u5E8F\u56FA\u5B9A\u306E\
  \u30D5\u30ED\u30FC\u30B7\u30E7\u30C3\u30D7\u6700\u77ED\u5B8C\u4E86\u6642\u523B"
---

## 問題

工程能率と製品ごとの係数の積を処理時間とし、同じ順に製品を全工程へ流す。各製品が工程間で待機できないときの最短完了時刻と投入時刻列を求める。

## API

`no_wait_brewing_line_starts(skill, weight)` は `{finish, starts}`。所要時間は `skill[i]*weight[j]`。両列の要素は非負の `uint32_t`。製品があれば工程は 1 個以上。合計の表現超過は例外。

## 計算量

$M$ 製品・$N$ 工程に対し時間 $O(NM+N+M)$、空間 $O(N+M)$。

## なぜ正しいか

製品の投入時刻を固定すると待機なしのため各工程の開始はそこまでの処理時間和だけずれる。直前の製品の終了より前に始めてはならない制約を、全工程について投入時刻へ換算する。その最大値が最早投入であり、遅延は後続製品の制約を改善しない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NoWaitBrewingLineStarts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=no_wait_brewing_line_starts({1,1,1},{1,1,1});
    assert(r.finish==5 && r.starts.back()==2);
}
~~~
{% endraw %}
