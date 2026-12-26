---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/MinCostFlow.hpp
    title: "\u6700\u5C0F\u8CBB\u7528\u6D41\u30FB\u8CBB\u7528\u306E\u6298\u308C\u7DDA"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_07.cpp
    title: tests/sequence_grid2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ScoredMarginCells.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScoredMarginCells.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ScoredMarginCells.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ScoredMarginCells.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScoredMarginCells.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include \"../graph/MinCostFlow.hpp\"\
    \nnamespace eez::daily::board {\nstruct ScoredMargins {\n  std::int64_t score;\n\
    \  Bits chosen;\n};\ninline std::optional<ScoredMargins> scored_margin_cells(const\
    \ Matrix &a, const Bits &allowed,\n                                          \
    \              const std::vector<int> &rows,\n                               \
    \                         const std::vector<int> &cols) {\n  auto dims = detail::shape(a);\n\
    \  auto [h, w] = dims;\n  if (!h || !w || dims != detail::bits(allowed) || rows.size()\
    \ != static_cast<std::size_t>(h) ||\n      cols.size() != static_cast<std::size_t>(w)\
    \ ||\n      std::int64_t(h) + w + 2 > std::numeric_limits<int>::max()) {\n   \
    \ throw std::invalid_argument(\"shape\");\n  }\n  std::int64_t sr = 0, sc = 0;\n\
    \  for (int k : rows) {\n    if (k < 0) {\n      throw std::invalid_argument(\"\
    negative quota\");\n    }\n    sr += k;\n  }\n  for (int k : cols) {\n    if (k\
    \ < 0) {\n      throw std::invalid_argument(\"negative quota\");\n    }\n    sc\
    \ += k;\n  }\n  if (sr != sc || sr > h * w) {\n    return std::nullopt;\n  }\n\
    \  int source = h + w, sink = source + 1;\n  eez::daily::MinCostFlow flow(sink\
    \ + 1);\n  for (int i = 0; i < h; ++i) {\n    flow.add_edge(source, i, rows[i],\
    \ 0);\n  }\n  for (int j = 0; j < w; ++j) {\n    flow.add_edge(h + j, sink, cols[j],\
    \ 0);\n  }\n  auto top = a[0][0];\n  for (auto &row : a) {\n    for (auto v :\
    \ row) {\n      top = std::max(top, v);\n    }\n  }\n  std::vector<std::pair<int,\
    \ std::size_t>> edges;\n  for (int i = 0; i < h; ++i) {\n    for (int j = 0; j\
    \ < w; ++j) {\n      if (allowed[i][j] == '1') {\n        edges.push_back({i *\
    \ w + j, flow.add_edge(i, h + j, 1, std::int64_t(top) - a[i][j])});\n      }\n\
    \    }\n  }\n  if (flow.flow(source, sink, sr).flow != sr) {\n    return std::nullopt;\n\
    \  }\n  ScoredMargins out{0, Bits(h, std::string(w, '0'))};\n  for (auto [v, e]\
    \ : edges) {\n    if (flow.edge(e).flow) {\n      out.chosen[v / w][v % w] = '1';\n\
    \      out.score += a[v / w][v % w];\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn:
  - daily/graph/MinCostFlow.hpp
  isVerificationFile: false
  path: daily/algorithm/ScoredMarginCells.hpp
  requiredBy:
  - tests/sequence_grid2_07.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ScoredMarginCells.hpp
layout: document
title: "\u6307\u5B9A\u3057\u305F\u884C\u30FB\u5217\u306E\u500B\u6570\u3060\u3051\u30BB\
  \u30EB\u3092\u9078\u3073\u5F97\u70B9\u3092\u6700\u5927\u5316\u3059\u308B"
---

整数得点盤と行・列の選択個数を与える。使用可能なセルを各1回まで選んで両方の個数を厳密に満たす配置のうち、総得点最大のものを求める。

## API

`scored_margin_cells(a,allowed,rows,cols)`。allowedは選べるセルが1、行列ごとの個数は非負。得点は負も可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ScoredMarginCells.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=scored_margin_cells({{3,8},{7,2}},{"11","11"},{1,1},{1,1});
    assert(a&&a->score==15);
}
~~~
{% endraw %}

## 正当性

各行から各列への選択可セルに容量1の辺を置き、始点→行と列→終点の容量を指定個数にする。行列の合計個数が等しいとき、その総量を満たす整数流は条件を満たす配置と一対一。セルの費用を全セルの最大点からの差にすれば、最小費用が最大得点に対応する。

## 計算量・制約

$N=HW$、選択数 $F$ として時間 $O(N+FN\log(H+W))$、領域 $O(N)$。空でない長方形のみ。
