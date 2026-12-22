---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_constructive_graph.cpp
    title: tests/daily_constructive_graph.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/GraphDegreeRealization.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/GraphDegreeRealization.hpp
  bundledCode: "#line 2 \"daily/graph/GraphDegreeRealization.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/GraphDegreeRealization.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <queue>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Havel-Hakimi: construct a simple graph with the\
    \ prescribed labelled degrees.\ninline std::optional<std::vector<std::pair<int,int>>>\
    \ realize_graph_degrees(std::span<const int> degrees) {\n    if (degrees.size()>std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many vertices for degree realization\"\
    );\n    const int n=int(degrees.size());\n    using Entry=std::pair<int,int>;\n\
    \    std::priority_queue<Entry> todo;\n    bool odd=false;\n    for (int u=0;u<n;++u)\
    \ {\n        int d=degrees[u];\n        if (d<0 || d>=n) return std::nullopt;\n\
    \        if (d>0) todo.emplace(d,u);\n        odd^=(d%2)!=0;\n    }\n    if (odd)\
    \ return std::nullopt;\n    std::vector<Entry> edges,changed;\n    while (!todo.empty())\
    \ {\n        auto [d,u]=todo.top(); todo.pop();\n        if (std::size_t(d)>todo.size())\
    \ return std::nullopt;\n        changed.clear();\n        for (int i=0;i<d;++i)\
    \ {\n            auto [other,v]=todo.top(); todo.pop();\n            edges.emplace_back(u,v);\n\
    \            if (other>1) changed.emplace_back(other-1,v);\n        }\n      \
    \  for (auto ent:changed) todo.push(ent);\n    }\n    return edges;\n}\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/GraphDegreeRealization.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/GraphDegreeRealization.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <queue>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Havel-Hakimi: construct a simple graph with the\
    \ prescribed labelled degrees.\ninline std::optional<std::vector<std::pair<int,int>>>\
    \ realize_graph_degrees(std::span<const int> degrees) {\n    if (degrees.size()>std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many vertices for degree realization\"\
    );\n    const int n=int(degrees.size());\n    using Entry=std::pair<int,int>;\n\
    \    std::priority_queue<Entry> todo;\n    bool odd=false;\n    for (int u=0;u<n;++u)\
    \ {\n        int d=degrees[u];\n        if (d<0 || d>=n) return std::nullopt;\n\
    \        if (d>0) todo.emplace(d,u);\n        odd^=(d%2)!=0;\n    }\n    if (odd)\
    \ return std::nullopt;\n    std::vector<Entry> edges,changed;\n    while (!todo.empty())\
    \ {\n        auto [d,u]=todo.top(); todo.pop();\n        if (std::size_t(d)>todo.size())\
    \ return std::nullopt;\n        changed.clear();\n        for (int i=0;i<d;++i)\
    \ {\n            auto [other,v]=todo.top(); todo.pop();\n            edges.emplace_back(u,v);\n\
    \            if (other>1) changed.emplace_back(other-1,v);\n        }\n      \
    \  for (auto ent:changed) todo.push(ent);\n    }\n    return edges;\n}\n\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/GraphDegreeRealization.hpp
  requiredBy:
  - tests/daily_constructive_graph.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/GraphDegreeRealization.hpp
layout: document
title: "\u6B21\u6570\u5217\u304B\u3089\u306E\u5358\u7D14\u30B0\u30E9\u30D5\u69CB\u6210"
---

各頂点の次数を指定した整数列に対し、指定通りの次数を持つ単純無向グラフが存在するか判定し、一つ構成する。

頂点番号は 0 始まり。自己ループや平行辺を使わない。連結性は条件に含まない。

## API

`realize_graph_degrees(degrees)`: 頂点 $v$ の次数を `degrees[v]` で指定する。
条件を満たす無向辺 `(u,v)` の列を返す。各辺の両端の大小関係や辺列の順序は規定しない。実現できる場合、辺数は次数和の半分。負の次数や $N$ 以上の次数、奇数の次数和、その他の実現不能な列では `std::nullopt`。空列や全要素 0 の列は成功し、空の辺列を返す。
頂点数が `int` に収まらない入力は `std::length_error`。

## 計算量

頂点数 $N$、非負な入力の次数和 $S$、正の次数を持つ頂点数 $P$ とする。
時間 $O(N+S\log P)$（$P\ge2$）。$P\le1$ では $O(N)$。ヒープには正の残り次数を持つ頂点だけを入れるので、全要素が $0$ なら走査のみ。
入力と構成途中の辺列を除く作業領域は $O(P)$、辺列を含めると $O(P+S)$。正次数の頂点がなければ追加領域は定数。
残り次数の最大の頂点を、残り次数が大きい他の頂点から順に結ぶ Havel–Hakimi 法を使う。

```cpp
#include "daily/graph/GraphDegreeRealization.hpp"
int main() {
    std::vector<int> d{2,2,2,0};
    auto r=eez::daily::realize_graph_degrees(d);
    return !(r && r->size()==3);
}
```
