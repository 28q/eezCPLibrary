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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TreePebbleGather.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreePebbleGather.hpp
  bundledCode: "#line 2 \"daily/algorithm/TreePebbleGather.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreePebbleGather.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TreePebbleGather.hpp\"\
    \n\nnamespace eez::daily {\nstruct TreePebbleGather {std::uint64_t collected;std::vector<std::uint64_t>\
    \ trips;};\n// Consume k[v] units at v and create one unit at its parent.\ninline\
    \ TreePebbleGather tree_pebble_gather(std::span<const int> parent,\n        std::span<const\
    \ std::uint64_t> stock,std::span<const std::uint64_t> k) {\n    using namespace\
    \ transport_detail;\n    Tree t(parent);check(stock.size()==parent.size() && k.size()==stock.size());\n\
    \    // Work with quotients and remainders, so a child with k>1 can temporarily\n\
    \    // hold more than UINT64_MAX without an intermediate stock overflow.\n  \
    \  std::vector<U> carry(t.n),rem(t.n);\n    auto insert=[&](int v,U amount){\n\
    \        if(v==t.root){carry[v]=add(carry[v],amount);return;}\n        check(k[v]!=0);carry[v]=add(carry[v],amount/k[v]);const\
    \ U r=amount%k[v];\n        if(r>=k[v]-rem[v]){carry[v]=add(carry[v],1);rem[v]=r-(k[v]-rem[v]);}\n\
    \        else rem[v]+=r;\n    };\n    for(int v=0;v<t.n;++v) insert(v,stock[v]);\n\
    \    for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(*it!=t.root)insert(parent[*it],carry[*it]);\n\
    \    const U all=carry[t.root];carry[t.root]=0;return {all,std::move(carry)};\n\
    }\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreePebbleGather.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TreePebbleGather.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct TreePebbleGather\
    \ {std::uint64_t collected;std::vector<std::uint64_t> trips;};\n// Consume k[v]\
    \ units at v and create one unit at its parent.\ninline TreePebbleGather tree_pebble_gather(std::span<const\
    \ int> parent,\n        std::span<const std::uint64_t> stock,std::span<const std::uint64_t>\
    \ k) {\n    using namespace transport_detail;\n    Tree t(parent);check(stock.size()==parent.size()\
    \ && k.size()==stock.size());\n    // Work with quotients and remainders, so a\
    \ child with k>1 can temporarily\n    // hold more than UINT64_MAX without an\
    \ intermediate stock overflow.\n    std::vector<U> carry(t.n),rem(t.n);\n    auto\
    \ insert=[&](int v,U amount){\n        if(v==t.root){carry[v]=add(carry[v],amount);return;}\n\
    \        check(k[v]!=0);carry[v]=add(carry[v],amount/k[v]);const U r=amount%k[v];\n\
    \        if(r>=k[v]-rem[v]){carry[v]=add(carry[v],1);rem[v]=r-(k[v]-rem[v]);}\n\
    \        else rem[v]+=r;\n    };\n    for(int v=0;v<t.n;++v) insert(v,stock[v]);\n\
    \    for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(*it!=t.root)insert(parent[*it],carry[*it]);\n\
    \    const U all=carry[t.root];carry[t.root]=0;return {all,std::move(carry)};\n\
    }\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TreePebbleGather.hpp
  requiredBy:
  - tests/sequence_transport/batch01.cpp
  timestamp: '2026-12-25 01:47:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TreePebbleGather.hpp
layout: document
title: "\u6728\u4E0A\u306E\u7247\u65B9\u5411\u306E\u30C8\u30FC\u30AF\u30F3\u4F75\u5408\
  \u306B\u3088\u308B\u96C6\u7D04"
---

## 問題

木の初期石数と各頂点の交換レート $k_v$ が与えられる。非根 $v$ の石を $k_v$ 個消費して親に1個作る操作で、根に集められる最大個数を求める。

## API

`tree_pebble_gather(parent,stock,k)` は根の最大個数・各頂点の圧縮操作回数を返す。

stock と k は uint64_t 配列。非根の k は1以上。trips[v] 回を子から順に実行する。根の trips は0。答えや返却する操作回数が uint64_t に入らなければ overflow_error。

親配列は0始まりで、根だけ `-1` とする。空の木、閉路、範囲外の親は `invalid_argument`。

## 計算量

$N$ は頂点数。 時間 $O(N)$、補助領域 $O(N)$。

## なぜ正しいか

子で余った石は他へ動かせず、子から親へ送る量を増やしても損はない。後順で使える商を全て送り、端数はその場に残す。実装は商と余りを別々に加えて、一時的な石数だけが大きくなっても計算する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreePebbleGather.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> parent{-1,0,1};
    std::vector<std::uint64_t> p{0,0,8}, k{0,2,2};
    auto r=tree_pebble_gather(parent,p,k);
    assert(r.collected==2 && r.trips[2]==4);
}
~~~
{% endraw %}
