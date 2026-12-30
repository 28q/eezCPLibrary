---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_38.cpp
    title: tests/sequence_transport/batch2_38.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_38.cpp
    title: tests/sequence_transport/official2_38.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LevelEqualizingWaterContainers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LevelEqualizingWaterContainers.hpp
  bundledCode: "#line 2 \"daily/algorithm/LevelEqualizingWaterContainers.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/LevelEqualizingWaterContainers.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LevelEqualizingWaterContainers.hpp\"\
    \n#include <numeric>\n\nnamespace eez::daily {\nclass LevelEqualizingWaterContainers\
    \ {\n    std::vector<int> levels_;\npublic:\n    explicit LevelEqualizingWaterContainers(const\
    \ std::vector<int>& parent) {\n        transport_detail::Tree t(parent);levels_.resize(std::size_t(*std::max_element(t.depth.begin(),t.depth.end()))+1);\n\
    \        for(int d:t.depth)++levels_[d];\n        std::partial_sum(levels_.begin(),levels_.end(),levels_.begin());\n\
    \    }\n    int full(std::uint64_t total) const {\n        if(total>=static_cast<unsigned>(levels_.back()))return\
    \ levels_.back();\n        auto it=std::upper_bound(levels_.begin(),levels_.end(),static_cast<int>(total));return\
    \ it==levels_.begin()?0:*--it;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LevelEqualizingWaterContainers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LevelEqualizingWaterContainers.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <numeric>\n\nnamespace eez::daily\
    \ {\nclass LevelEqualizingWaterContainers {\n    std::vector<int> levels_;\npublic:\n\
    \    explicit LevelEqualizingWaterContainers(const std::vector<int>& parent) {\n\
    \        transport_detail::Tree t(parent);levels_.resize(std::size_t(*std::max_element(t.depth.begin(),t.depth.end()))+1);\n\
    \        for(int d:t.depth)++levels_[d];\n        std::partial_sum(levels_.begin(),levels_.end(),levels_.begin());\n\
    \    }\n    int full(std::uint64_t total) const {\n        if(total>=static_cast<unsigned>(levels_.back()))return\
    \ levels_.back();\n        auto it=std::upper_bound(levels_.begin(),levels_.end(),static_cast<int>(total));return\
    \ it==levels_.begin()?0:*--it;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LevelEqualizingWaterContainers.hpp
  requiredBy:
  - tests/sequence_transport/batch2_38.cpp
  - tests/sequence_transport/official2_38.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LevelEqualizingWaterContainers.hpp
layout: document
title: "\u6728\u306E\u6DF1\u3055\u5225\u9802\u70B9\u6570\u3068\u7D2F\u7A4D\u8CC7\u6E90\
  \u91CF\u304B\u3089\u6E80\u5BB9\u91CF\u306E\u9802\u70B9\u6570\u3092\u6C42\u3081\u308B"
---

## 問題

根を最下段とする木に単位容量の容器がある。水は低い段から同じ高さに均等にたまる。累積投入量ごとに満杯になる容器数を求める。

## API

`LevelEqualizingWaterContainers(parent)` の `full(total)` は投入総量（単位リットル、非負整数）から満杯数を返す。根の親は `-1`。供給箇所に依存せず、総容量を超えた分は溢れる。

## 計算量

構築は時間・空間 $O(N)$。照会は段数を $H$ として $O(\log H)$。

## なぜ正しいか

下段が未充填で上段に水はたまらない。また同じ段は同時に同じ比率まで満ちる。そのため深さ順の容器数の累積値を超えた段まですべて満杯になり、部分的に満ちた段では一つも満杯にならない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LevelEqualizingWaterContainers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0,1};
    LevelEqualizingWaterContainers w(p);
    assert(w.full(2)==1 && w.full(3)==3 && w.full(20)==4);
}
~~~
{% endraw %}
