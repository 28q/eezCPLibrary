---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_17.cpp
    title: tests/sequence_transport/batch2_17.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_17.cpp
    title: tests/sequence_transport/official2_17.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NoRevisitTreeJumpProbability.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoRevisitTreeJumpProbability.hpp
  bundledCode: "#line 2 \"daily/algorithm/NoRevisitTreeJumpProbability.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NoRevisitTreeJumpProbability.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/NoRevisitTreeJumpProbability.hpp\"\
    \n\nnamespace eez::daily {\nstruct TreeJumpProbability{\n    bool positive;std::vector<int>\
    \ denominator_factors;\n    long double approximate()const{if(!positive)return\
    \ 0;long double p=1;for(int f:denominator_factors)p/=f;return p;}\n};\ninline\
    \ TreeJumpProbability no_revisit_tree_jump_probability(const std::vector<int>&\
    \ p,int target,std::uint64_t time){\n    using namespace transport_detail;Tree\
    \ t(p);check(target>=0 && target<t.n);U depth=U(t.depth[target]);\n    if(time<depth\
    \ || (time>depth && !t.child[target].empty()))return {false,{}};\n    TreeJumpProbability\
    \ ans{true,{}};\n    for(int v=target;v!=t.root;v=p[v]){int k=size(t.child[p[v]].size());if(k>1)ans.denominator_factors.push_back(k);}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoRevisitTreeJumpProbability.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoRevisitTreeJumpProbability.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct TreeJumpProbability{\n\
    \    bool positive;std::vector<int> denominator_factors;\n    long double approximate()const{if(!positive)return\
    \ 0;long double p=1;for(int f:denominator_factors)p/=f;return p;}\n};\ninline\
    \ TreeJumpProbability no_revisit_tree_jump_probability(const std::vector<int>&\
    \ p,int target,std::uint64_t time){\n    using namespace transport_detail;Tree\
    \ t(p);check(target>=0 && target<t.n);U depth=U(t.depth[target]);\n    if(time<depth\
    \ || (time>depth && !t.child[target].empty()))return {false,{}};\n    TreeJumpProbability\
    \ ans{true,{}};\n    for(int v=target;v!=t.root;v=p[v]){int k=size(t.child[p[v]].size());if(k>1)ans.denominator_factors.push_back(k);}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/NoRevisitTreeJumpProbability.hpp
  requiredBy:
  - tests/sequence_transport/official2_17.cpp
  - tests/sequence_transport/batch2_17.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NoRevisitTreeJumpProbability.hpp
layout: document
title: "\u672A\u8A2A\u554F\u96A3\u63A5\u9802\u70B9\u3078\u306E\u4E00\u69D8\u79FB\u52D5\
  \u306E\u6307\u5B9A\u6642\u523B\u78BA\u7387\uFF08\u6728\uFF09"
---

## 問題

木の根から毎秒、未訪問の隣接点を等確率で一つ選ぶ。行き止まりなら停止するとき、時刻 T に指定点にいる確率を求める。

## API

`no_revisit_tree_jump_probability(parent, target, t)` は `{positive, denominator_factors}`。正なら分子は 1、分母は正の整数の積。`approximate()` が `long double` 近似を返す（極小値は 0 に丸め得る）。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

訪問済みの親へは戻れないので、根から目的点へ至る唯一の道を選び続ける必要がある。各辺を選ぶ確率は親の子数の逆数。到着前、または子を持つ点に到着した後の時刻ではその点にいない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NoRevisitTreeJumpProbability.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=no_revisit_tree_jump_probability({-1,0,0,1},3,8);
    assert(z.positive && z.approximate()==0.5L);
}
~~~
{% endraw %}
