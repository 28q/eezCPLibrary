---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_22.cpp
    title: tests/sequence_transport/batch2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_22.cpp
    title: tests/sequence_transport/official2_22.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IndustryCapitalAncestorRewards.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndustryCapitalAncestorRewards.hpp
  bundledCode: "#line 2 \"daily/algorithm/IndustryCapitalAncestorRewards.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/IndustryCapitalAncestorRewards.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/IndustryCapitalAncestorRewards.hpp\"\
    \n#include <numeric>\n#include <utility>\n\nnamespace eez::daily {\ninline std::pair<std::int64_t,std::vector<int>>\
    \ industry_capital_ancestor_rewards(const std::vector<int>& p,int k){\n    using\
    \ namespace transport_detail;Tree t(p);check(k>=0 && k<=t.n);std::vector<int>\
    \ count(t.n,1),order(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(p[*it]>=0)count[p[*it]]+=count[*it];\n\
    \    auto gain=[&](int v){return t.depth[v]-(count[v]-1);};std::iota(order.begin(),order.end(),0);\n\
    \    std::sort(order.begin(),order.end(),[&](int a,int b){return gain(a)!=gain(b)?gain(a)>gain(b):a<b;});order.resize(k);std::int64_t\
    \ score=0;for(int v:order)score+=gain(v);\n    return {score,std::move(order)};\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndustryCapitalAncestorRewards.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IndustryCapitalAncestorRewards.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <numeric>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::pair<std::int64_t,std::vector<int>> industry_capital_ancestor_rewards(const\
    \ std::vector<int>& p,int k){\n    using namespace transport_detail;Tree t(p);check(k>=0\
    \ && k<=t.n);std::vector<int> count(t.n,1),order(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(p[*it]>=0)count[p[*it]]+=count[*it];\n\
    \    auto gain=[&](int v){return t.depth[v]-(count[v]-1);};std::iota(order.begin(),order.end(),0);\n\
    \    std::sort(order.begin(),order.end(),[&](int a,int b){return gain(a)!=gain(b)?gain(a)>gain(b):a<b;});order.resize(k);std::int64_t\
    \ score=0;for(int v:order)score+=gain(v);\n    return {score,std::move(order)};\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/IndustryCapitalAncestorRewards.hpp
  requiredBy:
  - tests/sequence_transport/batch2_22.cpp
  - tests/sequence_transport/official2_22.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IndustryCapitalAncestorRewards.hpp
layout: document
title: "K \u9802\u70B9\u9078\u629E\u3067\u975E\u9078\u629E\u7956\u5148\u6570\u306E\
  \u9078\u629E\u9802\u70B9\u5225\u7DCF\u548C\u6700\u5927\u5316"
---

## 問題

首都を根とする木でちょうど K 駅を産業駅とし、残りを観光駅にする。各産業駅から首都までに通る観光駅数の総和を最大化する。

## API

`industry_capital_ancestor_rewards(parent,k)`。木の根を首都とする。$0\le k\le N$。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

産業駅の下に観光駅があるなら二者を交換しても、途中の観光駅分は増え、産業祖先が一つ減る他の産業駅にも損はない。よって産業駅の子孫も産業駅となる最適解がある。そのとき各産業駅 $v$ は深さから産業祖先の組を引くことに寄与し、降順の利得 $d(v)-(|T_v|-1)$ で選べばよい。この値は子ほど厳密に大きく、選択は自動的に子孫閉となる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IndustryCapitalAncestorRewards.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto [s,chosen]=industry_capital_ancestor_rewards({-1,0,1,0},1);
    assert(s==2 && chosen.front()==2);
}
~~~
{% endraw %}
