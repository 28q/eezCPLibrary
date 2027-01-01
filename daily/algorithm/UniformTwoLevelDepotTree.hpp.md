---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_32.cpp
    title: tests/sequence_transport/batch2_32.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_32.cpp
    title: tests/sequence_transport/official2_32.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformTwoLevelDepotTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformTwoLevelDepotTree.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniformTwoLevelDepotTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformTwoLevelDepotTree.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/UniformTwoLevelDepotTree.hpp\"\
    \n#include <optional>\n#include <functional>\n\nnamespace eez::daily {\nstruct\
    \ UniformTwoLevelDepotTree {\n    struct Plan{int size,center,arms,leaves_per_arm;};\n\
    \    static std::optional<Plan> maximum(std::span<const int> p){\n        transport_detail::Tree\
    \ t(p);Plan best{0,-1,0,0};std::vector<int>d(t.n);\n        for(int v=0;v<t.n;++v)d[v]=int(t.child[v].size())+(p[v]>=0);\n\
    \        for(int u=0;u<t.n;++u){std::vector<int>a;for(int j:t.child[u])a.push_back(d[j]-1);if(p[u]>=0)a.push_back(d[p[u]]-1);\n\
    \            std::sort(a.begin(),a.end(),std::greater<int>{});for(std::size_t\
    \ i=0;i<a.size()&&a[i]>0;++i){int x=int(i+1),y=a[i],n=1+x*(1+y);if(n>best.size)best={n,u,x,y};}}\n\
    \        if(!best.size)return {};\n        return best;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformTwoLevelDepotTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformTwoLevelDepotTree.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <functional>\n\
    \nnamespace eez::daily {\nstruct UniformTwoLevelDepotTree {\n    struct Plan{int\
    \ size,center,arms,leaves_per_arm;};\n    static std::optional<Plan> maximum(std::span<const\
    \ int> p){\n        transport_detail::Tree t(p);Plan best{0,-1,0,0};std::vector<int>d(t.n);\n\
    \        for(int v=0;v<t.n;++v)d[v]=int(t.child[v].size())+(p[v]>=0);\n      \
    \  for(int u=0;u<t.n;++u){std::vector<int>a;for(int j:t.child[u])a.push_back(d[j]-1);if(p[u]>=0)a.push_back(d[p[u]]-1);\n\
    \            std::sort(a.begin(),a.end(),std::greater<int>{});for(std::size_t\
    \ i=0;i<a.size()&&a[i]>0;++i){int x=int(i+1),y=a[i],n=1+x*(1+y);if(n>best.size)best={n,u,x,y};}}\n\
    \        if(!best.size)return {};\n        return best;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/UniformTwoLevelDepotTree.hpp
  requiredBy:
  - tests/sequence_transport/official2_32.cpp
  - tests/sequence_transport/batch2_32.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformTwoLevelDepotTree.hpp
layout: document
title: "\u6728\u304B\u3089\u9AD8\u30552\u306E\u7B49\u5206\u5C90\u90E8\u5206\u6728\u3092\
  \u62BD\u51FA\u3059\u308B\u6700\u5927\u9802\u70B9\u6570"
---

## 問題

木の中に、中心から $x$ 本の枝を出し、各枝にちょうど $y$ 枚の葉を付けた部分木を残す。正の $x,y$ を選んで残せる駅数の最大値と中心を求める。

## API

`maximum(parent)` は最適な `{size, center, arms, leaves_per_arm}` を一つ返す。該当する三駅以上の形がなければ `nullopt`。残す形は連結なので他頂点を除去するだけでよい。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

中心候補の各隣接駅 $v$ には、中心のほかに次数から一を引いた数の隣接駅がある。木なので異なる枝の候補葉は重ならない。大きい順の $x$ 番目を $y$ に選べば、その枝数での最大の一様葉数になる。各中心・各 $x$ を試す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniformTwoLevelDepotTree.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0,1,1,2,2};auto a=UniformTwoLevelDepotTree::maximum(p);
    assert(a && a->size==7 && a->arms==2 && a->leaves_per_arm==2);
}
~~~
{% endraw %}
