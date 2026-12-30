---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_08.cpp
    title: tests/sequence_transport/batch2_08.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_08.cpp
    title: tests/sequence_transport/official2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ArrowLinePopulation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ArrowLinePopulation.hpp
  bundledCode: "#line 2 \"daily/algorithm/ArrowLinePopulation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ArrowLinePopulation.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ArrowLinePopulation.hpp\"\
    \n#include <string_view>\n\nnamespace eez::daily {\nstruct ArrowPopulationResult{std::vector<std::uint64_t>\
    \ at;std::uint64_t left_out=0,right_out=0;};\ninline ArrowPopulationResult arrow_line_population(std::string_view\
    \ directions,const std::vector<std::uint64_t>& population,std::uint64_t k){\n\
    \    using namespace transport_detail;check(directions.size()==population.size());int\
    \ n=size(population.size());\n    ArrowPopulationResult a{std::vector<U>(n),0,0};\n\
    \    for(int l=0;l<n;){int r=l;char dir=directions[l];check(dir=='L'||dir=='R');\n\
    \        while(r+1<n&&directions[r+1]==dir)++r;\n        for(int i=l;i<=r;++i){int\
    \ dest=-1;bool right=dir=='R';U steps=right?U(r-i):U(i-l);\n            if(k<=steps)dest=right?i+static_cast<int>(k):i-static_cast<int>(k);\n\
    \            else if(right&&r+1<n)dest=r+static_cast<int>((k-steps)&1);\n    \
    \        else if(!right&&l>0)dest=l-static_cast<int>((k-steps)&1);\n         \
    \   if(dest>=0)a.at[dest]=add(a.at[dest],population[i]);\n            else if(right)a.right_out=add(a.right_out,population[i]);else\
    \ a.left_out=add(a.left_out,population[i]);}\n        l=r+1;\n    }\n    return\
    \ a;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ArrowLinePopulation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ArrowLinePopulation.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <string_view>\n\nnamespace eez::daily\
    \ {\nstruct ArrowPopulationResult{std::vector<std::uint64_t> at;std::uint64_t\
    \ left_out=0,right_out=0;};\ninline ArrowPopulationResult arrow_line_population(std::string_view\
    \ directions,const std::vector<std::uint64_t>& population,std::uint64_t k){\n\
    \    using namespace transport_detail;check(directions.size()==population.size());int\
    \ n=size(population.size());\n    ArrowPopulationResult a{std::vector<U>(n),0,0};\n\
    \    for(int l=0;l<n;){int r=l;char dir=directions[l];check(dir=='L'||dir=='R');\n\
    \        while(r+1<n&&directions[r+1]==dir)++r;\n        for(int i=l;i<=r;++i){int\
    \ dest=-1;bool right=dir=='R';U steps=right?U(r-i):U(i-l);\n            if(k<=steps)dest=right?i+static_cast<int>(k):i-static_cast<int>(k);\n\
    \            else if(right&&r+1<n)dest=r+static_cast<int>((k-steps)&1);\n    \
    \        else if(!right&&l>0)dest=l-static_cast<int>((k-steps)&1);\n         \
    \   if(dest>=0)a.at[dest]=add(a.at[dest],population[i]);\n            else if(right)a.right_out=add(a.right_out,population[i]);else\
    \ a.left_out=add(a.left_out,population[i]);}\n        l=r+1;\n    }\n    return\
    \ a;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ArrowLinePopulation.hpp
  requiredBy:
  - tests/sequence_transport/batch2_08.cpp
  - tests/sequence_transport/official2_08.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ArrowLinePopulation.hpp
layout: document
title: "\u4E8C\u629E\u65B9\u5411\u306E\u6A5F\u80FD\u30B0\u30E9\u30D5\u4E0A\u306E\u5168\
  \u59CB\u70B9\u5206\u5E03\u306E\u6709\u9650\u6642\u523B\u9077\u79FB"
---

## 問題

各地点の矢印に従い毎歩左右へ移動する。初期人数と手数から最終人数列と左右の範囲外へ出た人数を求める。

## API

`arrow_line_population(directions, population, k)`。`L/R` と初期人数列、`uint64_t` の手数に対して `{at,left_out,right_out}` を返す。一度範囲外に出た人は戻らない。人数の合計が表現できない出力成分は例外。

## 計算量

$N$ 地点に対し時間・空間 $O(N)$。手数 $K$ の大きさには依存しない。

## なぜ正しいか

同じ矢印が連続する区間内では一方向に直進する。境界に達すると、外側なら流出し、内側なら隣り合う R と L の二頂点を永久に往復する。連続区間の端までの距離を引き、残り手数の偶奇を調べるだけで各出発地点の行き先が決まる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ArrowLinePopulation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=arrow_line_population("RLLR",{2,3,4,5},2);
    assert((r.at==std::vector<std::uint64_t>{6,3,0,0}) && r.right_out==5);
}
~~~
{% endraw %}
