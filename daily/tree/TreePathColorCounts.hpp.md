---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_tree_path_color_counts.cpp
    title: tests/daily_tree_path_color_counts.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreePathColorCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathColorCounts.hpp
  bundledCode: "#line 2 \"daily/tree/TreePathColorCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathColorCounts.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// answer[c]:\
    \ count unoriented paths containing at least one vertex of color c.\ninline std::vector<long\
    \ long> tree_path_color_counts(\n    std::span<const int> color,std::span<const\
    \ std::pair<int,int>> edges,\n    int color_count,bool include_singletons = true)\
    \ {\n    if (color_count < 0) throw std::invalid_argument(\"negative number of\
    \ colors\");\n    if (color.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"tree path color counts size\");\n    const\
    \ int n = static_cast<int>(color.size());\n    for (int c : color) if (c < 0 ||\
    \ c >= color_count)\n        throw std::out_of_range(\"tree path color ID\");\n\
    \    std::vector<std::vector<int>> graph(n);\n    for (auto [u,v] : edges) {\n\
    \        if (u < 0 || u >= n || v < 0 || v >= n)\n            throw std::out_of_range(\"\
    tree path color endpoint\");\n        graph[u].push_back(v); graph[v].push_back(u);\n\
    \    }\n    auto pairs = [&](int s) { return 1LL*s*(static_cast<long long>(s)+(include_singletons\
    \ ? 1 : -1))/2; };\n    struct Frame {\n        int vertex,parent,size,before,before_child\
    \ = 0;\n        std::size_t next = 0;\n    };\n    std::vector<Frame> stack;\n\
    \    std::vector<int> blocked(color_count), touched;\n    std::vector<bool> used(n),\
    \ seen_color(color_count);\n    std::vector<long long> answer(color_count);\n\
    \    auto enter = [&](int u,int p) {\n        used[u] = true;\n        const int\
    \ c = color[u];\n        if (!seen_color[c]) { seen_color[c] = true; touched.push_back(c);\
    \ }\n        stack.push_back({u,p,1,blocked[c]});\n    };\n    for (int r = 0;\
    \ r < n; ++r) if (!used[r]) {\n        enter(r,-1);\n        int component = 0;\n\
    \        while (!stack.empty()) {\n            auto& f = stack.back();\n     \
    \       const int c = color[f.vertex];\n            if (f.next < graph[f.vertex].size())\
    \ {\n                const int v = graph[f.vertex][f.next++];\n              \
    \  if (v == f.parent) continue;\n                if (used[v]) throw std::invalid_argument(\"\
    expected a forest\");\n                f.before_child = blocked[c];\n        \
    \        enter(v,f.vertex);\n                continue;\n            }\n      \
    \      // From above f.vertex, its whole subtree is now blocked for color c.\n\
    \            const int size = f.size;\n            blocked[c] = f.before+size;\n\
    \            stack.pop_back();\n            if (stack.empty()) {\n           \
    \     component = size;\n            } else {\n                auto& p = stack.back();\n\
    \                const int pc = color[p.vertex];\n                // Only color-pc\
    \ subtrees first encountered within this child\n                // were newly\
    \ blocked; their complement is one surviving component.\n                answer[pc]\
    \ -= pairs(size-(blocked[pc]-p.before_child));\n                p.size += size;\n\
    \            }\n        }\n        for (int c : touched) {\n            answer[c]\
    \ += pairs(component)-pairs(component-blocked[c]);\n            blocked[c] = 0;\n\
    \            seen_color[c] = false;\n        }\n        touched.clear();\n   \
    \ }\n    return answer;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathColorCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreePathColorCounts.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// answer[c]:\
    \ count unoriented paths containing at least one vertex of color c.\ninline std::vector<long\
    \ long> tree_path_color_counts(\n    std::span<const int> color,std::span<const\
    \ std::pair<int,int>> edges,\n    int color_count,bool include_singletons = true)\
    \ {\n    if (color_count < 0) throw std::invalid_argument(\"negative number of\
    \ colors\");\n    if (color.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"tree path color counts size\");\n    const\
    \ int n = static_cast<int>(color.size());\n    for (int c : color) if (c < 0 ||\
    \ c >= color_count)\n        throw std::out_of_range(\"tree path color ID\");\n\
    \    std::vector<std::vector<int>> graph(n);\n    for (auto [u,v] : edges) {\n\
    \        if (u < 0 || u >= n || v < 0 || v >= n)\n            throw std::out_of_range(\"\
    tree path color endpoint\");\n        graph[u].push_back(v); graph[v].push_back(u);\n\
    \    }\n    auto pairs = [&](int s) { return 1LL*s*(static_cast<long long>(s)+(include_singletons\
    \ ? 1 : -1))/2; };\n    struct Frame {\n        int vertex,parent,size,before,before_child\
    \ = 0;\n        std::size_t next = 0;\n    };\n    std::vector<Frame> stack;\n\
    \    std::vector<int> blocked(color_count), touched;\n    std::vector<bool> used(n),\
    \ seen_color(color_count);\n    std::vector<long long> answer(color_count);\n\
    \    auto enter = [&](int u,int p) {\n        used[u] = true;\n        const int\
    \ c = color[u];\n        if (!seen_color[c]) { seen_color[c] = true; touched.push_back(c);\
    \ }\n        stack.push_back({u,p,1,blocked[c]});\n    };\n    for (int r = 0;\
    \ r < n; ++r) if (!used[r]) {\n        enter(r,-1);\n        int component = 0;\n\
    \        while (!stack.empty()) {\n            auto& f = stack.back();\n     \
    \       const int c = color[f.vertex];\n            if (f.next < graph[f.vertex].size())\
    \ {\n                const int v = graph[f.vertex][f.next++];\n              \
    \  if (v == f.parent) continue;\n                if (used[v]) throw std::invalid_argument(\"\
    expected a forest\");\n                f.before_child = blocked[c];\n        \
    \        enter(v,f.vertex);\n                continue;\n            }\n      \
    \      // From above f.vertex, its whole subtree is now blocked for color c.\n\
    \            const int size = f.size;\n            blocked[c] = f.before+size;\n\
    \            stack.pop_back();\n            if (stack.empty()) {\n           \
    \     component = size;\n            } else {\n                auto& p = stack.back();\n\
    \                const int pc = color[p.vertex];\n                // Only color-pc\
    \ subtrees first encountered within this child\n                // were newly\
    \ blocked; their complement is one surviving component.\n                answer[pc]\
    \ -= pairs(size-(blocked[pc]-p.before_child));\n                p.size += size;\n\
    \            }\n        }\n        for (int c : touched) {\n            answer[c]\
    \ += pairs(component)-pairs(component-blocked[c]);\n            blocked[c] = 0;\n\
    \            seen_color[c] = false;\n        }\n        touched.clear();\n   \
    \ }\n    return answer;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/TreePathColorCounts.hpp
  requiredBy:
  - tests/daily_tree_path_color_counts.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/TreePathColorCounts.hpp
