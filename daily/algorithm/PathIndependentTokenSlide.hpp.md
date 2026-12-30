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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PathIndependentTokenSlide.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PathIndependentTokenSlide.hpp
  bundledCode: "#line 2 \"daily/algorithm/PathIndependentTokenSlide.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PathIndependentTokenSlide.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/PathIndependentTokenSlide.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct IndependentSlidePlan\
    \ {std::uint64_t moves=0; std::vector<std::pair<int,int>> runs;};\n// Slide one\
    \ occupied vertex by one edge at a time; no two occupied vertices may touch.\n\
    inline std::optional<IndependentSlidePlan> path_independent_token_slide(\n   \
    \     std::span<const int> occupied,std::span<const int> target) {\n    using\
    \ namespace transport_detail;\n    const int n=size(occupied.size()); check(target.size()==occupied.size());\n\
    \    auto positions=[n](auto a){\n        bits(a);\n        std::vector<int> x;\n\
    \        for(int i=0;i<n;++i) {\n            if(a[i]) {\n                check(!i\
    \ || !a[i-1]);\n                x.push_back(i);\n            }\n        }\n  \
    \      return x;\n    };\n    auto p=positions(occupied),q=positions(target);\n\
    \    if(p.size()!=q.size())return std::nullopt;\n    IndependentSlidePlan out;\n\
    \    auto move=[&](std::size_t i){out.moves+=static_cast<U>(std::max(p[i],q[i])-std::min(p[i],q[i]));\n\
    \        out.runs.emplace_back(p[i],q[i]);};\n    for(std::size_t i=0;i<p.size();++i)\
    \ if(q[i]<p[i]) move(i);\n    for(std::size_t i=p.size();i--;) if(q[i]>p[i]) move(i);\n\
    \    return out;\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PathIndependentTokenSlide.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PathIndependentTokenSlide.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct IndependentSlidePlan {std::uint64_t moves=0;\
    \ std::vector<std::pair<int,int>> runs;};\n// Slide one occupied vertex by one\
    \ edge at a time; no two occupied vertices may touch.\ninline std::optional<IndependentSlidePlan>\
    \ path_independent_token_slide(\n        std::span<const int> occupied,std::span<const\
    \ int> target) {\n    using namespace transport_detail;\n    const int n=size(occupied.size());\
    \ check(target.size()==occupied.size());\n    auto positions=[n](auto a){\n  \
    \      bits(a);\n        std::vector<int> x;\n        for(int i=0;i<n;++i) {\n\
    \            if(a[i]) {\n                check(!i || !a[i-1]);\n             \
    \   x.push_back(i);\n            }\n        }\n        return x;\n    };\n   \
    \ auto p=positions(occupied),q=positions(target);\n    if(p.size()!=q.size())return\
    \ std::nullopt;\n    IndependentSlidePlan out;\n    auto move=[&](std::size_t\
    \ i){out.moves+=static_cast<U>(std::max(p[i],q[i])-std::min(p[i],q[i]));\n   \
    \     out.runs.emplace_back(p[i],q[i]);};\n    for(std::size_t i=0;i<p.size();++i)\
    \ if(q[i]<p[i]) move(i);\n    for(std::size_t i=p.size();i--;) if(q[i]>p[i]) move(i);\n\
    \    return out;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PathIndependentTokenSlide.hpp
  requiredBy:
  - tests/sequence_transport/batch01.cpp
  timestamp: '2026-12-25 01:59:27+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PathIndependentTokenSlide.hpp
layout: document
title: "\u72EC\u7ACB\u96C6\u5408\u3092\u4FDD\u3064\u96A3\u63A5\u9802\u70B9\u3078\u306E\
  \u30C8\u30FC\u30AF\u30F3\u30B9\u30E9\u30A4\u30C9"
---

## 問題

道上の独立集合 $P,Q$ が与えられる。駒を隣へ1マスずつ動かし、途中も常に独立集合を保って $Q$ を作る最小回数を求める。

## API

`path_independent_token_slide(occupied,target)` は最小回数・同じ駒の連続移動をまとめた手順を返す。

各配置は0/1配列（1 が駒）。初期または目標が独立集合でなければ invalid_argument。個数違いなら nullopt。runs の (u,v) は u の駒を v まで1辺ずつ移す。

## 計算量

$N$ は頂点数。 時間 $O(N)$、補助領域 $O(N)$。

## なぜ正しいか

駒の追い越しはできず、左から同順位の駒の距離の和が下界。左へ移す駒を左から、残りの右へ移す駒を右から処理すると、進行方向の隣の駒は常に目標間隔以上だけ先にいるか、現在地から遠ざかる側にある。全ての中間状態が独立で下界を達成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PathIndependentTokenSlide.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,1,0,0}, q{0,1,0,0,1};
    auto plan=path_independent_token_slide(p,q);
    assert(plan && plan->moves==3);
}
~~~
{% endraw %}
