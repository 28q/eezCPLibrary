---
data:
  _extendedDependsOn: []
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RowBandWindowCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowBandWindowCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RowBandWindowCounts.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RowBandWindowCounts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowBandWindowCounts.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::vector<std::int64_t>\nrow_band_window_counts(int\
    \ w, const std::vector<std::pair<int, int>> &bands,\n                       const\
    \ std::vector<std::array<int, 4>> &windows) {\n  using I = std::int64_t;\n  if\
    \ (w < 0 || bands.size() > 2000000 || windows.size() > 2000000) {\n    throw std::length_error(\"\
    size\");\n  }\n  int h = bands.size();\n  std::vector<int> xs;\n  for (auto [l,\
    \ r] : bands) {\n    if (l < 0 || r < l || r > w) {\n      throw std::invalid_argument(\"\
    band\");\n    }\n    xs.push_back(l);\n    xs.push_back(r);\n  }\n  std::sort(xs.begin(),\
    \ xs.end());\n  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());\n  std::vector<int>\
    \ count(xs.size() + 1);\n  std::vector<I> sum(xs.size() + 1), out(windows.size());\n\
    \  std::vector<std::vector<std::pair<int, int>>> ev(h + 1);\n  for (int i = 0;\
    \ i < int(windows.size()); ++i) {\n    auto [a, b, c, d] = windows[i];\n    if\
    \ (a < 0 || a > b || b > h || c < 0 || c > d || d > w) {\n      throw std::invalid_argument(\"\
    window\");\n    }\n    ev[a].push_back({i, -1});\n    ev[b].push_back({i, 1});\n\
    \  }\n  auto prefix = [&](int x) {\n    int t = std::lower_bound(xs.begin(), xs.end(),\
    \ x) - xs.begin();\n    I v = 0;\n    for (; t; t -= t & -t) {\n      v += I(count[t])\
    \ * x - sum[t];\n    }\n    return v;\n  };\n  auto add = [&](int x, int sign)\
    \ {\n    for (int t = 1 + int(std::lower_bound(xs.begin(), xs.end(), x) - xs.begin());\n\
    \         t < int(count.size()); t += t & -t) {\n      count[t] += sign;\n   \
    \   sum[t] += I(sign) * x;\n    }\n  };\n  for (int r = 0; r <= h; ++r) {\n  \
    \  for (auto [i, s] : ev[r]) {\n      auto v = windows[i];\n      out[i] += s\
    \ * (prefix(v[3]) - prefix(v[2]));\n    }\n    if (r < h) {\n      add(bands[r].first,\
    \ 1);\n      add(bands[r].second, -1);\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RowBandWindowCounts.hpp
  requiredBy:
  - tests/sequence_grid2_26_samples.cpp
  - tests/sequence_grid2_26.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RowBandWindowCounts.hpp
layout: document
title: "\u5404\u884C\u306B\u4E00\u672C\u306E\u9ED2\u5E2F\u304C\u3042\u308B\u5DE8\u5927\
  \u76E4\u306E\u7A93\u5185\u500B\u6570\u3092\u4E00\u62EC\u3067\u6C42\u3081\u308B"
---

各行の黒マスは一つの半開区間で表される。指定された長方形窓ごとに中の黒マス数を求める。盤面の幅の大きさによらず処理する。

## API

`row_band_window_counts(width,bands,windows)`。窓は {rowBegin,rowEnd,colBegin,colEnd} の半開区間、空帯も可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RowBandWindowCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=row_band_window_counts(6,{{1,4},{3,6}},{{0,2,2,5}}); assert(v[0]==4);
}
~~~
{% endraw %}

## 正当性

行区間の差をとるため、行プレフィックスごとにイベントを置く。区間 [l,r) のうち列 x 未満の長さは max(0,x−l)−max(0,x−r)。既出の端点について符号付き個数と位置和を Fenwick 木に入れれば、この和を各 x に対して求められる。

## 計算量・制約

行数 $H$、窓数 $Q$ に対し時間 $O((H+Q)\log(H+2))$、空間 $O(H+Q)$。
