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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TreePathReorientation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreePathReorientation.hpp
  bundledCode: "#line 2 \"daily/algorithm/TreePathReorientation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreePathReorientation.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TreePathReorientation.hpp\"\
    \n\nnamespace eez::daily {\n// Bit at a nonroot vertex: 1 = child -> parent, 0\
    \ = parent -> child.\ninline std::vector<std::vector<int>> tree_path_reorient(std::span<const\
    \ int> parent,\n        std::span<const int> before,std::span<const int> after)\
    \ {\n    using namespace transport_detail;\n    Tree t(parent);check(before.size()==parent.size()\
    \ && after.size()==parent.size());\n    bits(before);bits(after);\n    std::vector<std::vector<int>>\
    \ in(t.n),out(t.n),ans;\n    std::vector<int> dest(t.n),next(t.n,-1),start(t.n,-1);\n\
    \    for(int i=0;i<t.n;++i) if(i!=t.root && before[i]!=after[i]) {\n        const\
    \ int x=before[i]?i:parent[i], y=before[i]?parent[i]:i;\n        in[y].push_back(i);out[x].push_back(i);dest[i]=y;\n\
    \    }\n    for(int v=0;v<t.n;++v) {\n        auto len=std::min(in[v].size(),out[v].size());\n\
    \        for(std::size_t i=0;i<len;++i)next[in[v][i]]=out[v][i];\n        for(std::size_t\
    \ i=len;i<out[v].size();++i)start[out[v][i]]=v;\n    }\n    for(int i=0;i<t.n;++i)if(start[i]!=-1)\
    \ {\n        auto& row=ans.emplace_back();row.push_back(start[i]);\n        for(int\
    \ e=i;e!=-1;e=next[e])row.push_back(dest[e]);\n    }\n    return ans;\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreePathReorientation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TreePathReorientation.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\n// Bit at a nonroot\
    \ vertex: 1 = child -> parent, 0 = parent -> child.\ninline std::vector<std::vector<int>>\
    \ tree_path_reorient(std::span<const int> parent,\n        std::span<const int>\
    \ before,std::span<const int> after) {\n    using namespace transport_detail;\n\
    \    Tree t(parent);check(before.size()==parent.size() && after.size()==parent.size());\n\
    \    bits(before);bits(after);\n    std::vector<std::vector<int>> in(t.n),out(t.n),ans;\n\
    \    std::vector<int> dest(t.n),next(t.n,-1),start(t.n,-1);\n    for(int i=0;i<t.n;++i)\
    \ if(i!=t.root && before[i]!=after[i]) {\n        const int x=before[i]?i:parent[i],\
    \ y=before[i]?parent[i]:i;\n        in[y].push_back(i);out[x].push_back(i);dest[i]=y;\n\
    \    }\n    for(int v=0;v<t.n;++v) {\n        auto len=std::min(in[v].size(),out[v].size());\n\
    \        for(std::size_t i=0;i<len;++i)next[in[v][i]]=out[v][i];\n        for(std::size_t\
    \ i=len;i<out[v].size();++i)start[out[v][i]]=v;\n    }\n    for(int i=0;i<t.n;++i)if(start[i]!=-1)\
    \ {\n        auto& row=ans.emplace_back();row.push_back(start[i]);\n        for(int\
    \ e=i;e!=-1;e=next[e])row.push_back(dest[e]);\n    }\n    return ans;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TreePathReorientation.hpp
  requiredBy:
  - tests/sequence_transport/batch01.cpp
  timestamp: '2026-12-25 01:47:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TreePathReorientation.hpp
layout: document
title: "\u6709\u5411\u6728\u306E\u30D1\u30B9\u5168\u8FBA\u53CD\u8EE2\u306B\u3088\u308B\
  \u8FBA\u5411\u304D\u5909\u63DB"
---

## 問題

同じ木の2通りの辺の向き $P,Q$ が与えられる。現在の向きに沿う単純路を選び、全辺を一度に反転させて $Q$ を作る最小回数を求める。

## API

`tree_path_reorient(parent,before,after)` は最小本数の有向路と各頂点列を返す。

根以外の v で 1 は v→parent[v]、0 は逆。根の成分は0/1の任意値で結果に影響しない。辺の向きがもとから一致する場合は空の vector<vector<int>> を返す。

親配列は0始まりで、根だけ `-1` とする。空の木、閉路、範囲外の親は `invalid_argument`。

## 計算量

$N$ は頂点数。 時間 $O(N)$、補助領域 $O(N)$。

## なぜ正しいか

向きの違う辺のみを初期方向に取る。この有向森の各頂点で入辺と出辺を対にすると、有向路に分解できる。反転1回では両端の出次数だけが各1変わるので、正の出次数超過の総和より少ない路にはできない。構成はこの下界と一致する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreePathReorientation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> parent{-1,0,1}, before{0,0,0}, after{0,1,1};
    auto paths=tree_path_reorient(parent,before,after);
    assert(paths.size()==1 && paths.front()==std::vector<int>({0,1,2}));
}
~~~
{% endraw %}
