---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/KruskalForest.hpp
    title: "Kruskal \u6CD5\u306B\u3088\u308B\u6700\u5C0F\u30FB\u6700\u5927\u5168\u57DF\
      \u68EE"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_26.cpp
    title: tests/sequence_grid2_26.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_26_samples.cpp
    title: tests/sequence_grid2_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SkybridgeStairIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SkybridgeStairIndex.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SkybridgeStairIndex.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SkybridgeStairIndex.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SkybridgeStairIndex.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include \"../graph/KruskalForest.hpp\"\
    \nnamespace eez::daily::board {\nclass SkybridgeStairIndex {\n  Matrix height;\n\
    \  int h, w;\n  std::vector<int> depth;\n  std::vector<std::vector<int>> up, mn;\n\
    \npublic:\n  explicit SkybridgeStairIndex(Matrix a) : height(std::move(a)) {\n\
    \    auto sh = detail::shape(height);\n    h = sh.h;\n    w = sh.w;\n    int n\
    \ = h * w;\n    if (!n || n > 1000000) {\n      throw std::invalid_argument(\"\
    grid size\");\n    }\n    std::vector<eez::daily::KruskalEdge> edges;\n    for\
    \ (int i = 0; i < n; ++i) {\n      int r = i / w, c = i % w, v = height[r][c];\n\
    \      if (v < 1) {\n        throw std::invalid_argument(\"building height\");\n\
    \      }\n      if (r) {\n        edges.push_back({i, i - w, std::min(v, int(height[r\
    \ - 1][c]))});\n      }\n      if (c) {\n        edges.push_back({i, i - 1, std::min(v,\
    \ int(height[r][c - 1]))});\n      }\n    }\n    auto f = eez::daily::kruskal_forest(n,\
    \ edges, std::greater<>{});\n    std::vector<std::vector<std::pair<int, int>>>\
    \ g(n);\n    for (int e : f.edge_ids) {\n      auto [i, j, x] = edges[e];\n  \
    \    g[i].push_back({j, int(x)});\n      g[j].push_back({i, int(x)});\n    }\n\
    \    int log = std::bit_width(unsigned(n));\n    up.assign(log, std::vector<int>(n));\n\
    \    mn.assign(log, std::vector<int>(n, std::numeric_limits<int>::max()));\n \
    \   depth.assign(n, -1);\n    depth[0] = 0;\n    std::vector<int> q{0};\n    for\
    \ (std::size_t k = 0; k < q.size(); ++k) {\n      int i = q[k];\n      for (auto\
    \ [j, x] : g[i]) {\n        if (depth[j] < 0) {\n          depth[j] = depth[i]\
    \ + 1;\n          up[0][j] = i;\n          mn[0][j] = x;\n          q.push_back(j);\n\
    \        }\n      }\n    }\n    for (int k = 1; k < log; ++k) {\n      for (int\
    \ i = 0; i < n; ++i) {\n        int p = up[k - 1][i];\n        up[k][i] = up[k\
    \ - 1][p];\n        mn[k][i] = std::min(mn[k - 1][i], mn[k - 1][p]);\n      }\n\
    \    }\n  }\n  std::int64_t stairs(Cell a, int x, Cell b, int y) const {\n   \
    \ auto valid = [&](Cell c, int z) {\n      return c.r >= 0 && c.r < h && c.c >=\
    \ 0 && c.c < w && z > 0 && z <= height[c.r][c.c];\n    };\n    if (!valid(a, x)\
    \ || !valid(b, y)) {\n      throw std::invalid_argument(\"endpoint\");\n    }\n\
    \    int i = a.r * w + a.c, j = b.r * w + b.c, level = std::min(x, y);\n    if\
    \ (depth[i] < depth[j]) {\n      std::swap(i, j);\n    }\n    int delta = depth[i]\
    \ - depth[j];\n    for (int k = 0; delta; ++k, delta >>= 1) {\n      if (delta\
    \ & 1) {\n        level = std::min(level, mn[k][i]);\n        i = up[k][i];\n\
    \      }\n    }\n    if (i != j) {\n      for (int k = int(up.size()) - 1; k >=\
    \ 0; --k) {\n        if (up[k][i] != up[k][j]) {\n          level = std::min({level,\
    \ mn[k][i], mn[k][j]});\n          i = up[k][i];\n          j = up[k][j];\n  \
    \      }\n      }\n      level = std::min({level, mn[0][i], mn[0][j]});\n    }\n\
    \    return std::int64_t(x) + y - 2LL * level;\n  }\n};\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/graph/KruskalForest.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/SkybridgeStairIndex.hpp
  requiredBy:
  - tests/sequence_grid2_26.cpp
  - tests/sequence_grid2_26_samples.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SkybridgeStairIndex.hpp
layout: document
title: "\u96A3\u63A5\u5217\u9593\u306E\u540C\u9AD8\u3055\u79FB\u52D5\u8CBB 0\u30FB\
  \u5217\u5185\u306E\u5782\u76F4\u79FB\u52D5\u8CBB 1 \u306E\u6700\u77ED\u8DDD\u96E2\
  \u30AF\u30A8\u30EA"
---

各区画に指定階数の建物があり、隣の建物の同じ階へは無料で渡れる。建物内の上下には一階につき1かかる。出発階・到着階を含む各問い合わせに対する最少の階段段数を求める。

## API

`SkybridgeStairIndex index(heights); index.stairs(from,level1,to,level2)`。階は1始まり。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SkybridgeStairIndex.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    SkybridgeStairIndex q({{8,2,7}}); assert(q.stairs({0,0},8,{0,2},7)==11);
}
~~~
{% endraw %}

## 正当性

二点を水平に結べる最高階は、各隣接辺に低い側の高さを与えたときの最大ボトルネック。最大全域木上でもこの値は保存される。両端の階とその値の最小まで下がって渡り、必要分だけ上るのが最適。

## 計算量・制約

$S=HW$。前処理時間・空間 $O(S\log(S+1))$、問い合わせ $O(\log(S+1))$。
