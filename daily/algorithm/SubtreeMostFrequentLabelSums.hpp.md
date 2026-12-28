---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_44.cpp
    title: tests/sequence_transport/batch2_44.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_44.cpp
    title: tests/sequence_transport/official2_44.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubtreeMostFrequentLabelSums.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubtreeMostFrequentLabelSums.hpp
  bundledCode: "#line 2 \"daily/algorithm/SubtreeMostFrequentLabelSums.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubtreeMostFrequentLabelSums.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SubtreeMostFrequentLabelSums.hpp\"\
    \n#include <map>\n#include <utility>\n\nnamespace eez::daily {\nstruct SubtreeMostFrequentLabelSums\
    \ {\n    static std::vector<std::int64_t> sums(const std::vector<int>&p,const\
    \ std::vector<std::int32_t>&a){\n        transport_detail::Tree t(p);transport_detail::check(a.size()==p.size());\n\
    \        struct Bag{std::map<std::int32_t,int>h;int mass=0,peak=0;std::int64_t\
    \ sum=0;\n            void add(std::int32_t k,int v){int f=(h[k]+=v);mass+=v;if(f>peak){peak=f;sum=k;}else\
    \ if(f==peak)sum+=k;}};\n        std::vector<Bag>b(t.n);std::vector<std::int64_t>out(t.n);\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;b[v].add(a[v],1);\n\
    \            for(int w:t.child[v]){if(b[v].mass<b[w].mass)std::swap(b[v],b[w]);for(auto[k,c]:b[w].h)b[v].add(k,c);b[w]=Bag{};}\n\
    \            out[v]=b[v].sum;\n        }\n        return out;\n    }\n};\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubtreeMostFrequentLabelSums.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubtreeMostFrequentLabelSums.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <map>\n#include <utility>\n\n\
    namespace eez::daily {\nstruct SubtreeMostFrequentLabelSums {\n    static std::vector<std::int64_t>\
    \ sums(const std::vector<int>&p,const std::vector<std::int32_t>&a){\n        transport_detail::Tree\
    \ t(p);transport_detail::check(a.size()==p.size());\n        struct Bag{std::map<std::int32_t,int>h;int\
    \ mass=0,peak=0;std::int64_t sum=0;\n            void add(std::int32_t k,int v){int\
    \ f=(h[k]+=v);mass+=v;if(f>peak){peak=f;sum=k;}else if(f==peak)sum+=k;}};\n  \
    \      std::vector<Bag>b(t.n);std::vector<std::int64_t>out(t.n);\n        for(auto\
    \ it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;b[v].add(a[v],1);\n \
    \           for(int w:t.child[v]){if(b[v].mass<b[w].mass)std::swap(b[v],b[w]);for(auto[k,c]:b[w].h)b[v].add(k,c);b[w]=Bag{};}\n\
    \            out[v]=b[v].sum;\n        }\n        return out;\n    }\n};\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SubtreeMostFrequentLabelSums.hpp
  requiredBy:
  - tests/sequence_transport/batch2_44.cpp
  - tests/sequence_transport/official2_44.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubtreeMostFrequentLabelSums.hpp
layout: document
title: "\u5404\u90E8\u5206\u6728\u306E\u6700\u591A\u51FA\u73FE\u30E9\u30D9\u30EB\u306E\
  \u5408\u8A08"
---

## 問題

各頂点が一つの整数ラベルを持つ根付き木に対して、各部分木で最頻度の異なるラベルをすべて足す。

## API

`sums(parent,label)` は符号付き32ビットのラベルを受け取り、64ビットの和を返す。各ラベルは同率なら一回だけ加える。

## 計算量

時間 \(O(N\log^2 N)\)、空間 \(O(N)\)。

## なぜ正しいか

各部分木でラベル別の正確な出現数と最多頻度を持つ。小さい子の袋を大きい袋に併合する際、増えたラベルだけで最多と同率和を更新できる。袋の大小は総頂点数で選ぶため、移された要素を含む袋は一回ごとに倍以上になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SubtreeMostFrequentLabelSums.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=SubtreeMostFrequentLabelSums::sums({-1,0,0,0},{3,2,3,2});
    assert(z[0]==5);
}
~~~
{% endraw %}
