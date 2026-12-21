---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_tree_distance_range_pairs.cpp
    title: tests/daily_tree_distance_range_pairs.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreeDistanceRangePairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeDistanceRangePairs.hpp
  bundledCode: "#line 2 \"daily/tree/TreeDistanceRangePairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDistanceRangePairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Count unordered\
    \ distinct vertex pairs at an unweighted distance in [lo, hi].\ninline long long\
    \ tree_distance_range_pairs(\n    int n,std::span<const std::pair<int,int>> edges,int\
    \ lo,int hi) {\n    if (n < 0) throw std::invalid_argument(\"negative forest size\"\
    );\n    std::vector<std::vector<int>> graph(n);\n    for (auto [u,v] : edges)\
    \ {\n        if (u < 0 || u >= n || v < 0 || v >= n)\n            throw std::out_of_range(\"\
    forest endpoint\");\n        graph[u].push_back(v); graph[v].push_back(u);\n \
    \   }\n    std::vector<int> parent(n,-2), order;\n    order.reserve(n);\n    for\
    \ (int root = 0; root < n; ++root) if (parent[root] == -2) {\n        std::size_t\
    \ i = order.size();\n        parent[root] = -1; order.push_back(root);\n     \
    \   while (i < order.size()) {\n            const int u = order[i++];\n      \
    \      for (int v : graph[u]) if (v != parent[u]) {\n                if (parent[v]\
    \ != -2) throw std::invalid_argument(\"expected a forest\");\n               \
    \ parent[v] = u; order.push_back(v);\n            }\n        }\n    }\n    lo\
    \ = std::max(lo,1);\n    hi = std::min(hi,n-1);\n    if (lo > hi) return 0;\n\
    \    // Reverse suffix sizes: back() is the entire subtree, and the first\n  \
    \  // entry counts vertices at maximum depth. Shift by appending a new total.\n\
    \    std::vector<std::vector<int>> subtree(n);\n    auto suffix = [](const std::vector<int>&\
    \ a,int d) {\n        if (d <= 0) return a.back();\n        if (static_cast<std::size_t>(d)\
    \ >= a.size()) return 0;\n        return a[a.size()-1-d];\n    };\n    auto in_range\
    \ = [&](const std::vector<int>& a,int d) {\n        return suffix(a,lo-d)-suffix(a,hi-d+1);\n\
    \    };\n    long long result = 0;\n    for (auto p = order.rbegin(); p != order.rend();\
    \ ++p) {\n        const int u = *p;\n        int heavy = -1;\n        for (int\
    \ v : graph[u]) if (parent[v] == u &&\n                (heavy < 0 || subtree[v].size()\
    \ > subtree[heavy].size())) heavy = v;\n        auto& a = subtree[u];\n      \
    \  if (heavy < 0) { a.push_back(1); continue; }\n        a = std::move(subtree[heavy]);\n\
    \        a.push_back(a.back()+1);\n        result += in_range(a,0); // u with\
    \ its already merged heavy descendants.\n        for (int v : graph[u]) if (parent[v]\
    \ == u && v != heavy) {\n            auto b = std::move(subtree[v]);\n       \
    \     for (std::size_t i = 0; i < b.size(); ++i) {\n                const int\
    \ d = static_cast<int>(b.size()-i); // depth from u\n                const int\
    \ exact = b[i]-(i ? b[i-1] : 0);\n                result += 1LL*exact*in_range(a,d);\n\
    \            }\n            for (std::size_t i = 0; i < b.size(); ++i)\n     \
    \           a[a.size()-b.size()-1+i] += b[i];\n            a.back() += b.back();\n\
    \        }\n        if (parent[u] == -1) std::vector<int>().swap(a);\n    }\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeDistanceRangePairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreeDistanceRangePairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Count unordered\
    \ distinct vertex pairs at an unweighted distance in [lo, hi].\ninline long long\
    \ tree_distance_range_pairs(\n    int n,std::span<const std::pair<int,int>> edges,int\
    \ lo,int hi) {\n    if (n < 0) throw std::invalid_argument(\"negative forest size\"\
    );\n    std::vector<std::vector<int>> graph(n);\n    for (auto [u,v] : edges)\
    \ {\n        if (u < 0 || u >= n || v < 0 || v >= n)\n            throw std::out_of_range(\"\
    forest endpoint\");\n        graph[u].push_back(v); graph[v].push_back(u);\n \
    \   }\n    std::vector<int> parent(n,-2), order;\n    order.reserve(n);\n    for\
    \ (int root = 0; root < n; ++root) if (parent[root] == -2) {\n        std::size_t\
    \ i = order.size();\n        parent[root] = -1; order.push_back(root);\n     \
    \   while (i < order.size()) {\n            const int u = order[i++];\n      \
    \      for (int v : graph[u]) if (v != parent[u]) {\n                if (parent[v]\
    \ != -2) throw std::invalid_argument(\"expected a forest\");\n               \
    \ parent[v] = u; order.push_back(v);\n            }\n        }\n    }\n    lo\
    \ = std::max(lo,1);\n    hi = std::min(hi,n-1);\n    if (lo > hi) return 0;\n\
    \    // Reverse suffix sizes: back() is the entire subtree, and the first\n  \
    \  // entry counts vertices at maximum depth. Shift by appending a new total.\n\
    \    std::vector<std::vector<int>> subtree(n);\n    auto suffix = [](const std::vector<int>&\
    \ a,int d) {\n        if (d <= 0) return a.back();\n        if (static_cast<std::size_t>(d)\
    \ >= a.size()) return 0;\n        return a[a.size()-1-d];\n    };\n    auto in_range\
    \ = [&](const std::vector<int>& a,int d) {\n        return suffix(a,lo-d)-suffix(a,hi-d+1);\n\
    \    };\n    long long result = 0;\n    for (auto p = order.rbegin(); p != order.rend();\
    \ ++p) {\n        const int u = *p;\n        int heavy = -1;\n        for (int\
    \ v : graph[u]) if (parent[v] == u &&\n                (heavy < 0 || subtree[v].size()\
    \ > subtree[heavy].size())) heavy = v;\n        auto& a = subtree[u];\n      \
    \  if (heavy < 0) { a.push_back(1); continue; }\n        a = std::move(subtree[heavy]);\n\
    \        a.push_back(a.back()+1);\n        result += in_range(a,0); // u with\
    \ its already merged heavy descendants.\n        for (int v : graph[u]) if (parent[v]\
    \ == u && v != heavy) {\n            auto b = std::move(subtree[v]);\n       \
    \     for (std::size_t i = 0; i < b.size(); ++i) {\n                const int\
    \ d = static_cast<int>(b.size()-i); // depth from u\n                const int\
    \ exact = b[i]-(i ? b[i-1] : 0);\n                result += 1LL*exact*in_range(a,d);\n\
    \            }\n            for (std::size_t i = 0; i < b.size(); ++i)\n     \
    \           a[a.size()-b.size()-1+i] += b[i];\n            a.back() += b.back();\n\
    \        }\n        if (parent[u] == -1) std::vector<int>().swap(a);\n    }\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/TreeDistanceRangePairs.hpp
  requiredBy:
  - tests/daily_tree_distance_range_pairs.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/TreeDistanceRangePairs.hpp