layout: document
title: "\u8272\u3054\u3068\u306E\u6728\u306E\u30D1\u30B9\u6570 (TreePathColorCounts)"
---

各頂点に色が付いた森が与えられる。各色について、その色の頂点を一つ以上含む単純パスの数を求める。

## 問題例

各色の頂点を少なくとも一度通るパスの数をまとめて求める。[ABC163 F](https://atcoder.jp/contests/abc163/tasks/abc163_f) と同様に、両端を入れ替えたパスは区別しない。

## API

- `tree_path_color_counts(color,edges,color_count,include_singletons=true)`: 出力の `c` 番目が色 `c` を含むパスの数。色は `0..color_count-1`。現れない色の件数は $0$ で、空の森でも結果の長さは `color_count`。
- `include_singletons` が真なら頂点一つのパスも数える。一つのパスに同じ色が複数回出現しても、その色への加算は一回。
- 無向森を渡す。連結成分をまたぐパスは存在しない。自己ループや多重辺を含む閉路、負の色数は `std::invalid_argument`。範囲外の色 ID・辺端点は `std::out_of_range`。

## 計算量

時間 $O(N+C)$、領域 $O(N+C)$。
$N$ は頂点数、$C$ は色数です。 C++20、AVX2 不要です。

色ごとに、その色を消して残る連結成分のパス数を全体から引く。一度の DFS で各色の遮断済み部分木のサイズを管理し、残る各成分の大きさを得る。

```cpp
#include "daily/tree/TreePathColorCounts.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<int> colors{0,1,0};
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2} };
        const std::vector<long long> expected{5,4,0};
        assert(tree_path_color_counts(colors,edges,3) == expected);
}
```
