---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: UnionFind
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/standard_trees_undirected.cpp
    title: tests/standard_trees_undirected.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp
    title: verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/data-structure/UnionFind.hpp: line 2: #pragma once found in a non-first\
    \ line\n"
  code: "#pragma once\n#include <algorithm>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n#include \"../data-structure/UnionFind.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct KruskalEdge { int u, v; std::int64_t weight; };\nstruct KruskalForest\
    \ { int components; std::vector<int> edge_ids; };\n\n// Equal-weight edges are\
    \ considered in input order. Sum only if needed, in\n// a type appropriate for\
    \ the caller's constraints.\ntemplate<class Compare = std::less<>>\nKruskalForest\
    \ kruskal_forest(int n, std::span<const KruskalEdge> edges, Compare before = {})\
    \ {\n    if (n < 0) throw std::invalid_argument(\"negative graph size\");\n  \
    \  if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"too many graph edges\");\n    for (const auto& e : edges)\n\
    \        if (e.u < 0 || e.v < 0 || e.u >= n || e.v >= n) throw std::out_of_range(\"\
    graph endpoint\");\n    std::vector<int> ids(edges.size());\n    std::iota(ids.begin(),\
    \ ids.end(), 0);\n    std::sort(ids.begin(), ids.end(), [&](int a, int b) {\n\
    \        if (before(edges[a].weight, edges[b].weight)) return true;\n        if\
    \ (before(edges[b].weight, edges[a].weight)) return false;\n        return a <\
    \ b;\n    });\n    ::UnionFind uf(n);\n    KruskalForest ans{n, {}};\n    for\
    \ (int i : ids) if (uf.merge(edges[i].u, edges[i].v)) {\n        ans.edge_ids.push_back(i);\
    \ --ans.components;\n    }\n    return ans;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/graph/KruskalForest.hpp
  requiredBy:
  - tests/standard_trees_undirected.cpp
  timestamp: '2026-12-18 18:14:26+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp
documentation_of: daily/graph/KruskalForest.hpp
layout: document
title: "Kruskal \u6CD5\u306B\u3088\u308B\u6700\u5C0F\u30FB\u6700\u5927\u5168\u57DF\
  \u68EE"
---

重み付き無向グラフに対し、各連結成分を張り、選んだ辺の重みの総和が最小になる森を求める。
重みの順序を逆にすると最大全域森を求める。

## API

`kruskal_forest(n, edges)` に `KruskalEdge{u,v,weight}` の列を渡す。頂点は 0 始まり、重みは符号付き64ビット整数。
`kruskal_forest(n, edges, std::greater<>{})` は最大全域森。比較には狭義弱順序を指定する。

- `edge_ids`: 採用順の入力辺番号。同じ優先度では入力順を優先する。自己ループ・平行辺・負の重みも扱える。
- `components`: 孤立点を含む連結成分数。返る辺数は $N-\mathtt{components}$。空グラフでは成分数 0。
- 総重みは返さない。必要な場合は、入力の制約に合わせた整数型で採用辺の重みを加算する。

```cpp
#include "daily/graph/KruskalForest.hpp"
int main() {
    using namespace eez::daily;
    std::vector<KruskalEdge> e = { {0, 1, 8}, {1, 2, -2}, {0, 2, 4} };
    auto f = kruskal_forest(4, e);  // 頂点 3 は孤立点
    return !(f.components == 2 && f.edge_ids == std::vector<int>{1, 2});
}
```

## 計算量

頂点数 $N$、辺数 $M$ に対し、構築 $O(N+M\log(M+1))$ 時間、$O(N+M)$ 空間。
既存の Union-Find で、別成分を結ぶ辺だけを採用する。1 辺の強制・禁止の影響まで必要な場合は `SpanningForestSensitivity` を使う。