layout: document
title: "\u8DDD\u96E2\u533A\u9593\u5185\u306E\u6728\u306E\u9802\u70B9\u5BFE\u6570 (TreeDistanceRangePairs)"
---

無重みの森と距離の下限・上限が与えられる。辺数で測った距離がその区間内にある、相異なる頂点の組数を求める。

## 問題例

長さが $L$ 以上 $R$ 以下の単純パスを数える。始点と終点を逆にしたものは同じパスとみなす。[CSES Fixed-Length Paths II](https://cses.fi/problemset/task/2081/) の形式。

## API

- `tree_distance_range_pairs(n,edges,lo,hi)`: 両端を含む区間 `[lo,hi]` 内に距離がある、順序を区別しない異なる頂点対の数を返す。
- 無向森を渡す。異なる連結成分の組は数えない。距離 0 の組は含まず、下限が上限より大きい区間は、森を検査してから 0 を返す。下限が負でも、正の距離だけを数える。
- 自己ループ、多重辺、閉路を含む入力は `std::invalid_argument`。範囲外の辺端点は `std::out_of_range`。すべての距離の個数が必要な場合は `TreeDistanceConvolution` を使う。

## 計算量

時間 $O(N)$、領域 $O(N)$。
$N$ は妥当な入力の頂点数。妥当な森では辺数は頂点数以下です。 C++20、AVX2 不要です。

各部分木の深さ別の累積個数を持つ。最も長い配列を再利用して他の子の配列だけを走査し、LCA ごとに区間内の組を数える。短い配列の走査長の総和は頂点数以下になる。

```cpp
#include "daily/tree/TreeDistanceRangePairs.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2}, {2,3}, {2,4} };
        assert(tree_distance_range_pairs(5,edges,2,3) == 6);
}
```
