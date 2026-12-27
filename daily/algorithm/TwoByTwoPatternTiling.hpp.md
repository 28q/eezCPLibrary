---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_30.cpp
    title: tests/sequence_grid2_30.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_30_samples.cpp
    title: tests/sequence_grid2_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoByTwoPatternTiling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoByTwoPatternTiling.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoByTwoPatternTiling.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoByTwoPatternTiling.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoByTwoPatternTiling.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::vector<Cell>> two_by_two_pattern_tiling(Bits a)\
    \ {\n  auto [h, w] = detail::bits(a);\n  std::vector<Cell> p;\n  for (int r =\
    \ 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      if (a[r][c] == '1')\
    \ {\n        if (r + 1 == h || c + 1 == w || a[r + 1][c] != '1' || a[r][c + 1]\
    \ != '1' ||\n            a[r + 1][c + 1] != '1') {\n          return {};\n   \
    \     }\n        p.push_back({r, c});\n        a[r][c] = a[r + 1][c] = a[r][c\
    \ + 1] = a[r + 1][c + 1] = '0';\n      }\n    }\n  }\n  return p;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoByTwoPatternTiling.hpp
  requiredBy:
  - tests/sequence_grid2_30_samples.cpp
  - tests/sequence_grid2_30.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoByTwoPatternTiling.hpp
layout: document
title: "\u6307\u5B9A\u30BB\u30EB\u3092\u91CD\u306A\u3089\u306A\u30442\xD72\u30BF\u30A4\
  \u30EB\u3060\u3051\u3067\u6B63\u78BA\u306B\u8986\u3046"
---

二値盤に対し、1のセルだけを互いに重ならない軸平行の2×2正方形ですべて覆えるかを判定し、可能ならタイルの位置を求める。

## API

`two_by_two_pattern_tiling(bits)`。すべて0は空の解。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoByTwoPatternTiling.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=two_by_two_pattern_tiling({"110","110"}); assert(p && p->size()==1 && (p->front()==Cell{0,0}));
}
~~~
{% endraw %}

## 正当性

残った1のうち辞書順最小のセルを覆うタイルは、それを左上に持つものに限る。他の配置では既に使ったセルまたは0を覆う。したがって唯一の候補を消す処理を繰り返せばよい。

## 計算量・制約

時間・空間ともに $O(HW)$。
