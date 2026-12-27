---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_35.cpp
    title: tests/sequence_grid2_35.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_35_samples.cpp
    title: tests/sequence_grid2_35_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PixelPanelCommands.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PixelPanelCommands.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PixelPanelCommands.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PixelPanelCommands.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PixelPanelCommands.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nclass PixelPanelCommands {\n  int h, w, count = 0;\n  Bits b;\n\npublic:\n\
    \  PixelPanelCommands(int rows, int cols) : h(rows), w(cols) {\n    if (h <= 0\
    \ || w <= 0 || std::int64_t(h) * w > INT32_MAX - 1) {\n      throw std::invalid_argument(\"\
    panel\");\n    }\n    b.assign(h, std::string(w, '0'));\n  }\n  void light(int\
    \ rows, int cols) {\n    if (rows < 0 || rows > h || cols < 0 || cols > w) {\n\
    \      throw std::invalid_argument(\"lit rect\");\n    }\n    for (int r = 0;\
    \ r < rows; ++r) {\n      for (int c = 0; c < cols; ++c) {\n        if (b[r][c]\
    \ == '0') {\n          b[r][c] = '1';\n          ++count;\n        }\n      }\n\
    \    }\n  }\n  void row_right(int r, std::uint64_t shift) {\n    if (r < 0 ||\
    \ r >= h) {\n      throw std::out_of_range(\"panel row\");\n    }\n    int d =\
    \ shift % w;\n    std::rotate(b[r].begin(), b[r].end() - d, b[r].end());\n  }\n\
    \  void column_down(int c, std::uint64_t shift) {\n    if (c < 0 || c >= w) {\n\
    \      throw std::out_of_range(\"panel column\");\n    }\n    int d = shift %\
    \ h;\n    std::string buf(h, '0');\n    for (int r = 0; r < h; ++r) {\n      buf[(std::int64_t(r)\
    \ + d) % h] = b[r][c];\n    }\n    for (int r = 0; r < h; ++r) {\n      b[r][c]\
    \ = buf[r];\n    }\n  }\n  const Bits &pixels() const { return b; }\n  int lit()\
    \ const { return count; }\n};\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PixelPanelCommands.hpp
  requiredBy:
  - tests/sequence_grid2_35.cpp
  - tests/sequence_grid2_35_samples.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PixelPanelCommands.hpp
layout: document
title: "\u70B9\u706F\u77E9\u5F62\u3068\u884C\u30FB\u5217\u30B9\u30AF\u30ED\u30FC\u30EB\
  \u3092\u53D7\u3051\u308B\u8868\u793A\u76E4\u3092\u66F4\u65B0\u3059\u308B"
---

初めは消灯した表示盤に対し、左上矩形の点灯、指定行の右回転、指定列の下回転を順番に適用し、表示と点灯数を得る。

## API

`PixelPanelCommands(h,w)` の `light(height,width)`、`row_right(row,shift)`、`column_down(col,shift)`、`pixels(),lit()`。シフトは非負。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PixelPanelCommands.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    PixelPanelCommands p(2,3); p.light(1,2); p.column_down(0,1); assert(p.lit()==2 && p.pixels()[1]=="100");
}
~~~
{% endraw %}

## 正当性

点灯はまだ0のセルだけを数に足し、循環シフトはセルの置換なので点灯数を保つ。行・列の向きに合わせ、シフト量を長さで割った余りの距離だけ右・下に戻す。

## 計算量・制約

矩形点灯 $O(hw)$、行回転 $O(W)$、列回転 $O(H)$、点灯数 $O(1)$。
