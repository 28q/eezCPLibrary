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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedLineMinorities.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrescribedLineMinorities.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PrescribedLineMinorities.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedLineMinorities.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrescribedLineMinorities.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<Bits> prescribed_line_minorities(int h, int w, int a,\
    \ int b) {\n  if (h < 1 || w < 1 || std::int64_t(h) * w >= std::numeric_limits<int>::max())\
    \ {\n    throw std::invalid_argument(\"shape\");\n  }\n  if (a < 0 || a > w /\
    \ 2 || b < 0 || b > h / 2) {\n    return std::nullopt;\n  }\n  Bits out(h, std::string(w,\
    \ '0'));\n  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n\
    \      if ((r < b) == (c < a)) {\n        out[r][c] = '1';\n      }\n    }\n \
    \ }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PrescribedLineMinorities.hpp
  requiredBy:
  - tests/sequence_grid2_22.cpp
  - tests/sequence_grid2_22_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrescribedLineMinorities.hpp
layout: document
title: "\u5168\u884C\u30FB\u5168\u5217\u3067 min(0 \u306E\u500B\u6570,1 \u306E\u500B\
  \u6570) \u3092\u6307\u5B9A\u3057\u305F\u4E8C\u5024\u884C\u5217\u69CB\u6210"
---

二値長方形の各行で少ない方の色を A 個、各列で少ない方の色を B 個とする盤を一つ求める。各線でどちらの色が少ないかは固定しない。

## API

`prescribed_line_minorities(h,w,a,b)`。正のサイズ。少数色数が半分を超えれば nullopt。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PrescribedLineMinorities.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=prescribed_line_minorities(3,4,1,1); assert(a && (*a)[0].size()==4);
}
~~~
{% endraw %}

## 正当性

最初の A 列と残りの列、最初の B 行と残りの行で四区画に分け、斜めの二区画だけを1にする。どの行も個数 A と W−A、どの列も B と H−B を持つ。

## 計算量・制約

時間・出力空間 $O(HW)$。
