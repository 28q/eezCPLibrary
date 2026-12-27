---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_21.cpp
    title: tests/sequence_grid2_21.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_21_samples.cpp
    title: tests/sequence_grid2_21_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NonnegativeRowColumnSummands.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonnegativeRowColumnSummands.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NonnegativeRowColumnSummands.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/NonnegativeRowColumnSummands.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonnegativeRowColumnSummands.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::pair<std::vector<int>, std::vector<int>>>\nnonnegative_row_column_summands(const\
    \ Matrix &a) {\n  auto [h, w] = detail::shape(a);\n  if (!h || !w) {\n    throw\
    \ std::invalid_argument(\"empty board\");\n  }\n  std::vector<int> rows(h), cols(w);\n\
    \  for (int r = 0; r < h; ++r) {\n    rows[r] = *std::min_element(a[r].begin(),\
    \ a[r].end());\n    if (rows[r] < 0) {\n      throw std::invalid_argument(\"negative\"\
    );\n    }\n  }\n  for (int c = 0; c < w; ++c) {\n    cols[c] = a[0][c] - rows[0];\n\
    \  }\n  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n   \
    \   if (std::int64_t(rows[r]) + cols[c] != a[r][c]) {\n        return std::nullopt;\n\
    \      }\n    }\n  }\n  return std::pair{std::move(rows), std::move(cols)};\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NonnegativeRowColumnSummands.hpp
  requiredBy:
  - tests/sequence_grid2_21.cpp
  - tests/sequence_grid2_21_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NonnegativeRowColumnSummands.hpp
layout: document
title: "\u5404\u30BB\u30EB\u3092\u975E\u8CA0\u306E\u884C\u5024\u3068\u5217\u5024\u306E\
  \u548C\u306B\u5206\u89E3\u3059\u308B"
---

非負整数の長方形に対して各セルが行の値と列の値の和になるような二つの非負整数列を求める。

## API

`nonnegative_row_column_summands(a)`。正の縦横サイズを指定し、各行の最小セルをその行の値とする正規形を返す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NonnegativeRowColumnSummands.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=nonnegative_row_column_summands({{4,7},{1,4}}); assert(p && p->first[1]==1 && p->second[1]==3);
}
~~~
{% endraw %}

## 正当性

解が存在すれば、全列値の最小を全列から引いて各行に足せる。正規化すると各行値はその行の最小値に一致し、各列値は先頭行から一意に復元できる。全セルを再度調べれば十分。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(H+W)$。
