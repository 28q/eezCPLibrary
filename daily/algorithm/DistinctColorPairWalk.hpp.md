---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch04.cpp
    title: tests/sequence_transport/batch04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctColorPairWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctColorPairWalk.hpp
  bundledCode: "#line 2 \"daily/algorithm/DistinctColorPairWalk.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctColorPairWalk.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctColorPairWalk.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/DistinctColorPairWalk.hpp\"\
    \n#include <optional>\n#include <utility>\nnamespace eez::daily {\n// Both walkers\
    \ MUST move. After every move the two destination colors must differ.\ninline\
    \ std::optional<std::vector<std::pair<int, int>>>\ndistinct_color_pair_walk(std::span<const\
    \ int> colors, std::span<const std::pair<int, int>> arcs,\n                  \
    \       std::pair<int, int> start, std::pair<int, int> goal,\n               \
    \          std::size_t max_states = 4000000) {\n    using namespace transport_detail;\n\
    \    int n = size(colors.size());\n    auto valid = [&](int v) { return v >= 0\
    \ && v < n; };\n    check(valid(start.first) && valid(start.second) && valid(goal.first)\
    \ && valid(goal.second));\n    if (std::size_t(n) >\n        std::min(max_states,\
    \ std::size_t(std::numeric_limits<int>::max())) / std::size_t(n))\n        throw\
    \ std::length_error(\"pair walk states\");\n    std::vector<std::vector<int>>\
    \ g(n);\n    for (auto [u, v] : arcs) {\n        check(valid(u) && valid(v));\n\
    \        g[u].push_back(v);\n    }\n    auto id = [n](int a, int b) { return a\
    \ * n + b; };\n    int root = id(start.first, start.second), end = id(goal.first,\
    \ goal.second);\n    std::vector<int> queue{root}, parent(n * n, -1);\n    parent[root]\
    \ = root;\n    for (std::size_t j = 0; j < queue.size() && parent[end] < 0; ++j)\
    \ {\n        int z = queue[j], u = z / n, v = z % n;\n        for (int a : g[u])\n\
    \            for (int b : g[v])\n                if (colors[a] != colors[b]) {\n\
    \                    int y = id(a, b);\n                    if (parent[y] < 0)\
    \ {\n                        parent[y] = z;\n                        queue.push_back(y);\n\
    \                    }\n                }\n    }\n    if (parent[end] < 0)\n \
    \       return std::nullopt;\n    std::vector<std::pair<int, int>> path;\n   \
    \ for (int z = end;; z = parent[z]) {\n        path.emplace_back(z / n, z % n);\n\
    \        if (z == root)\n            break;\n    }\n    std::reverse(path.begin(),\
    \ path.end());\n    return path;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctColorPairWalk.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctColorPairWalk.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    namespace eez::daily {\n// Both walkers MUST move. After every move the two destination\
    \ colors must differ.\ninline std::optional<std::vector<std::pair<int, int>>>\n\
    distinct_color_pair_walk(std::span<const int> colors, std::span<const std::pair<int,\
    \ int>> arcs,\n                         std::pair<int, int> start, std::pair<int,\
    \ int> goal,\n                         std::size_t max_states = 4000000) {\n \
    \   using namespace transport_detail;\n    int n = size(colors.size());\n    auto\
    \ valid = [&](int v) { return v >= 0 && v < n; };\n    check(valid(start.first)\
    \ && valid(start.second) && valid(goal.first) && valid(goal.second));\n    if\
    \ (std::size_t(n) >\n        std::min(max_states, std::size_t(std::numeric_limits<int>::max()))\
    \ / std::size_t(n))\n        throw std::length_error(\"pair walk states\");\n\
    \    std::vector<std::vector<int>> g(n);\n    for (auto [u, v] : arcs) {\n   \
    \     check(valid(u) && valid(v));\n        g[u].push_back(v);\n    }\n    auto\
    \ id = [n](int a, int b) { return a * n + b; };\n    int root = id(start.first,\
    \ start.second), end = id(goal.first, goal.second);\n    std::vector<int> queue{root},\
    \ parent(n * n, -1);\n    parent[root] = root;\n    for (std::size_t j = 0; j\
    \ < queue.size() && parent[end] < 0; ++j) {\n        int z = queue[j], u = z /\
    \ n, v = z % n;\n        for (int a : g[u])\n            for (int b : g[v])\n\
    \                if (colors[a] != colors[b]) {\n                    int y = id(a,\
    \ b);\n                    if (parent[y] < 0) {\n                        parent[y]\
    \ = z;\n                        queue.push_back(y);\n                    }\n \
    \               }\n    }\n    if (parent[end] < 0)\n        return std::nullopt;\n\
    \    std::vector<std::pair<int, int>> path;\n    for (int z = end;; z = parent[z])\
    \ {\n        path.emplace_back(z / n, z % n);\n        if (z == root)\n      \
    \      break;\n    }\n    std::reverse(path.begin(), path.end());\n    return\
    \ path;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DistinctColorPairWalk.hpp
  requiredBy:
  - tests/sequence_transport/batch04.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctColorPairWalk.hpp
layout: document
title: "\u6709\u5411\u30B0\u30E9\u30D5\u4E0A\u306E\u4E8C\u70B9\u540C\u6642\u79FB\u52D5\
  \u3068\u5230\u7740\u30E9\u30D9\u30EB\u4E0D\u4E00\u81F4\u5236\u7D04\u306E\u6700\u77ED\
  \u8DEF"
---

## 問題


有向グラフ、各頂点の色、区別される2駒の初期・目標位置が与えられる。各回で両方が1辺ずつ進み、到着色が相異なる条件で目標に着く最少回数を求める。 最短の位置対列、または不可能。

## API

`distinct_color_pair_walk(colors,arcs,start,goal,max_states=4000000)` は最少ラウンドの位置対の列、または不可能を返す。

暗黙の待機は許さない（自己辺は可）。異色条件は移動後に課すため、初期状態が目標なら0手。無向辺は両方向を入力する。N² が上限を超えると length_error。

## 計算量

$N$ は頂点数、$M$ は有向辺数。 時間 $O(N^2+M^2)$、領域 $O(N^2+M)$。

## なぜ正しいか

2駒の位置の順序対を状態とし、各駒が実際に取れる1歩を組み合わせたうち異色のものだけを辺にする。全遷移が1回の同期移動なので幅優先探索の距離が最少回数。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DistinctColorPairWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> c{0,1}; std::vector<std::pair<int,int>> e{ {0,1},{1,0}};
    auto s=distinct_color_pair_walk(c,e,{0,1},{1,0}); assert(s && s->size()==2);
}
~~~
{% endraw %}
