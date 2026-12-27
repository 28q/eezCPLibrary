---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_38.cpp
    title: tests/sequence_grid2_38.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_38_samples.cpp
    title: tests/sequence_grid2_38_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/QuadrantHalfTurnStream.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuadrantHalfTurnStream.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/QuadrantHalfTurnStream.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/QuadrantHalfTurnStream.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuadrantHalfTurnStream.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<std::string> quadrant_half_turn_stream(const std::vector<std::string>\
    \ &a,\n                                                          const std::vector<Cell>\
    \ &cuts) {\n  auto [h, w] = detail::shape(a);\n  std::int64_t off_r = 0, off_c\
    \ = 0;\n  int sign = 1;\n  auto mod = [](std::int64_t x, int m) {\n    if (!m)\
    \ {\n      return std::int64_t(0);\n    }\n    x %= m;\n    return x < 0 ? x +\
    \ m : x;\n  };\n  for (auto p : cuts) {\n    if (p.r < 0 || p.r > h || p.c < 0\
    \ || p.c > w) {\n      throw std::invalid_argument(\"quadrant boundary\");\n \
    \   }\n    sign = -sign;\n    off_r = mod(std::int64_t(p.r) - 1 - off_r, h);\n\
    \    off_c = mod(std::int64_t(p.c) - 1 - off_c, w);\n  }\n  auto b = a;\n  for\
    \ (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      b[mod(off_r\
    \ + sign * r, h)][mod(off_c + sign * c, w)] = a[r][c];\n    }\n  }\n  return b;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/QuadrantHalfTurnStream.hpp
  requiredBy:
  - tests/sequence_grid2_38_samples.cpp
  - tests/sequence_grid2_38.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/QuadrantHalfTurnStream.hpp
layout: document
title: "\u7E26\u6A2A\u306E\u5207\u308C\u76EE\u3067\u56DB\u5206\u3057\u305F\u5404\u9818\
  \u57DF\u306E\u534A\u56DE\u8EE2\u3092\u4E00\u62EC\u9069\u7528\u3059\u308B"
---

各命令で指定行境界・列境界により盤を四分し、四つの領域をそれぞれ180度回す。命令列をすべて実行した後の盤を求める。

## API

`quadrant_half_turn_stream(board,cuts)`。各Cellは上側行数・左側列数。端の切れ目も許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/QuadrantHalfTurnStream.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::string> b; b.emplace_back("abc"); b.emplace_back("def");
    auto a=quadrant_half_turn_stream(b,{{1,1}}); assert(a[0]=="acb" && a[1]=="dfe");
}
~~~
{% endraw %}

## 正当性

高さHの盤を上a行と残りで反転すると、行番号rはどちら側でも a−1−r (mod H) へ移る。列も同様。各軸の写像を符号とずれだけで更新し、全命令の後に各セルを一度だけ移す。

## 計算量・制約

時間 $O(Q+HW)$、出力外の空間 $O(1)$。
