---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_20.cpp
    title: tests/sequence_grid2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_20_samples.cpp
    title: tests/sequence_grid2_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RowMajorWildcardSort.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowMajorWildcardSort.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RowMajorWildcardSort.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RowMajorWildcardSort.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowMajorWildcardSort.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <tuple>\n\
    namespace eez::daily::board {\nstruct RowMajorFillPlan {\n  std::vector<int> rows,\
    \ columns;\n  Matrix completed;\n};\ninline std::optional<RowMajorFillPlan> row_major_wildcard_sort(const\
    \ Matrix &a) {\n  auto [h, w] = detail::shape(a);\n  if (std::int64_t(h) * w +\
    \ w >= std::numeric_limits<int>::max()) {\n    throw std::length_error(\"ordering\
    \ graph\");\n  }\n  using Pair = std::pair<int, int>;\n  std::vector<std::tuple<int,\
    \ int, int>> intervals;\n  std::vector<std::vector<int>> graph(w);\n  std::vector<int>\
    \ deg(w);\n  auto edge = [&](int x, int y) {\n    graph[x].push_back(y);\n   \
    \ ++deg[y];\n  };\n  for (int r = 0; r < h; ++r) {\n    std::vector<Pair> v;\n\
    \    for (int c = 0; c < w; ++c) {\n      if (a[r][c] < 0) {\n        throw std::invalid_argument(\"\
    negative\");\n      }\n      if (a[r][c]) {\n        v.emplace_back(a[r][c], c);\n\
    \      }\n    }\n    std::sort(v.begin(), v.end());\n    intervals.emplace_back(v.empty()\
    \ ? 0 : v.front().first, v.empty() ? 0 : v.back().first, r);\n    int prev = -1;\n\
    \    for (std::size_t j = 0; j < v.size();) {\n      std::size_t k = j;\n    \
    \  while (k < v.size() && v[k].first == v[j].first) {\n        ++k;\n      }\n\
    \      int next = -1;\n      if (k < v.size()) {\n        next = graph.size();\n\
    \        graph.emplace_back();\n        deg.push_back(0);\n      }\n      for\
    \ (auto l = j; l < k; ++l) {\n        if (prev >= 0) {\n          edge(prev, v[l].second);\n\
    \        }\n        if (next >= 0) {\n          edge(v[l].second, next);\n   \
    \     }\n      }\n      prev = next;\n      j = k;\n    }\n  }\n  std::sort(intervals.begin(),\
    \ intervals.end());\n  RowMajorFillPlan out;\n  int last = 0;\n  for (auto [lo,\
    \ hi, r] : intervals) {\n    if (lo < last) {\n      return std::nullopt;\n  \
    \  }\n    last = hi;\n    out.rows.push_back(r);\n  }\n  std::queue<int> q;\n\
    \  for (std::size_t i = 0; i < deg.size(); ++i) {\n    if (!deg[i]) {\n      q.push(static_cast<int>(i));\n\
    \    }\n  }\n  std::size_t processed = 0;\n  while (!q.empty()) {\n    int v =\
    \ q.front();\n    q.pop();\n    ++processed;\n    if (v < w) {\n      out.columns.push_back(v);\n\
    \    }\n    for (int u : graph[v]) {\n      if (--deg[u] == 0) {\n        q.push(u);\n\
    \      }\n    }\n  }\n  if (processed != graph.size()) {\n    return std::nullopt;\n\
    \  }\n  last = 1;\n  for (int r : out.rows) {\n    out.completed.emplace_back();\n\
    \    for (int c : out.columns) {\n      if (a[r][c]) {\n        last = a[r][c];\n\
    \      }\n      out.completed.back().push_back(last);\n    }\n  }\n  return out;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RowMajorWildcardSort.hpp
  requiredBy:
  - tests/sequence_grid2_20.cpp
  - tests/sequence_grid2_20_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RowMajorWildcardSort.hpp
layout: document
title: "\u7A7A\u6B04\u3092\u88DC\u3044\u884C\u5217\u3092\u4E26\u3079\u66FF\u3048\u3066\
  \u5168\u4F53\u3092\u6607\u9806\u306B\u3059\u308B"
---

非負整数の盤で0は任意の正整数に補える。行全体と列全体をそれぞれ並べ替えた後、行優先に全て非減少とする補完と並べ替えを求める。

## API

`row_major_wildcard_sort(a)`。返す行順・列順は元の添字。完成盤は並べ替え後の順に格納する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RowMajorWildcardSort.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=row_major_wildcard_sort({{0,3},{1,0}}); assert(p && p->completed.back().back()==3);
}
~~~
{% endraw %}

## 正当性

各行の既知最小・最大の区間を昇順に並べ、境界で逆転すれば不可能。次に各行で同値列をまとめ、値の小さい群から大きい群への先行関係を補助頂点で線形本数の辺にする。列のトポロジカル順を得られれば、空欄は直前の値で補える。

## 計算量・制約

$S=HW$ として時間 $O(S\log W+H\log H+H+W+S)$、空間 $O(H+W+S)$。
