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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DirectedCycleReorientation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DirectedCycleReorientation.hpp
  bundledCode: "#line 2 \"daily/algorithm/DirectedCycleReorientation.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DirectedCycleReorientation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DirectedCycleReorientation.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/DirectedCycleReorientation.hpp\"\
    \n#include <optional>\n#include <utility>\nnamespace eez::daily {\n// Reverse\
    \ all arcs of a currently directed simple cycle. Parallel-edge 2-cycles allowed.\n\
    inline std::optional<std::vector<std::vector<int>>>\ndirected_cycle_reorient(int\
    \ n, std::span<const std::pair<int, int>> arcs,\n                        std::span<const\
    \ int> reverse) {\n    using namespace transport_detail;\n    check(n >= 0 &&\
    \ arcs.size() == reverse.size());\n    int m = size(arcs.size());\n    bits(reverse);\n\
    \    std::vector<std::vector<int>> out(n), cycles;\n    std::vector<int> imbalance(n),\
    \ at(n, -1);\n    for (int i = 0; i < m; ++i) {\n        auto [u, v] = arcs[i];\n\
    \        check(0 <= u && u < n && 0 <= v && v < n && u != v);\n        if (reverse[i])\
    \ {\n            out[u].push_back(i);\n            ++imbalance[u];\n         \
    \   --imbalance[v];\n        }\n    }\n    for (int x : imbalance)\n        if\
    \ (x != 0)\n            return std::nullopt;\n    for (int start = 0; start <\
    \ n; ++start)\n        if (!out[start].empty()) {\n            std::vector<int>\
    \ verts{start}, path;\n            at[start] = 0;\n            while (!out[verts.back()].empty())\
    \ {\n                int u = verts.back(), id = out[u].back();\n             \
    \   out[u].pop_back();\n                int v = arcs[id].second;\n           \
    \     path.push_back(id);\n                if (at[v] < 0) {\n                \
    \    at[v] = static_cast<int>(verts.size());\n                    verts.push_back(v);\n\
    \                    continue;\n                }\n                const auto\
    \ cut = std::size_t(at[v]);\n                cycles.emplace_back(path.begin()\
    \ + at[v], path.end());\n                path.resize(cut);\n                while\
    \ (verts.size() > cut + 1) {\n                    at[verts.back()] = -1;\n   \
    \                 verts.pop_back();\n                }\n            }\n      \
    \      at[start] = -1;\n        }\n    return cycles;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DirectedCycleReorientation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DirectedCycleReorientation.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    namespace eez::daily {\n// Reverse all arcs of a currently directed simple cycle.\
    \ Parallel-edge 2-cycles allowed.\ninline std::optional<std::vector<std::vector<int>>>\n\
    directed_cycle_reorient(int n, std::span<const std::pair<int, int>> arcs,\n  \
    \                      std::span<const int> reverse) {\n    using namespace transport_detail;\n\
    \    check(n >= 0 && arcs.size() == reverse.size());\n    int m = size(arcs.size());\n\
    \    bits(reverse);\n    std::vector<std::vector<int>> out(n), cycles;\n    std::vector<int>\
    \ imbalance(n), at(n, -1);\n    for (int i = 0; i < m; ++i) {\n        auto [u,\
    \ v] = arcs[i];\n        check(0 <= u && u < n && 0 <= v && v < n && u != v);\n\
    \        if (reverse[i]) {\n            out[u].push_back(i);\n            ++imbalance[u];\n\
    \            --imbalance[v];\n        }\n    }\n    for (int x : imbalance)\n\
    \        if (x != 0)\n            return std::nullopt;\n    for (int start = 0;\
    \ start < n; ++start)\n        if (!out[start].empty()) {\n            std::vector<int>\
    \ verts{start}, path;\n            at[start] = 0;\n            while (!out[verts.back()].empty())\
    \ {\n                int u = verts.back(), id = out[u].back();\n             \
    \   out[u].pop_back();\n                int v = arcs[id].second;\n           \
    \     path.push_back(id);\n                if (at[v] < 0) {\n                \
    \    at[v] = static_cast<int>(verts.size());\n                    verts.push_back(v);\n\
    \                    continue;\n                }\n                const auto\
    \ cut = std::size_t(at[v]);\n                cycles.emplace_back(path.begin()\
    \ + at[v], path.end());\n                path.resize(cut);\n                while\
    \ (verts.size() > cut + 1) {\n                    at[verts.back()] = -1;\n   \
    \                 verts.pop_back();\n                }\n            }\n      \
    \      at[start] = -1;\n        }\n    return cycles;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DirectedCycleReorientation.hpp
  requiredBy:
  - tests/sequence_transport/batch04.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DirectedCycleReorientation.hpp
layout: document
title: "\u6709\u5411\u9589\u8DEF\u3060\u3051\u3092\u53CD\u8EE2\u3057\u3066\u8FBA\u5411\
  \u304D\u3092\u5408\u308F\u305B\u308B"
---

## 問題

向き付きグラフと反転したい辺の0/1列が与えられる。その時点の有向単純閉路の全辺を一度に反転する操作で、目標の辺向きを作る手順を求める。

## API

`directed_cycle_reorient(n,arcs,reverse)` は可否・実行可能な有向閉路の辺番号列（本数最小とは限らない）を返す。

各出力行の辺は順に閉路をなす。平行辺でできる長さ2の閉路も許し、自己辺は許さない。返す手順では指定された各辺を丁度1回反転する。

## 計算量

$N$ は頂点数、$M$ は辺数。 時間 $O(N+M)$、領域 $O(N+M)$。

## なぜ正しいか

1回の閉路反転は各頂点の入次数・出次数を変えない。したがって、反転対象辺だけを初期方向に取ると全頂点で入次数と出次数が等しくなければならない。逆にこの条件なら走査中に再び現れた頂点から有向閉路を切り出せて、全辺を辺素な閉路に分解できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DirectedCycleReorientation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{ {0,1},{1,2},{2,0}}; std::vector<int> flip{1,1,1};
    auto s=directed_cycle_reorient(3,e,flip);assert(s && s->size()==1);
}
~~~
{% endraw %}
