---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_18.cpp
    title: tests/sequence_transport/batch2_18.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_18.cpp
    title: tests/sequence_transport/official2_18.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubtreeCoinDecayHarvest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubtreeCoinDecayHarvest.hpp
  bundledCode: "#line 2 \"daily/algorithm/SubtreeCoinDecayHarvest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubtreeCoinDecayHarvest.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SubtreeCoinDecayHarvest.hpp\"\
    \n#include <array>\n#include <utility>\n\nnamespace eez::daily {\nstruct DecayHarvestPlan{std::int64_t\
    \ points;std::vector<int> halve;};\ninline DecayHarvestPlan subtree_coin_decay_harvest(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& coins,std::uint32_t fee){\n\
    \    using namespace transport_detail;Tree t(p);check(p.size()==coins.size());\n\
    \    std::vector<std::array<std::int64_t,33>> dp(t.n);\n    auto options=[&](int\
    \ v,int s){auto value=coins[v]>>s;std::int64_t paid=std::int64_t(value)-fee,half=value/2;\n\
    \        for(int u:t.child[v]){paid+=dp[u][s];half+=dp[u][s+1];}return std::pair{paid,half};};\n\
    \    for(auto it=t.order.rbegin();it!=t.order.rend();++it)for(int s=0;s<32;++s){auto\
    \ [paid,half]=options(*it,s);dp[*it][s]=std::max(paid,half);}\n    DecayHarvestPlan\
    \ plan{dp[t.root][0],{}};std::vector<int> shift(t.n);\n    for(int v:t.order){int\
    \ s=shift[v];bool halve=true;if(s<32){auto [a,b]=options(v,s);halve=b>a;}\n  \
    \      if(halve)plan.halve.push_back(v);\n        for(int u:t.child[v])shift[u]=std::min(32,s+int(halve));}\n\
    \    return plan;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubtreeCoinDecayHarvest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubtreeCoinDecayHarvest.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <utility>\n\n\
    namespace eez::daily {\nstruct DecayHarvestPlan{std::int64_t points;std::vector<int>\
    \ halve;};\ninline DecayHarvestPlan subtree_coin_decay_harvest(const std::vector<int>&\
    \ p,const std::vector<std::uint32_t>& coins,std::uint32_t fee){\n    using namespace\
    \ transport_detail;Tree t(p);check(p.size()==coins.size());\n    std::vector<std::array<std::int64_t,33>>\
    \ dp(t.n);\n    auto options=[&](int v,int s){auto value=coins[v]>>s;std::int64_t\
    \ paid=std::int64_t(value)-fee,half=value/2;\n        for(int u:t.child[v]){paid+=dp[u][s];half+=dp[u][s+1];}return\
    \ std::pair{paid,half};};\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it)for(int\
    \ s=0;s<32;++s){auto [paid,half]=options(*it,s);dp[*it][s]=std::max(paid,half);}\n\
    \    DecayHarvestPlan plan{dp[t.root][0],{}};std::vector<int> shift(t.n);\n  \
    \  for(int v:t.order){int s=shift[v];bool halve=true;if(s<32){auto [a,b]=options(v,s);halve=b>a;}\n\
    \        if(halve)plan.halve.push_back(v);\n        for(int u:t.child[v])shift[u]=std::min(32,s+int(halve));}\n\
    \    return plan;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SubtreeCoinDecayHarvest.hpp
  requiredBy:
  - tests/sequence_transport/official2_18.cpp
  - tests/sequence_transport/batch2_18.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubtreeCoinDecayHarvest.hpp
layout: document
title: "\u5B50\u5B6B\u4E00\u6589\u306E\u534A\u4FA1\u5316\u3068\u5FB4\u53CE\u8CBB\u7528\
  \u3092\u9078\u3076\u6728\u306E\u53CE\u76CA"
---

## 問題

根付き木の各地点を親から順に回収する。費用を払って現価全額を得るか、その部分木の今後の価値を半減して半額を得るかを各地点で選んだときの最大収益を求める。

## API

`subtree_coin_decay_harvest(parent, coins, fee)` は `{points, halve}`。金額・手数料は非負の `uint32_t`、各半減は切り捨てる。

## 計算量

金額のビット数を $B=32$ として時間・空間ともに $O(NB)$。

## なぜ正しいか

ある頂点の現価に影響するのは、祖先で半減を選んだ回数だけ。同じ回数の子を続ける有料回収と、回数を 1 増やす半額回収の二通りを比較する。32 回半減すれば以後は全額 0 で、手数料を払わず処理できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SubtreeCoinDecayHarvest.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto h=subtree_coin_decay_harvest({-1,0},{7,10},3);
    assert(h.points==11);
}
~~~
{% endraw %}
