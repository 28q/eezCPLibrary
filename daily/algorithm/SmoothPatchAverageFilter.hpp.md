---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_32.cpp
    title: tests/sequence_grid2_32.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_32_samples.cpp
    title: tests/sequence_grid2_32_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SmoothPatchAverageFilter.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SmoothPatchAverageFilter.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SmoothPatchAverageFilter.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SmoothPatchAverageFilter.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SmoothPatchAverageFilter.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline Matrix smooth_patch_average_filter(const Matrix &a, std::int64_t threshold)\
    \ {\n  auto [h, w] = detail::shape(a);\n  if (threshold < 0) {\n    throw std::invalid_argument(\"\
    negative threshold\");\n  }\n  for (auto &r : a) {\n    for (int x : r) {\n  \
    \    if (x < 0) {\n        throw std::invalid_argument(\"negative pixel\");\n\
    \      }\n    }\n  }\n  std::vector<std::int64_t> sum(h * w);\n  std::vector<int>\
    \ cnt(h * w);\n  for (int r = 0; r + 2 < h; ++r) {\n    for (int c = 0; c + 2\
    \ < w; ++c) {\n      std::int64_t total = 0;\n      bool ok = true;\n      for\
    \ (int i = r; i < r + 3; ++i) {\n        for (int j = c; j < c + 3; ++j) {\n \
    \         std::int64_t x = a[i][j];\n          total += x;\n          if (i !=\
    \ r && std::abs(x - a[i - 1][j]) > threshold) {\n            ok = false;\n   \
    \       }\n          if (j != c && std::abs(x - a[i][j - 1]) > threshold) {\n\
    \            ok = false;\n          }\n        }\n      }\n      if (ok) {\n \
    \       for (int i = r; i < r + 3; ++i) {\n          for (int j = c; j < c + 3;\
    \ ++j) {\n            sum[i * w + j] += total / 9;\n            ++cnt[i * w +\
    \ j];\n          }\n        }\n      }\n    }\n  }\n  auto out = a;\n  for (int\
    \ i = 0; i < h * w; ++i) {\n    if (cnt[i]) {\n      out[i / w][i % w] = int(sum[i]\
    \ / cnt[i]);\n    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SmoothPatchAverageFilter.hpp
  requiredBy:
  - tests/sequence_grid2_32.cpp
  - tests/sequence_grid2_32_samples.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SmoothPatchAverageFilter.hpp
layout: document
title: "\u96A3\u63A5\u6FC3\u5EA6\u5DEE\u306E\u95BE\u5024\u3092\u6E80\u305F\u30593\xD7\
  3\u9818\u57DF\u3060\u3051\u3067\u753B\u50CF\u3092\u5E73\u6ED1\u5316\u3059\u308B"
---

非負濃度の整数画像と閾値に対し、全12本の内部隣接辺の濃度差が閾値以下となる3×3領域を有効とする。各領域の平均を切り捨て、各画素をそれを含む有効領域の平均値の平均（切り捨て）に置き換える。

## API

`smooth_patch_average_filter(image,threshold)`。二段階の切り捨てを区別する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SmoothPatchAverageFilter.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a{{1,1,1},{1,4,1},{1,1,1}}; auto b=smooth_patch_average_filter(a,3); assert(b[1][1]==1);
}
~~~
{% endraw %}

## 正当性

各3×3の有効性と平均は元画像だけから定まる。有効なら9セルに同じ切り捨て平均を足し、全領域処理後に参加領域数で割ることで順序による差を除く。

## 計算量・制約

時間・空間ともに $O(HW)$。
