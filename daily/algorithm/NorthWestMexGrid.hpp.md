---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_16.cpp
    title: tests/sequence_grid2_16.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_16_samples.cpp
    title: tests/sequence_grid2_16_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NorthWestMexGrid.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NorthWestMexGrid.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NorthWestMexGrid.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/NorthWestMexGrid.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NorthWestMexGrid.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::uint64_t north_west_mex_cell(std::uint64_t r, std::uint64_t c)\
    \ { return r ^ c; }\ninline std::vector<std::vector<std::uint64_t>>\nnorth_west_mex_window(std::uint64_t\
    \ r, std::uint64_t c, int h, int w) {\n  if (h < 0 || w < 0 ||\n      (h && std::uint64_t(h\
    \ - 1) > std::numeric_limits<std::uint64_t>::max() - r) ||\n      (w && std::uint64_t(w\
    \ - 1) > std::numeric_limits<std::uint64_t>::max() - c)) {\n    throw std::invalid_argument(\"\
    window\");\n  }\n  std::vector<std::vector<std::uint64_t>> out(h, std::vector<std::uint64_t>(w));\n\
    \  for (int i = 0; i < h; ++i) {\n    for (int j = 0; j < w; ++j) {\n      out[i][j]\
    \ = north_west_mex_cell(r + i, c + j);\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NorthWestMexGrid.hpp
  requiredBy:
  - tests/sequence_grid2_16.cpp
  - tests/sequence_grid2_16_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NorthWestMexGrid.hpp
layout: document
title: "\u884C\u306E\u5DE6\u3068\u5217\u306E\u4E0A\u306B\u898B\u3048\u306A\u3044\u6700\
  \u5C0F\u975E\u8CA0\u6574\u6570\u3092\u7F6E\u304F\u683C\u5B50\u3092\u69CB\u6210\u3059\
  \u308B"
---

北西から埋める格子で、各セルに「同じ行の左側または同じ列の上側に現れない最小の非負整数」を書く。指定セルの値、または任意の長方部分を求める。

## API

`north_west_mex_cell(r,c)` と `north_west_mex_window(r,c,h,w)`。添字は0始まりで uint64。ウィンドウ末尾座標が uint64 に収まること。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NorthWestMexGrid.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(north_west_mex_cell(2,4)==6);
    assert(north_west_mex_window(1,1,2,2)[1][1]==0);
}
~~~
{% endraw %}

## 正当性

求める値は r XOR c。これは同じ行または同じ列を過去に戻しても現れない。より小さい v があれば、v と r XOR c の最上位相違bitでは r または c の片方だけが1。そちらの座標を v と他方座標のXORへ置き換えれば、より前の位置で v が現れる。従ってちょうど mex である。

## 計算量・制約

単点は時間・領域 $O(1)$、$H\times W$ の出力は時間・領域 $O(HW)$。
