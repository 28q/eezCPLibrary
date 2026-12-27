---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_22.cpp
    title: tests/sequence_grid2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_22_samples.cpp
    title: tests/sequence_grid2_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromaticAxisSubsets.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromaticAxisSubsets.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MonochromaticAxisSubsets.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromaticAxisSubsets.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromaticAxisSubsets.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <unordered_map>\n\
    namespace eez::daily::board {\nstruct AxisMonoSelection {\n  int area, value;\n\
    \  std::vector<int> rows, columns;\n};\ninline std::optional<AxisMonoSelection>\
    \ monochromatic_axis_subsets(const Matrix &a) {\n  auto [h, w] = detail::shape(a);\n\
    \  int A = std::min(h, w), B = std::max(h, w);\n  if (!A) {\n    return std::nullopt;\n\
    \  }\n  if (A > 20) {\n    throw std::length_error(\"short side\");\n  }\n  AxisMonoSelection\
    \ best{0, 0, {}, {}};\n  for (unsigned mask = 1; mask < (1u << A); ++mask) {\n\
    \    std::vector<int> sel;\n    for (int i = 0; i < A; ++i) {\n      if (mask\
    \ >> i & 1) {\n        sel.push_back(i);\n      }\n    }\n    std::unordered_map<int,\
    \ std::vector<int>> cols;\n    for (int j = 0; j < B; ++j) {\n      int val =\
    \ h <= w ? a[sel[0]][j] : a[j][sel[0]];\n      bool ok = true;\n      for (int\
    \ i : sel) {\n        if ((h <= w ? a[i][j] : a[j][i]) != val) {\n          ok\
    \ = false;\n          break;\n        }\n      }\n      if (ok) {\n        cols[val].push_back(j);\n\
    \      }\n    }\n    for (auto &[v, cs] : cols) {\n      int n = static_cast<int>(sel.size()\
    \ * cs.size());\n      if (n > best.area) {\n        best = {n, v, h <= w ? sel\
    \ : cs, h <= w ? cs : sel};\n      }\n    }\n  }\n  return best;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonochromaticAxisSubsets.hpp
  requiredBy:
  - tests/sequence_grid2_22_samples.cpp
  - tests/sequence_grid2_22.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonochromaticAxisSubsets.hpp
layout: document
title: "\u884C\u96C6\u5408\u3068\u5217\u96C6\u5408\u306E\u76F4\u7A4D\u3092\u5358\u8272\
  \u306B\u3057\u3066\u6700\u5927\u5316\u3059\u308B"
---

整数盤から空でない行集合と列集合を選び、交点の値を全て同じにする。選ばれた交点の最大個数と選択集合を求める。

## API

`monochromatic_axis_subsets(a)`。短い辺は20以下。空盤は nullopt。選択列・行は連続でなくてよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonochromaticAxisSubsets.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=monochromatic_axis_subsets({{2,9,2},{2,8,2}}); assert(p && p->area==4);
}
~~~
{% endraw %}

## 正当性

短辺側の各非空部分集合を固定し、反対側の線からその交点が全て等しいものだけを拾う。同じ値の線は全て併用できるので、最頻の共通値が最適。

## 計算量・制約

$a=\min(H,W)\le20,b=\max(H,W)$ として期待時間 $O(2^a ab)$、空間 $O(a+b)$。
