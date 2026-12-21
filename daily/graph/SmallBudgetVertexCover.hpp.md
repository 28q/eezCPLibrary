---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_small_budget_vertex_cover.cpp
    title: tests/daily_small_budget_vertex_cover.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/SmallBudgetVertexCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/SmallBudgetVertexCover.hpp
  bundledCode: "#line 2 \"daily/graph/SmallBudgetVertexCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/SmallBudgetVertexCover.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Return a minimum-cardinality cover if it fits the supplied budget.\n\
    inline std::optional<std::vector<int>> minimum_vertex_cover_with_budget(\n   \
    \ int n, std::span<const std::pair<int,int>> input, int budget) {\n    if (n <\
    \ 0 || budget < 0) throw std::invalid_argument(\"negative vertex cover size or\
    \ budget\");\n    budget = std::min(n,budget);\n    if (budget > 64) throw std::length_error(\"\
    vertex cover budget above 64\");\n    std::vector<std::vector<int>> rows(n);\n\
    \    std::vector<int> forced;\n    std::vector<bool> picked(n);\n    for (auto\
    \ [u,v] : input) {\n        if (u < 0 || u >= n || v < 0 || v >= n)\n        \
    \    throw std::out_of_range(\"vertex cover endpoint\");\n        if (u == v)\
    \ {\n            if (!picked[u]) { picked[u] = true; forced.push_back(u); }\n\
    \        } else {\n            if (u > v) std::swap(u,v);\n            rows[u].push_back(v);\n\
    \        }\n    }\n    if (static_cast<int>(forced.size()) > budget) return std::nullopt;\n\
    \    std::vector<std::pair<int,int>> edges;\n    std::vector<int> seen(n,-1);\n\
    \    for (int u = 0; u < n; ++u) if (!picked[u]) {\n        for (int v : rows[u])\
    \ if (!picked[v] && seen[v] != u) {\n            seen[v] = u; edges.emplace_back(u,v);\n\
    \        }\n    }\n\n    std::vector<int> degree(n);\n    std::vector<bool> matched(n);\n\
    \    std::vector<int> chosen = forced;\n    auto search = [&](auto&& self,int\
    \ left) -> bool {\n        std::fill(degree.begin(),degree.end(),0);\n       \
    \ std::fill(matched.begin(),matched.end(),false);\n        int lower = 0;\n  \
    \      for (auto [u,v] : edges) if (!picked[u] && !picked[v]) {\n            ++degree[u];\
    \ ++degree[v];\n            if (!matched[u] && !matched[v]) {\n              \
    \  matched[u] = matched[v] = true;\n                if (++lower > left) return\
    \ false;\n            }\n        }\n        if (!lower) return true;\n       \
    \ const int pivot = static_cast<int>(std::max_element(degree.begin(),degree.end())-degree.begin());\n\
    \        const int d = degree[pivot];\n        auto take_one = [&](int u) {\n\
    \            picked[u] = true; chosen.push_back(u);\n            if (self(self,left-1))\
    \ return true;\n            chosen.pop_back(); picked[u] = false;\n          \
    \  return false;\n        };\n        if (d > left) return take_one(pivot);\n\
    \        for (auto [u,v] : edges) if (!picked[u] && !picked[v]) {\n          \
    \  if (degree[u] == 1) return take_one(v);\n            if (degree[v] == 1) return\
    \ take_one(u);\n        }\n        // Collect before the recursive branches overwrite\
    \ the shared scratch degree array.\n        std::vector<int> neighbors;\n    \
    \    for (auto [u,v] : edges) if (!picked[u] && !picked[v]) {\n            if\
    \ (u == pivot) neighbors.push_back(v);\n            if (v == pivot) neighbors.push_back(u);\n\
    \        }\n        if (take_one(pivot)) return true;\n        for (int v : neighbors)\
    \ { picked[v] = true; chosen.push_back(v); }\n        if (self(self,left-d)) return\
    \ true;\n        for (int v : neighbors) picked[v] = false;\n        chosen.resize(chosen.size()-neighbors.size());\n\
    \        return false;\n    };\n\n    const auto reset = [&] {\n        for (std::size_t\
    \ i = forced.size(); i < chosen.size(); ++i) picked[chosen[i]] = false;\n    \
    \    chosen.resize(forced.size());\n    };\n    int lo = static_cast<int>(forced.size()),\
    \ hi = budget;\n    if (!search(search,hi-lo)) return std::nullopt;\n    auto\
    \ answer = chosen;\n    const int fixed = lo;\n    hi = static_cast<int>(answer.size());\n\
    \    while (lo < hi) {\n        const int mid = lo+(hi-lo)/2;\n        reset();\n\
    \        if (search(search,mid-fixed)) {\n            answer = chosen;\n     \
    \       hi = static_cast<int>(answer.size());\n        } else {\n            lo\
    \ = mid+1;\n        }\n    }\n    std::sort(answer.begin(),answer.end());\n  \
    \  return answer;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/SmallBudgetVertexCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/SmallBudgetVertexCover.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Return a minimum-cardinality cover if it fits the supplied budget.\n\
    inline std::optional<std::vector<int>> minimum_vertex_cover_with_budget(\n   \
    \ int n, std::span<const std::pair<int,int>> input, int budget) {\n    if (n <\
    \ 0 || budget < 0) throw std::invalid_argument(\"negative vertex cover size or\
    \ budget\");\n    budget = std::min(n,budget);\n    if (budget > 64) throw std::length_error(\"\
    vertex cover budget above 64\");\n    std::vector<std::vector<int>> rows(n);\n\
    \    std::vector<int> forced;\n    std::vector<bool> picked(n);\n    for (auto\
    \ [u,v] : input) {\n        if (u < 0 || u >= n || v < 0 || v >= n)\n        \
    \    throw std::out_of_range(\"vertex cover endpoint\");\n        if (u == v)\
    \ {\n            if (!picked[u]) { picked[u] = true; forced.push_back(u); }\n\
    \        } else {\n            if (u > v) std::swap(u,v);\n            rows[u].push_back(v);\n\
    \        }\n    }\n    if (static_cast<int>(forced.size()) > budget) return std::nullopt;\n\
    \    std::vector<std::pair<int,int>> edges;\n    std::vector<int> seen(n,-1);\n\
    \    for (int u = 0; u < n; ++u) if (!picked[u]) {\n        for (int v : rows[u])\
    \ if (!picked[v] && seen[v] != u) {\n            seen[v] = u; edges.emplace_back(u,v);\n\
    \        }\n    }\n\n    std::vector<int> degree(n);\n    std::vector<bool> matched(n);\n\
    \    std::vector<int> chosen = forced;\n    auto search = [&](auto&& self,int\
    \ left) -> bool {\n        std::fill(degree.begin(),degree.end(),0);\n       \
    \ std::fill(matched.begin(),matched.end(),false);\n        int lower = 0;\n  \
    \      for (auto [u,v] : edges) if (!picked[u] && !picked[v]) {\n            ++degree[u];\
    \ ++degree[v];\n            if (!matched[u] && !matched[v]) {\n              \
    \  matched[u] = matched[v] = true;\n                if (++lower > left) return\
    \ false;\n            }\n        }\n        if (!lower) return true;\n       \
    \ const int pivot = static_cast<int>(std::max_element(degree.begin(),degree.end())-degree.begin());\n\
    \        const int d = degree[pivot];\n        auto take_one = [&](int u) {\n\
    \            picked[u] = true; chosen.push_back(u);\n            if (self(self,left-1))\
    \ return true;\n            chosen.pop_back(); picked[u] = false;\n          \
    \  return false;\n        };\n        if (d > left) return take_one(pivot);\n\
    \        for (auto [u,v] : edges) if (!picked[u] && !picked[v]) {\n          \
    \  if (degree[u] == 1) return take_one(v);\n            if (degree[v] == 1) return\
    \ take_one(u);\n        }\n        // Collect before the recursive branches overwrite\
    \ the shared scratch degree array.\n        std::vector<int> neighbors;\n    \
    \    for (auto [u,v] : edges) if (!picked[u] && !picked[v]) {\n            if\
    \ (u == pivot) neighbors.push_back(v);\n            if (v == pivot) neighbors.push_back(u);\n\
    \        }\n        if (take_one(pivot)) return true;\n        for (int v : neighbors)\
    \ { picked[v] = true; chosen.push_back(v); }\n        if (self(self,left-d)) return\
    \ true;\n        for (int v : neighbors) picked[v] = false;\n        chosen.resize(chosen.size()-neighbors.size());\n\
    \        return false;\n    };\n\n    const auto reset = [&] {\n        for (std::size_t\
    \ i = forced.size(); i < chosen.size(); ++i) picked[chosen[i]] = false;\n    \
    \    chosen.resize(forced.size());\n    };\n    int lo = static_cast<int>(forced.size()),\
    \ hi = budget;\n    if (!search(search,hi-lo)) return std::nullopt;\n    auto\
    \ answer = chosen;\n    const int fixed = lo;\n    hi = static_cast<int>(answer.size());\n\
    \    while (lo < hi) {\n        const int mid = lo+(hi-lo)/2;\n        reset();\n\
    \        if (search(search,mid-fixed)) {\n            answer = chosen;\n     \
    \       hi = static_cast<int>(answer.size());\n        } else {\n            lo\
    \ = mid+1;\n        }\n    }\n    std::sort(answer.begin(),answer.end());\n  \
    \  return answer;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/SmallBudgetVertexCover.hpp
  requiredBy:
  - tests/daily_small_budget_vertex_cover.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/SmallBudgetVertexCover.hpp
