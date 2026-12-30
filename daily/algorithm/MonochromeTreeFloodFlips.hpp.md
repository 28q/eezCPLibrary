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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeTreeFloodFlips.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeTreeFloodFlips.hpp
  bundledCode: "#line 2 \"daily/algorithm/MonochromeTreeFloodFlips.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeTreeFloodFlips.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MonochromeTreeFloodFlips.hpp\"\
    \n\nnamespace eez::daily {\ninline int monochrome_tree_flood_flips(const std::vector<int>&\
    \ p,const std::vector<int>& color) {\n    using namespace transport_detail;\n\
    \    Tree t(p);check(p.size()==color.size());bits(color);\n    std::vector<int>\
    \ down(t.n);int diameter=0;\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){\n\
    \        int v=*it;\n        for(int u:t.child[v]){int z=down[u]+(color[u]!=color[v]);diameter=std::max(diameter,down[v]+z);down[v]=std::max(down[v],z);}\n\
    \    }\n    return diameter/2+diameter%2;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeTreeFloodFlips.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeTreeFloodFlips.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline int monochrome_tree_flood_flips(const\
    \ std::vector<int>& p,const std::vector<int>& color) {\n    using namespace transport_detail;\n\
    \    Tree t(p);check(p.size()==color.size());bits(color);\n    std::vector<int>\
    \ down(t.n);int diameter=0;\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){\n\
    \        int v=*it;\n        for(int u:t.child[v]){int z=down[u]+(color[u]!=color[v]);diameter=std::max(diameter,down[v]+z);down[v]=std::max(down[v],z);}\n\
    \    }\n    return diameter/2+diameter%2;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MonochromeTreeFloodFlips.hpp
  requiredBy:
  - tests/sequence_transport/official2_14.cpp
  - tests/sequence_transport/batch2_14.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonochromeTreeFloodFlips.hpp
layout: document
title: "\u540C\u5024\u9023\u7D50\u6210\u5206\u306E\u4E8C\u5024\u53CD\u8EE2\u306B\u3088\
  \u308B\u6728\u5168\u4F53\u540C\u5024\u5316\u306E\u6700\u5C11\u56DE\u6570"
---

## 問題

白黒の木に対し、単色連結成分を選んで色を反転する操作の最少回数を求める。

## API

`monochrome_tree_flood_flips(parent, color)`。頂点色は 0/1。移動位置は毎回自由。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

同色辺を縮約した木の直径を $D$ とする。直径路上の色境界は一度に高々二つ消えるので $\lceil D/2\rceil$ 手以上。中心成分を反転し続けると 1 手で隣接成分をすべて吸収し、半径回で完了する。実装は異色辺を 1、同色辺を 0 とした重み付き直径を木 DP で得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MonochromeTreeFloodFlips.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(monochrome_tree_flood_flips({-1,0,1,2},{0,1,0,1})==2);
}
~~~
{% endraw %}
