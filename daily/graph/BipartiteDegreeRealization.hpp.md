---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_bipartite_tools.cpp
    title: tests/daily_bipartite_tools.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/BipartiteDegreeRealization.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BipartiteDegreeRealization.hpp
  bundledCode: "#line 2 \"daily/graph/BipartiteDegreeRealization.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteDegreeRealization.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ninline bool\
    \ bipartite_degrees_feasible(std::span<const int> left,std::span<const int> right)\
    \ {\n    using Id=std::size_t;\n    if(left.size()>Id(std::numeric_limits<int>::max())\
    \ || right.size()>Id(std::numeric_limits<int>::max()))\n        throw std::length_error(\"\
    bipartite degree sequence size\");\n    std::vector<Id> left_count(right.size()+1),right_count(left.size()+1);\n\
    \    std::uint64_t sum_left=0,sum_right=0;\n    for(int d:left) {\n        if(d<0\
    \ || Id(d)>right.size()) return false;\n        ++left_count[d];sum_left+=d;\n\
    \    }\n    for(int d:right) {\n        if(d<0 || Id(d)>left.size()) return false;\n\
    \        ++right_count[d];sum_right+=d;\n    }\n    if(sum_left!=sum_right) return\
    \ false;\n    // Sum of the largest k entries on the left versus sum of min(k,\
    \ right[j]).\n    Id k=0,remaining=right.size();\n    std::uint64_t required=0,available=0;\n\
    \    for(Id d=left_count.size();d-->0;) for(Id i=0;i<left_count[d];++i) {\n  \
    \      remaining-=right_count[k++];available+=remaining;required+=d;\n       \
    \ if(required>available) return false;\n    }\n    return true;\n}\n\ninline std::optional<std::vector<std::pair<int,int>>>\
    \ realize_bipartite_degrees(\n    std::span<const int> left,std::span<const int>\
    \ right) {\n    if(!bipartite_degrees_feasible(left,right)) return std::nullopt;\n\
    \    using Entry=std::pair<int,int>;\n    std::vector<Entry> order,chosen,edges;\n\
    \    for(int i=0;i<static_cast<int>(left.size());++i) if(left[i]) order.emplace_back(left[i],i);\n\
    \    std::sort(order.rbegin(),order.rend());\n    std::priority_queue<Entry> heap;\n\
    \    for(int j=0;j<static_cast<int>(right.size());++j) if(right[j]) heap.emplace(right[j],j);\n\
    \    // Delayed reinsertion prevents parallel edges from the same left vertex.\n\
    \    for(auto [degree,u]:order) {\n        chosen.clear();\n        for(int k=0;k<degree;++k)\
    \ {\n            auto [d,v]=heap.top();heap.pop();\n            edges.emplace_back(u,v);\n\
    \            if(d>1) chosen.emplace_back(d-1,v);\n        }\n        for(auto\
    \ e:chosen) heap.push(e);\n    }\n    return edges;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BipartiteDegreeRealization.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/BipartiteDegreeRealization.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ninline bool\
    \ bipartite_degrees_feasible(std::span<const int> left,std::span<const int> right)\
    \ {\n    using Id=std::size_t;\n    if(left.size()>Id(std::numeric_limits<int>::max())\
    \ || right.size()>Id(std::numeric_limits<int>::max()))\n        throw std::length_error(\"\
    bipartite degree sequence size\");\n    std::vector<Id> left_count(right.size()+1),right_count(left.size()+1);\n\
    \    std::uint64_t sum_left=0,sum_right=0;\n    for(int d:left) {\n        if(d<0\
    \ || Id(d)>right.size()) return false;\n        ++left_count[d];sum_left+=d;\n\
    \    }\n    for(int d:right) {\n        if(d<0 || Id(d)>left.size()) return false;\n\
    \        ++right_count[d];sum_right+=d;\n    }\n    if(sum_left!=sum_right) return\
    \ false;\n    // Sum of the largest k entries on the left versus sum of min(k,\
    \ right[j]).\n    Id k=0,remaining=right.size();\n    std::uint64_t required=0,available=0;\n\
    \    for(Id d=left_count.size();d-->0;) for(Id i=0;i<left_count[d];++i) {\n  \
    \      remaining-=right_count[k++];available+=remaining;required+=d;\n       \
    \ if(required>available) return false;\n    }\n    return true;\n}\n\ninline std::optional<std::vector<std::pair<int,int>>>\
    \ realize_bipartite_degrees(\n    std::span<const int> left,std::span<const int>\
    \ right) {\n    if(!bipartite_degrees_feasible(left,right)) return std::nullopt;\n\
    \    using Entry=std::pair<int,int>;\n    std::vector<Entry> order,chosen,edges;\n\
    \    for(int i=0;i<static_cast<int>(left.size());++i) if(left[i]) order.emplace_back(left[i],i);\n\
    \    std::sort(order.rbegin(),order.rend());\n    std::priority_queue<Entry> heap;\n\
    \    for(int j=0;j<static_cast<int>(right.size());++j) if(right[j]) heap.emplace(right[j],j);\n\
    \    // Delayed reinsertion prevents parallel edges from the same left vertex.\n\
    \    for(auto [degree,u]:order) {\n        chosen.clear();\n        for(int k=0;k<degree;++k)\
    \ {\n            auto [d,v]=heap.top();heap.pop();\n            edges.emplace_back(u,v);\n\
    \            if(d>1) chosen.emplace_back(d-1,v);\n        }\n        for(auto\
    \ e:chosen) heap.push(e);\n    }\n    return edges;\n}\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/BipartiteDegreeRealization.hpp
  requiredBy:
  - tests/daily_bipartite_tools.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/BipartiteDegreeRealization.hpp
layout: document
title: "\u4E8C\u90E8\u30B0\u30E9\u30D5\u306E\u6B21\u6570\u5217\u5B9F\u73FE (BipartiteDegreeRealization)"
---

左右それぞれの頂点の次数が与えられる。指定された次数を持つ単純二部グラフを求める。

## 問題例

各行・各列に置く 1 の個数が指定された 0–1 行列を構成する。

## API

- `bipartite_degrees_feasible(left,right)`: 実現可能なら `true`。負の次数や相手側頂点数を超える次数は実現不可。
- `realize_bipartite_degrees(left,right)`: 一つの辺集合または `nullopt`。頂点 ID は左右とも入力順で 0 始まり。実現可能なら空の辺列も成功であり、`nullopt` とは異なる。片側が空の場合、反対側の次数がすべて 0 なら成功。
- 同じ左右端点を持つ辺は一度しか現れません。辺集合の順序は未規定です。

## 計算量

判定 $O(N+M)$、構成 $O(N+M+E\log(N+M))$、構成の領域 $O(N+M+E)$。
左右の頂点数を $N,M$、実現できる場合の出力辺数を $E$ とする。出力が空なら辺を構成する費用はなく、両側とも空のときは定数時間・領域。
正次数の頂点だけを整列・ヒープに入れるため、その作業に含まれる頂点は両側で高々 $2E$。実現不可と判定した場合は構成の整列を行わない。
判定だけなら領域 $O(N+M)$。一方の頂点数が int の上限を超える入力は std::length_error。 C++20、AVX2 不要です。

Gale–Ryser の不等式で実現可能性を判定し、残り次数が大きい右頂点から辺を張る。

```cpp
#include "daily/graph/BipartiteDegreeRealization.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<int> left{2, 1}, right{1, 2};
    const auto e = realize_bipartite_degrees(left, right);
    assert(e && e->size() == 3);
}
```
