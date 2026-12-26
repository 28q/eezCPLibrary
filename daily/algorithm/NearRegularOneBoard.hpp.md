---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_17.cpp
    title: tests/sequence_grid2_17.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_17_samples.cpp
    title: tests/sequence_grid2_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NearRegularOneBoard.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearRegularOneBoard.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NearRegularOneBoard.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/NearRegularOneBoard.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearRegularOneBoard.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::pair<int, Bits> near_regular_one_board(int n, std::int64_t k)\
    \ {\n  if (n <= 0 || k < 0 || k > std::int64_t(n) * n) {\n    throw std::invalid_argument(\"\
    board cardinality\");\n  }\n  Bits a(n, std::string(n, '0'));\n  for (std::int64_t\
    \ j = 0; j < k; ++j) {\n    auto r = j % n, c = (r + j / n) % n;\n    a[r][c]\
    \ = '1';\n  }\n  return {k % n ? 2 : 0, std::move(a)};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NearRegularOneBoard.hpp
  requiredBy:
  - tests/sequence_grid2_17.cpp
  - tests/sequence_grid2_17_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NearRegularOneBoard.hpp
layout: document
title: "\u884C\u548C\u3068\u5217\u548C\u306E\u3070\u3089\u3064\u304D\u304C\u6700\u5C0F\
  \u306E\u914D\u7F6E\u3092\u69CB\u6210\u3059\u308B"
---

一辺 N の二値盤にちょうど K 個の1を置き、行和の範囲の二乗と列和の範囲の二乗の和を最小にする盤を求める。

## API

`near_regular_one_board(n,k)` は `{score, board}` を返す。$0\le K\le N^2$、$N\ge1$。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NearRegularOneBoard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto [score,g]=near_regular_one_board(3,4); assert(score==2 && g.size()==3);
}
~~~
{% endraw %}

## 正当性

巡回対角線を一本埋めると、全行・全列に1個ずつ加わる。最後の部分対角線の寄与は各行・各列で0か1。N が K を割らないときはどちらの範囲も少なくとも1なので最適。

## 計算量・制約

出力を含め時間・空間 $O(N^2)$。
