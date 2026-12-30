---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_14.cpp
    title: tests/sequence_transport/batch2_14.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_14.cpp
    title: tests/sequence_transport/official2_14.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualXorTreeCutBudget.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualXorTreeCutBudget.hpp
  bundledCode: "#line 2 \"daily/algorithm/EqualXorTreeCutBudget.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualXorTreeCutBudget.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/EqualXorTreeCutBudget.hpp\"\
    \n\nnamespace eez::daily {\ninline bool equal_xor_tree_cut_budget(const std::vector<int>&\
    \ p,std::vector<std::uint64_t> value,int k){\n    using namespace transport_detail;\n\
    \    Tree t(p);check(value.size()==p.size());\n    if(t.n<2 || k<2)return false;\n\
    \    U x=0;for(U z:value)x^=z;\n    if(!x)return true;\n    if(k<3)return false;\n\
    \    int count=0;\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){\n\
    \        int v=*it;if(v==t.root)break;\n        if(value[v]==x){if(++count==2)return\
    \ true;}\n        else value[p[v]]^=value[v];\n    }\n    return false;\n}\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualXorTreeCutBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualXorTreeCutBudget.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline bool equal_xor_tree_cut_budget(const\
    \ std::vector<int>& p,std::vector<std::uint64_t> value,int k){\n    using namespace\
    \ transport_detail;\n    Tree t(p);check(value.size()==p.size());\n    if(t.n<2\
    \ || k<2)return false;\n    U x=0;for(U z:value)x^=z;\n    if(!x)return true;\n\
    \    if(k<3)return false;\n    int count=0;\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){\n\
    \        int v=*it;if(v==t.root)break;\n        if(value[v]==x){if(++count==2)return\
    \ true;}\n        else value[p[v]]^=value[v];\n    }\n    return false;\n}\n}\
    \ // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/EqualXorTreeCutBudget.hpp
  requiredBy:
  - tests/sequence_transport/official2_14.cpp
  - tests/sequence_transport/batch2_14.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualXorTreeCutBudget.hpp
layout: document
title: "\u5207\u65AD\u672C\u6570\u4E0A\u9650\u4ED8\u304D\u6728\u5206\u5272\u3067\u6210\
  \u5206 XOR \u3092\u3059\u3079\u3066\u4E00\u81F4\u3055\u305B\u308B\u5224\u5B9A"
---

## 問題

値付き木と K に対し、1 本以上 K−1 本以下の道路を切って全成分の XOR を等しくできるか判定する。

## API

`equal_xor_tree_cut_budget(parent, value, k)`。頂点値は `uint64_t`。木が 1 頂点または $K<2$ なら `false`。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

全体 XOR が 0 なら任意の 1 カットで等しくなる。非零 $X$ なら成分は奇数個かつ各 XOR は $X$。そのような分割の成分木から葉側に $X$ の塊を二つ順に切れる。下から $X$ が現れたらすぐ取り除いてよい：最適切断をその子孫の同値の塊に取り替えても、残部の XOR は変わらない。二回切れれば残りも $X$。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EqualXorTreeCutBudget.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(equal_xor_tree_cut_budget({-1,0,1},{7,7,7},3));
}
~~~
{% endraw %}
