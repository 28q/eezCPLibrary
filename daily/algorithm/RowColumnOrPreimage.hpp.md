---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_06.cpp
    title: tests/sequence_grid2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RowColumnOrPreimage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowColumnOrPreimage.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RowColumnOrPreimage.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RowColumnOrPreimage.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowColumnOrPreimage.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<Bits> row_column_or_preimage(const Bits &g) {\n  auto\
    \ [h, w] = detail::bits(g);\n  if (!h || !w) {\n    throw std::invalid_argument(\"\
    empty\");\n  }\n  std::vector<bool> row(h, true), col(w, true), on_row(h), on_col(w);\n\
    \  for (int i = 0; i < h; ++i) {\n    for (int j = 0; j < w; ++j) {\n      if\
    \ (g[i][j] == '0') {\n        row[i] = false;\n        col[j] = false;\n     \
    \ }\n    }\n  }\n  Bits out(h, std::string(w, '0'));\n  for (int i = 0; i < h;\
    \ ++i) {\n    for (int j = 0; j < w; ++j) {\n      if (row[i] && col[j]) {\n \
    \       out[i][j] = '1';\n        on_row[i] = true;\n        on_col[j] = true;\n\
    \      }\n    }\n  }\n  for (int i = 0; i < h; ++i) {\n    for (int j = 0; j <\
    \ w; ++j) {\n      if ((on_row[i] || on_col[j]) != (g[i][j] == '1')) {\n     \
    \   return std::nullopt;\n      }\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RowColumnOrPreimage.hpp
  requiredBy:
  - tests/sequence_grid2_06.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RowColumnOrPreimage.hpp
layout: document
title: "\u884C\u3068\u5217\u306E\u8AD6\u7406\u548C\u3067\u4F5C\u3089\u308C\u305F\u4E8C\
  \u5024\u884C\u5217\u3092\u9006\u69CB\u6210\u3059\u308B"
---

目標の二値行列に対し、各セルを「その行または列に1が存在するか」で一斉に置き換えると目標に一致する二値行列を一つ構成する。

## API

`row_column_or_preimage(g)`。縦横正の0/1盤。返す元盤の1セルは、それぞれを1にしても目標の0と矛盾しない全候補。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RowColumnOrPreimage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=row_column_or_preimage({"11","10"});
    assert(a&&(*a==Bits{"10","00"}));
}
~~~
{% endraw %}

## 正当性

目標に0がある行・列の全元セルは0でなければならない。それ以外をすべて1とした最大候補でも作れない目標の1は、候補を減らしても作れない。候補を実際に変換して一致を調べれば十分。

## 計算量・制約

時間 $O(HW)$、出力を除く領域 $O(H+W)$。
