---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_03.cpp
    title: tests/sequence_transport/batch2_03.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_03.cpp
    title: tests/sequence_transport/official2_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RestartDieRoad.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RestartDieRoad.hpp
  bundledCode: "#line 2 \"daily/algorithm/RestartDieRoad.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RestartDieRoad.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/RestartDieRoad.hpp\"\
    \n#include <optional>\n#include <cmath>\n#include <array>\n\nnamespace eez::daily\
    \ {\ninline std::optional<long double> restart_die_road(std::span<const int> trap,int\
    \ faces){\n    using namespace transport_detail;int n=size(trap.size());check(faces>0);bits(trap);\n\
    \    if(!n)return 0.L;\n    check(trap[0]==0);int run=0;for(int x:trap){run=x?run+1:0;if(run>=faces)return\
    \ {};}\n    using P=std::array<long double,2>;struct Node{P x,sum;};std::vector<Node>\
    \ in,out;\n    auto total=[](const auto& stack){return stack.empty()?P{}:stack.back().sum;};\n\
    \    auto push=[&](auto& stack,P x){P y=total(stack);stack.push_back({x,{x[0]+y[0],x[1]+y[1]}});};\n\
    \    auto pop=[&](){if(out.empty())while(!in.empty()){P x=in.back().x;in.pop_back();push(out,x);}out.pop_back();};\n\
    \    P cur{};for(int i=n-1;i>=0;--i){int avail=std::min(faces,n-1-i);P a=total(in),b=total(out);\n\
    \        cur=trap[i]?P{}:P{1+(a[0]+b[0])/faces,(a[1]+b[1]+(faces-avail))/faces};\n\
    \        if(avail==faces)pop();\n        push(in,cur);}\n    long double answer=cur[0]/cur[1];if(!std::isfinite(answer))throw\
    \ std::overflow_error(\"finite expected length outside numeric range\");\n   \
    \ return answer;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RestartDieRoad.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RestartDieRoad.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <cmath>\n\
    #include <array>\n\nnamespace eez::daily {\ninline std::optional<long double>\
    \ restart_die_road(std::span<const int> trap,int faces){\n    using namespace\
    \ transport_detail;int n=size(trap.size());check(faces>0);bits(trap);\n    if(!n)return\
    \ 0.L;\n    check(trap[0]==0);int run=0;for(int x:trap){run=x?run+1:0;if(run>=faces)return\
    \ {};}\n    using P=std::array<long double,2>;struct Node{P x,sum;};std::vector<Node>\
    \ in,out;\n    auto total=[](const auto& stack){return stack.empty()?P{}:stack.back().sum;};\n\
    \    auto push=[&](auto& stack,P x){P y=total(stack);stack.push_back({x,{x[0]+y[0],x[1]+y[1]}});};\n\
    \    auto pop=[&](){if(out.empty())while(!in.empty()){P x=in.back().x;in.pop_back();push(out,x);}out.pop_back();};\n\
    \    P cur{};for(int i=n-1;i>=0;--i){int avail=std::min(faces,n-1-i);P a=total(in),b=total(out);\n\
    \        cur=trap[i]?P{}:P{1+(a[0]+b[0])/faces,(a[1]+b[1]+(faces-avail))/faces};\n\
    \        if(avail==faces)pop();\n        push(in,cur);}\n    long double answer=cur[0]/cur[1];if(!std::isfinite(answer))throw\
    \ std::overflow_error(\"finite expected length outside numeric range\");\n   \
    \ return answer;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RestartDieRoad.hpp
  requiredBy:
  - tests/sequence_transport/batch2_03.cpp
  - tests/sequence_transport/official2_03.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RestartDieRoad.hpp
layout: document
title: "\u6307\u5B9A\u4F4D\u7F6E\u30670\u306B\u623B\u308B\u4E00\u69D8\u6B63\u6574\u6570\
  \u52A0\u7B97\u306E\u95BE\u5024\u5230\u9054\u671F\u5F85\u56DE\u6570"
---

## 問題

公平なM面サイコロで前進し指定マスで開始点へ戻る。ゴール以上で終了する期待手数。

## API

`restart_die_road(trap,faces)`。マス $0,\ldots,N-1$ の罠を 0/1 で指定し、0 は安全とする。$N$ 以上に進むと終了。到達不能は `nullopt`、正だが数値範囲を超える場合は `overflow_error`。

## 計算量

時間 $O(N)$、空間 $O(\min(N,M))$（$M$ は面数）。

## なぜ正しいか

一度の帰還またはゴールまでを一区切りとする。各マスから一区切りに要する平均手数 $C$ とゴール確率 $p$ を後方から求めると答えは $C_0/p_0$。遷移は先の $M$ 個の正量の平均なので、二つのスタックによる区間和で減算による桁落ちを避ける。連続する罠が $M$ 個あればそこで完全に遮断され、なければ安全マスを辿る経路がある。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RestartDieRoad.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> trap{0,1,0};auto ans=restart_die_road(trap,2);
    assert(ans && std::abs(*ans-3.L)<1e-12L);
}
~~~
{% endraw %}
