---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_35.cpp
    title: tests/sequence_transport/batch2_35.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_35.cpp
    title: tests/sequence_transport/official2_35.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformLeafDepthPruning.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformLeafDepthPruning.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniformLeafDepthPruning.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformLeafDepthPruning.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/UniformLeafDepthPruning.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct UniformLeafDepthPruning\
    \ {\n    struct Result {int removed,depth;};\n    static Result minimum(const\
    \ std::vector<int>& parent) {\n        using namespace transport_detail;Tree t(parent);auto\
    \ hi=t.depth;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it) if(parent[*it]>=0)\n\
    \            hi[parent[*it]]=std::max(hi[parent[*it]],hi[*it]);\n        std::vector<int>\
    \ delta(std::size_t(t.n)+1);\n        for(int v=0;v<t.n;++v){++delta[t.depth[v]];--delta[std::size_t(hi[v])+1];}\n\
    \        int kept=0,best=0,depth=0;for(int d=0;d<t.n;++d){kept+=delta[d];if(kept>best){best=kept;depth=d;}}\n\
    \        return {t.n-best,depth};\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformLeafDepthPruning.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformLeafDepthPruning.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct UniformLeafDepthPruning {\n    struct Result {int removed,depth;};\n\
    \    static Result minimum(const std::vector<int>& parent) {\n        using namespace\
    \ transport_detail;Tree t(parent);auto hi=t.depth;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it)\
    \ if(parent[*it]>=0)\n            hi[parent[*it]]=std::max(hi[parent[*it]],hi[*it]);\n\
    \        std::vector<int> delta(std::size_t(t.n)+1);\n        for(int v=0;v<t.n;++v){++delta[t.depth[v]];--delta[std::size_t(hi[v])+1];}\n\
    \        int kept=0,best=0,depth=0;for(int d=0;d<t.n;++d){kept+=delta[d];if(kept>best){best=kept;depth=d;}}\n\
    \        return {t.n-best,depth};\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/UniformLeafDepthPruning.hpp
  requiredBy:
  - tests/sequence_transport/batch2_35.cpp
  - tests/sequence_transport/official2_35.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformLeafDepthPruning.hpp
layout: document
title: "\u5168\u8449\u306E\u6DF1\u3055\u304C\u4E00\u81F4\u3059\u308B\u3088\u3046\u306B\
  \u6728\u306E\u8449\u3092\u524A\u9664\u3059\u308B\u6700\u5C11\u56DE\u6570"
---

## 問題

根付き木の非根の葉を一つずつ除く。残った葉すべての深さが同じになるまでの最小削除数を求める。

## API

`UniformLeafDepthPruning::minimum(parent)` は `{removed,depth}` を返す。親配列は 0 始まりで、根だけを `-1` とする。1 頂点も許す。

## 計算量

頂点数を $N$ として時間・空間ともに $O(N)$。

## なぜ正しいか

葉の目標深度を $d$ とする。元の木の頂点 $v$ を残せる条件は、その深さが $d$ 以下で、部分木の最大深さが $d$ 以上であること。この条件を満たすすべての頂点は根への道ごと残せる。各頂点が寄与する深度区間を差分で加算し、残る頂点数が最大の深度を採る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniformLeafDepthPruning.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0,1,3};
    auto a=UniformLeafDepthPruning::minimum(p);
    assert(a.removed==1 && a.depth==3);
}
~~~
{% endraw %}