layout: document
title: "\u500B\u6570\u4E0A\u9650\u4ED8\u304D\u6700\u5C0F\u9802\u70B9\u88AB\u8986 (SmallBudgetVertexCover)"
---

無向グラフと頂点数の上限が与えられる。全ての辺の少なくとも一方の端点を含む、上限以下で要素数が最小の頂点集合を求める。

## 問題例

辺で表される各ペアについて、少なくとも片方を選ぶ。グラフ全体の頂点数ではなく、選ぶ頂点数の上限が小さい場合に使う。

## API

- `minimum_vertex_cover_with_budget(n,edges,budget)`: 可能なら最小頂点被覆を昇順の頂点 ID で返し、不可能なら `nullopt`。
- 自己ループはその頂点の選択を要求する。同じ端点の辺はまとめる。頂点ごとの重みは扱わない。
- 負の頂点数・上限は `std::invalid_argument`。`min(n,budget)` が 64 を超えると `std::length_error`（被覆があるかの判定は行わない）。範囲外の辺端点は `std::out_of_range`。指数時間なので、実用上は上限が小さい場合向け。

## 計算量

時間 $O((N+M)\varphi^K\log(K+2))$、領域 $O(N+M+K^2)$。
$N$ は頂点数、$M$ は入力辺数、$K$ は有効上限、$\varphi=(1+\sqrt5)/2$。二分探索で可能な最小上限を求めます。 C++20、AVX2 不要です。

残り予算を超える次数の頂点は必須。次数 1 の頂点があれば、その隣接頂点を選べる。それ以外は、一つの頂点を選ぶ場合とその隣接頂点を全て選ぶ場合に分ける。

```cpp
#include "daily/graph/SmallBudgetVertexCover.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2}, {2,0}, {2,3} };
        const auto a = minimum_vertex_cover_with_budget(4,edges,2);
        assert(a && a->size() == 2);
        assert(!minimum_vertex_cover_with_budget(4,edges,1));
}
```
