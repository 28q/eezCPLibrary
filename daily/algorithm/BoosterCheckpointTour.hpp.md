---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_02.cpp
    title: tests/sequence_transport/batch2_02.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_02.cpp
    title: tests/sequence_transport/official2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoosterCheckpointTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoosterCheckpointTour.hpp
  bundledCode: "#line 2 \"daily/algorithm/BoosterCheckpointTour.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BoosterCheckpointTour.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BoosterCheckpointTour.hpp\"\
    \n#include <bit>\n#include <cmath>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline double booster_checkpoint_tour(std::span<const std::pair<int,int>>\
    \ required,\n                                         std::span<const std::pair<int,int>>\
    \ boosts) {\n    if(required.size()>20||boosts.size()>20-required.size())throw\
    \ std::length_error(\"at most 20 checkpoints\");\n    if(required.empty())return\
    \ 0.;\n    std::vector<std::pair<int,int>> p(required.begin(),required.end());p.insert(p.end(),boosts.begin(),boosts.end());\n\
    \    int n=static_cast<int>(p.size());unsigned all=1u<<n,must=(1u<<required.size())-1;\n\
    \    std::vector<double> origin(n),between(n*n);\n    for(int i=0;i<n;++i){origin[i]=std::hypot(double(p[i].first),double(p[i].second));\n\
    \        for(int j=0;j<n;++j)between[i*n+j]=std::hypot(double(p[i].first)-p[j].first,double(p[i].second)-p[j].second);}\n\
    \    const double inf=std::numeric_limits<double>::infinity();\n    std::vector<double>d(std::size_t(all)*n,inf);\n\
    \    for(int i=0;i<n;++i)d[(1u<<i)*n+i]=origin[i];\n    double best=inf;\n   \
    \ for(unsigned mask=1;mask<all;++mask){\n        double pace=std::ldexp(1.,-std::popcount(mask&~must));\n\
    \        for(unsigned used=mask;used;used&=used-1){int i=std::countr_zero(used);\n\
    \            const double now=d[mask*n+i];if((mask&must)==must)best=std::min(best,now+pace*origin[i]);\n\
    \            for(unsigned todo=(all-1)^mask;todo;todo&=todo-1){int j=std::countr_zero(todo);\n\
    \                auto& dest=d[(mask|(1u<<j))*n+j];dest=std::min(dest,now+pace*between[i*n+j]);}\n\
    \        }\n    }return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoosterCheckpointTour.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoosterCheckpointTour.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <bit>\n#include <cmath>\n#include\
    \ <utility>\n\nnamespace eez::daily {\ninline double booster_checkpoint_tour(std::span<const\
    \ std::pair<int,int>> required,\n                                         std::span<const\
    \ std::pair<int,int>> boosts) {\n    if(required.size()>20||boosts.size()>20-required.size())throw\
    \ std::length_error(\"at most 20 checkpoints\");\n    if(required.empty())return\
    \ 0.;\n    std::vector<std::pair<int,int>> p(required.begin(),required.end());p.insert(p.end(),boosts.begin(),boosts.end());\n\
    \    int n=static_cast<int>(p.size());unsigned all=1u<<n,must=(1u<<required.size())-1;\n\
    \    std::vector<double> origin(n),between(n*n);\n    for(int i=0;i<n;++i){origin[i]=std::hypot(double(p[i].first),double(p[i].second));\n\
    \        for(int j=0;j<n;++j)between[i*n+j]=std::hypot(double(p[i].first)-p[j].first,double(p[i].second)-p[j].second);}\n\
    \    const double inf=std::numeric_limits<double>::infinity();\n    std::vector<double>d(std::size_t(all)*n,inf);\n\
    \    for(int i=0;i<n;++i)d[(1u<<i)*n+i]=origin[i];\n    double best=inf;\n   \
    \ for(unsigned mask=1;mask<all;++mask){\n        double pace=std::ldexp(1.,-std::popcount(mask&~must));\n\
    \        for(unsigned used=mask;used;used&=used-1){int i=std::countr_zero(used);\n\
    \            const double now=d[mask*n+i];if((mask&must)==must)best=std::min(best,now+pace*origin[i]);\n\
    \            for(unsigned todo=(all-1)^mask;todo;todo&=todo-1){int j=std::countr_zero(todo);\n\
    \                auto& dest=d[(mask|(1u<<j))*n+j];dest=std::min(dest,now+pace*between[i*n+j]);}\n\
    \        }\n    }return best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BoosterCheckpointTour.hpp
  requiredBy:
  - tests/sequence_transport/batch2_02.cpp
  - tests/sequence_transport/official2_02.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoosterCheckpointTour.hpp
layout: document
title: "\u5FC5\u9808\u70B9\u306E\u5DE1\u56DE\u3068\u521D\u56DE\u8A2A\u554F\u3067\u901F\
  \u5EA6\u304C\u500D\u5897\u3059\u308B\u8FFD\u52A0\u70B9\u306E\u7D4C\u8DEF\u6700\u9069\
  \u5316"
---

## 問題

原点から出発して平面上の全必須地点を巡り原点へ戻る。任意地点のブースターを初めて回収すると以後の速度が2倍になる。最小の移動時間を求める。

## API

`booster_checkpoint_tour(required,boosts)`。座標は符号付き32ビットの組。開始速度1、各ブースターは一度だけ取得。合計20点まで（超過は `length_error`）。結果は `double` の近似値。

## 計算量

全地点数 $N$ に対し $O(2^N N^2)$ 時間、$O(2^N N)$ 領域。

## なぜ正しいか

訪れた点の集合と現在地を固定すると、速度は使用済みブースター数だけで定まり、以後に必要なのは最短経過時間だけ。既訪問点への寄り道は三角不等式で不要。必須点をすべて含む各状態から原点へ戻る候補を比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BoosterCheckpointTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> must{{1,1},{0,1}}, boost{{1,0}};
    assert(std::abs(booster_checkpoint_tour(must,boost)-2.5)<1e-8);
}
~~~
{% endraw %}
