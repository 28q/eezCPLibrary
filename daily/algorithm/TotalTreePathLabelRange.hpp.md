---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TotalTreePathLabelRange.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TotalTreePathLabelRange.hpp
  bundledCode: "#line 2 \"daily/algorithm/TotalTreePathLabelRange.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TotalTreePathLabelRange.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/data-structure/UnionFind.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 7 \"daily/data-structure/UnionFind.hpp\"\n#include <utility>\n\
    #line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit\
    \ UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}\n\n\
    \    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
    \ >= 0) {\n            const auto p = parent_[x];\n            if (parent_[p]\
    \ >= 0) parent_[x] = parent_[p];\n            x = p;\n        }\n        return\
    \ x;\n    }\n    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x)\
    \ == leader(y); }\n    bool merge(std::int32_t x, std::int32_t y) noexcept {\n\
    \        x = leader(x); y = leader(y);\n        if (x == y) return false;\n  \
    \      if (parent_[x] > parent_[y]) std::swap(x, y);\n        parent_[x] += parent_[y];\n\
    \        parent_[y] = x;\n        --components_;\n        return true;\n    }\n\
    \    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)];\
    \ }\n    std::uint32_t component_count() const noexcept { return components_;\
    \ }\n\n    std::vector<std::vector<std::int32_t>> groups() {\n        std::vector<std::vector<std::int32_t>>\
    \ result;\n        result.reserve(components_);\n        std::vector<std::int32_t>\
    \ id(parent_.size(), -1);\n        for (std::int32_t v = 0; std::size_t(v) < parent_.size();\
    \ ++v) {\n            const auto r = leader(v);\n            if (id[r] < 0) {\n\
    \                id[r] = static_cast<std::int32_t>(result.size());\n         \
    \       result.emplace_back().reserve(-parent_[r]);\n            }\n         \
    \   result[id[r]].push_back(v);\n        }\n        return result;\n    }\n\n\
    private:\n    static std::size_t checked(std::uint32_t n) {\n        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"UnionFind size\");\n        return n;\n\
    \    }\n    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n\
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/TotalTreePathLabelRange.hpp\"\
    \n#include <numeric>\n\nnamespace eez::daily {\nstruct TotalTreePathLabelRange\
    \ {\n    static std::uint64_t sum(const std::vector<int>&p,const std::vector<std::int32_t>&a){\n\
    \        using U=std::uint64_t;transport_detail::Tree t(p);transport_detail::check(a.size()==p.size());\n\
    \        std::vector<int>ord(t.n);std::iota(ord.begin(),ord.end(),0);std::sort(ord.begin(),ord.end(),[&](int\
    \ x,int y){return a[x]<a[y];});\n        auto pairs=[&](bool down){UnionFind uf(t.n);std::vector<bool>live(t.n);std::vector<U>\
    \ out(t.n);U s=0;\n            for(int z=0;z<t.n;++z){int i=down?t.n-1-z:z,v=ord[i];live[v]=true;\n\
    \                auto join=[&](int w){if(w>=0&&live[w]){s+=U(uf.size(v))*uf.size(w);uf.merge(v,w);}};\n\
    \                join(p[v]);for(int w:t.child[v])join(w);out[i]=s;\n         \
    \   }\n            return out;\n        };\n        auto lo=pairs(false),hi=pairs(true);U\
    \ all=U(t.n)*(t.n-1)/2,ans=0;\n        for(int i=1;i<t.n;++i){U width=std::int64_t(a[ord[i]])-a[ord[i-1]],cnt=all-lo[i-1]-hi[i];\n\
    \            if(cnt&&width>(std::numeric_limits<U>::max()-ans)/cnt)throw std::overflow_error(\"\
    tree path ranges\");\n            ans+=width*cnt;\n        }\n        return ans;\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TotalTreePathLabelRange.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TotalTreePathLabelRange.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <numeric>\n\nnamespace eez::daily {\nstruct TotalTreePathLabelRange\
    \ {\n    static std::uint64_t sum(const std::vector<int>&p,const std::vector<std::int32_t>&a){\n\
    \        using U=std::uint64_t;transport_detail::Tree t(p);transport_detail::check(a.size()==p.size());\n\
    \        std::vector<int>ord(t.n);std::iota(ord.begin(),ord.end(),0);std::sort(ord.begin(),ord.end(),[&](int\
    \ x,int y){return a[x]<a[y];});\n        auto pairs=[&](bool down){UnionFind uf(t.n);std::vector<bool>live(t.n);std::vector<U>\
    \ out(t.n);U s=0;\n            for(int z=0;z<t.n;++z){int i=down?t.n-1-z:z,v=ord[i];live[v]=true;\n\
    \                auto join=[&](int w){if(w>=0&&live[w]){s+=U(uf.size(v))*uf.size(w);uf.merge(v,w);}};\n\
    \                join(p[v]);for(int w:t.child[v])join(w);out[i]=s;\n         \
    \   }\n            return out;\n        };\n        auto lo=pairs(false),hi=pairs(true);U\
    \ all=U(t.n)*(t.n-1)/2,ans=0;\n        for(int i=1;i<t.n;++i){U width=std::int64_t(a[ord[i]])-a[ord[i-1]],cnt=all-lo[i-1]-hi[i];\n\
    \            if(cnt&&width>(std::numeric_limits<U>::max()-ans)/cnt)throw std::overflow_error(\"\
    tree path ranges\");\n            ans+=width*cnt;\n        }\n        return ans;\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/TotalTreePathLabelRange.hpp
  requiredBy:
  - tests/sequence_transport/batch2_44.cpp
  - tests/sequence_transport/official2_44.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TotalTreePathLabelRange.hpp
layout: document
title: "\u6728\u4E0A\u306E\u5168\u7D4C\u8DEF\u306E\u6700\u5927\u5024\u3068\u6700\u5C0F\
  \u5024\u306E\u5DEE\u306E\u7DCF\u548C"
---

## 問題

整数ラベル付き木に対し、異なる二頂点を結ぶ道の最大値と最小値の差を全頂点対について合計する。

## API

`sum(parent,labels)` は符号付き32ビット列を取る。答えが64ビット符号なし整数に収まらなければ `overflow_error`。

## 計算量

時間 \(O(N\log N)\)、空間 \(O(N)\)。

## なぜ正しいか

相異なるラベルの連続二値 \(x<y\) の間を道が跨ぐなら、その道は \(y-x\) だけ寄与する。全頂点対から、全ラベルが低い道と高い道を引けば跨ぐ対の数。これらはそれぞれ昇順・降順の頂点追加で得る誘導森の連結頂点対数である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TotalTreePathLabelRange.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(TotalTreePathLabelRange::sum({-1,0,0},{0,2,4})==10);
}
~~~
{% endraw %}
