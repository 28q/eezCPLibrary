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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TreeHoleSlide.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeHoleSlide.hpp
  bundledCode: "#line 2 \"daily/algorithm/TreeHoleSlide.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeHoleSlide.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TreeHoleSlide.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\n// Swap the sole blank (-1) with\
    \ one neighbor; repeated nonblank labels are allowed.\ninline std::optional<std::vector<int>>\
    \ tree_hole_slide(std::span<const int> parent,\n        std::span<const int> p,std::span<const\
    \ int> q) {\n    using namespace transport_detail;\n    Tree t(parent); check(p.size()==parent.size()\
    \ && q.size()==p.size());\n    auto hole=[](auto a){ auto it=std::find(a.begin(),a.end(),-1);\n\
    \        check(it!=a.end() && std::find(it+1,a.end(),-1)==a.end()); return int(it-a.begin());\
    \ };\n    int x=hole(p),y=hole(q); std::vector<int> a,b;\n    while(x!=y) {\n\
    \        if(t.depth[x]>=t.depth[y]) {a.push_back(x);x=parent[x];}\n        else\
    \ {b.push_back(y);y=parent[y];}\n    }\n    a.push_back(x);a.insert(a.end(),b.rbegin(),b.rend());\n\
    \    std::vector<int> res(p.begin(),p.end());\n    for(std::size_t i=1;i<a.size();++i)\
    \ std::swap(res[a[i-1]],res[a[i]]);\n    if(!std::equal(res.begin(),res.end(),q.begin()))\
    \ return std::nullopt;\n    return a; // blank positions including its starting\
    \ vertex\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeHoleSlide.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TreeHoleSlide.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\n// Swap the sole blank (-1) with one neighbor; repeated nonblank labels are\
    \ allowed.\ninline std::optional<std::vector<int>> tree_hole_slide(std::span<const\
    \ int> parent,\n        std::span<const int> p,std::span<const int> q) {\n   \
    \ using namespace transport_detail;\n    Tree t(parent); check(p.size()==parent.size()\
    \ && q.size()==p.size());\n    auto hole=[](auto a){ auto it=std::find(a.begin(),a.end(),-1);\n\
    \        check(it!=a.end() && std::find(it+1,a.end(),-1)==a.end()); return int(it-a.begin());\
    \ };\n    int x=hole(p),y=hole(q); std::vector<int> a,b;\n    while(x!=y) {\n\
    \        if(t.depth[x]>=t.depth[y]) {a.push_back(x);x=parent[x];}\n        else\
    \ {b.push_back(y);y=parent[y];}\n    }\n    a.push_back(x);a.insert(a.end(),b.rbegin(),b.rend());\n\
    \    std::vector<int> res(p.begin(),p.end());\n    for(std::size_t i=1;i<a.size();++i)\
    \ std::swap(res[a[i-1]],res[a[i]]);\n    if(!std::equal(res.begin(),res.end(),q.begin()))\
    \ return std::nullopt;\n    return a; // blank positions including its starting\
    \ vertex\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TreeHoleSlide.hpp
  requiredBy:
  - tests/sequence_transport/batch01.cpp
  timestamp: '2026-12-25 01:47:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TreeHoleSlide.hpp
layout: document
title: "\u6728\u4E0A\u306E\u4E00\u7A7A\u9802\u70B9\u3068\u306E\u96A3\u63A5\u4EA4\u63DB\
  \u306B\u3088\u308B\u914D\u7F6E\u5909\u63DB"
---

## 問題

木上の配置 $P,Q$ はそれぞれ空きマスを1個持つ。空きマスと隣の駒を交換して $Q$ にできるかを求める。

## API

`tree_hole_slide(parent,p,q)` は可能なら最短経路（空きマスが通る頂点列）を返す。

ラベルは int、空きマスを −1 とする。他の値は重複してよい。戻り値は optional<vector<int>>。経路の先頭は初期空所。操作回数は頂点数から1を引く。

親配列は0始まりで、根だけ `-1` とする。空の木、閉路、範囲外の親は `invalid_argument`。

## 計算量

$N$ は頂点数。 時間 $O(N)$、補助領域 $O(N)$。

## なぜ正しいか

木の歩道から直前の辺を戻る往復を削っても配置は変わらない。残るのは始点と終点の間の唯一の単純路なので、その通りに交換した結果と目標を比較すれば必要十分。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeHoleSlide.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> parent{-1,0,1}, p{-1,4,5}, q{4,5,-1};
    auto path=tree_hole_slide(parent,p,q);
    assert(path && *path==std::vector<int>({0,1,2}));
}
~~~
{% endraw %}
