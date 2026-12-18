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
    links: []
  bundledCode: "#line 2 \"daily/data-structure/CartesianTree.hpp\"\n#include <cstddef>\n\
    #include <functional>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct CartesianTree\
    \ {\n    // The index n represents an absent node, including root for an empty\
    \ input.\n    std::size_t root;\n    std::vector<std::size_t> parent, left, right;\n\
    };\n\ntemplate<class Seq, class Less = std::less<>>\nCartesianTree cartesian_tree(const\
    \ Seq& a, Less less = {}) {\n    const std::size_t n = a.size();\n    CartesianTree\
    \ out{n, std::vector<std::size_t>(n, n),\n                         std::vector<std::size_t>(n,\
    \ n), std::vector<std::size_t>(n, n)};\n    std::vector<std::size_t> spine;\n\
    \    for (std::size_t i = 0; i < n; ++i) {\n        auto last = n;\n        while\
    \ (!spine.empty() && less(a[i], a[spine.back()])) {\n            last = spine.back();\n\
    \            spine.pop_back();\n        }\n        if (!spine.empty()) {\n   \
    \         out.parent[i] = spine.back();\n            out.right[spine.back()] =\
    \ i;\n        } else out.root = i;\n        if (last != n) {\n            out.left[i]\
    \ = last;\n            out.parent[last] = i;\n        }\n        spine.push_back(i);\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once\n#include <cstddef>\n#include <functional>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct CartesianTree {\n    // The index n represents\
    \ an absent node, including root for an empty input.\n    std::size_t root;\n\
    \    std::vector<std::size_t> parent, left, right;\n};\n\ntemplate<class Seq,\
    \ class Less = std::less<>>\nCartesianTree cartesian_tree(const Seq& a, Less less\
    \ = {}) {\n    const std::size_t n = a.size();\n    CartesianTree out{n, std::vector<std::size_t>(n,\
    \ n),\n                         std::vector<std::size_t>(n, n), std::vector<std::size_t>(n,\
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
  timestamp: '2026-12-19 01:53:38+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-tree/yosupo-daily-cartesian-tree.test.cpp
documentation_of: daily/data-structure/CartesianTree.hpp
layout: document
title: "\u76F4\u5217\u30C7\u30FC\u30BF\u306E Cartesian \u6728"
---

数列 $A$ に対して、中順巡回が元の添字順で、各部分木の根がその区間の最小値になる二分木を求める。

## API

- `cartesian_tree(a,less)`：添字付きの数列から `CartesianTree` を構築する。既定比較は昇順。
- `root`、`parent[i]`、`left[i]`、`right[i]` はそれぞれ根・親・左の子・右の子の添字。存在しない頂点は $N$。
- 逆順の比較関数を渡すと最大値を根にする。同値では常に小さい添字を優先する。

## 計算量

$O(N)$ 時間、$O(N)$ 領域。再帰は使わない。
