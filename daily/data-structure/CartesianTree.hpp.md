---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_range_collections.cpp
    title: tests/daily_range_collections.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-daily-cartesian-tree.test.cpp
    title: verify/verify-yosupo-tree/yosupo-daily-cartesian-tree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/CartesianTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/CartesianTree.hpp
  bundledCode: "#line 2 \"daily/data-structure/CartesianTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/CartesianTree.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct CartesianTree {\n    // The index n represents an absent node, including\
    \ root for an empty input.\n    std::size_t root;\n    std::vector<std::size_t>\
    \ parent, left, right;\n};\n\ntemplate<class Seq, class Less = std::less<>>\n\
    CartesianTree cartesian_tree(const Seq& a, Less less = {}) {\n    const std::size_t\
    \ n = a.size();\n    CartesianTree out{n, std::vector<std::size_t>(n, n),\n  \
    \                       std::vector<std::size_t>(n, n), std::vector<std::size_t>(n,\
    \ n)};\n    std::vector<std::size_t> spine;\n    for (std::size_t i = 0; i < n;\
    \ ++i) {\n        auto last = n;\n        while (!spine.empty() && less(a[i],\
    \ a[spine.back()])) {\n            last = spine.back();\n            spine.pop_back();\n\
    \        }\n        if (!spine.empty()) {\n            out.parent[i] = spine.back();\n\
    \            out.right[spine.back()] = i;\n        } else out.root = i;\n    \
    \    if (last != n) {\n            out.left[i] = last;\n            out.parent[last]\
    \ = i;\n        }\n        spine.push_back(i);\n    }\n    return out;\n}\n\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/CartesianTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/CartesianTree.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct CartesianTree {\n    // The index n represents an absent node, including\
    \ root for an empty input.\n    std::size_t root;\n    std::vector<std::size_t>\
    \ parent, left, right;\n};\n\ntemplate<class Seq, class Less = std::less<>>\n\
    CartesianTree cartesian_tree(const Seq& a, Less less = {}) {\n    const std::size_t\
    \ n = a.size();\n    CartesianTree out{n, std::vector<std::size_t>(n, n),\n  \
    \                       std::vector<std::size_t>(n, n), std::vector<std::size_t>(n,\
    \ n)};\n    std::vector<std::size_t> spine;\n    for (std::size_t i = 0; i < n;\
    \ ++i) {\n        auto last = n;\n        while (!spine.empty() && less(a[i],\
    \ a[spine.back()])) {\n            last = spine.back();\n            spine.pop_back();\n\
    \        }\n        if (!spine.empty()) {\n            out.parent[i] = spine.back();\n\
    \            out.right[spine.back()] = i;\n        } else out.root = i;\n    \
    \    if (last != n) {\n            out.left[i] = last;\n            out.parent[last]\
    \ = i;\n        }\n        spine.push_back(i);\n    }\n    return out;\n}\n\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/CartesianTree.hpp
  requiredBy:
  - tests/daily_range_collections.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-tree/yosupo-daily-cartesian-tree.test.cpp
documentation_of: daily/data-structure/CartesianTree.hpp
layout: document
title: "Cartesian \u6728\uFF08\u6DFB\u5B57\u9806\u3068\u6700\u5C0F\u5024\u306E\u30D2\
  \u30FC\u30D7\u9806\uFF09"
---

数列 $A$ に対して、中順巡回が元の添字順で、各部分木の根がその区間の最小値になる二分木を求める。

## API

- `cartesian_tree(a,less)`：添字付きの数列から `CartesianTree` を構築する。既定は `std::less<>`。比較は狭義弱順序、数列は `size()` と添字アクセスを備えること。
- `root`、`parent[i]`、`left[i]`、`right[i]` はそれぞれ根・親・左の子・右の子の添字。存在しない頂点は $N$（`std::size_t`）。空列では根も 0（$N$）で、3 種類の配列は空。
- 逆順の比較関数を渡すと最大値を根にする。ここでの同値は、比較をどちら向きに適用しても偽となること。
同値なら小さい添字が優先され、任意の非空区間の最優先要素は両端（右端を含む）の最小共通祖先になる。

## 計算量

$O(N)$ 時間、$O(N)$ 領域。再帰は使わない。
