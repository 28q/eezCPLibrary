---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_41.cpp
    title: tests/sequence_grid2_41.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_41_samples.cpp
    title: tests/sequence_grid2_41_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryRowValueFlipPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinaryRowValueFlipPlan.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BinaryRowValueFlipPlan.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryRowValueFlipPlan.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinaryRowValueFlipPlan.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct BinaryRowValuePlan {\n  std::vector<bool> rows, cols;\n  std::vector<int>\
    \ ones;\n  std::optional<std::uint64_t> score64;\n};\ninline BinaryRowValuePlan\
    \ binary_row_value_flip_plan(const Bits &b) {\n  auto [h, w] = detail::bits(b);\n\
    \  BinaryRowValuePlan z{std::vector<bool>(h), std::vector<bool>(w), std::vector<int>(w),\
    \ 0};\n  if (!w) {\n    return z;\n  }\n  for (int i = 0; i < h; ++i) {\n    z.rows[i]\
    \ = b[i][0] == '0';\n    for (int j = 0; j < w; ++j) {\n      z.ones[j] += ((b[i][j]\
    \ == '1') != z.rows[i]);\n    }\n  }\n  for (int j = 0; j < w; ++j) {\n    if\
    \ (z.ones[j] < h - z.ones[j]) {\n      z.cols[j] = true;\n      z.ones[j] = h\
    \ - z.ones[j];\n    }\n    auto x = std::uint64_t(z.ones[j]);\n    if (z.score64)\
    \ {\n      if (*z.score64 > (std::numeric_limits<std::uint64_t>::max() - x) /\
    \ 2) {\n        z.score64.reset();\n      } else {\n        *z.score64 = 2 * (*z.score64)\
    \ + x;\n      }\n    }\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BinaryRowValueFlipPlan.hpp
  requiredBy:
  - tests/sequence_grid2_41.cpp
  - tests/sequence_grid2_41_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BinaryRowValueFlipPlan.hpp
layout: document
title: "\u884C\u30FB\u5217\u53CD\u8EE2\u3067\u5404\u884C\u3092\u4E8C\u9032\u6574\u6570\
  \u3068\u3057\u3066\u8AAD\u3093\u3060\u7DCF\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

二値盤の任意の行または列を反転できる。左端を最上位ビットとした各行の非負整数の総和を最大化する反転集合と各桁の1の個数を求める。

## API

`binary_row_value_flip_plan(board)`。総和が64bitを超えても桁別結果と手順は正確。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BinaryRowValueFlipPlan.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("00"); b.emplace_back("10"); auto z=binary_row_value_flip_plan(b); assert(z.score64==5);
}
~~~
{% endraw %}

## 正当性

固定した列反転の下では各行の最上位を1にする方が残り全桁の利得より有利。最上位の列反転は行反転全体への移し替えで不要。その後の各列は独立なので多数側を1にする。

## 計算量・制約

時間 $O(HW)$、空間 $O(H+W)$。
