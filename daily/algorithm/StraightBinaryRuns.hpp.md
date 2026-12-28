---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_46.cpp
    title: tests/sequence_grid2_46.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_46_samples.cpp
    title: tests/sequence_grid2_46_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StraightBinaryRuns.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StraightBinaryRuns.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/StraightBinaryRuns.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/StraightBinaryRuns.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StraightBinaryRuns.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\n\
    namespace eez::daily::board {\nstruct BinaryLineRun {\n  int length = 0;\n  Cell\
    \ first{-1, -1}, last{-1, -1};\n};\ninline std::array<BinaryLineRun, 4> straight_binary_runs(const\
    \ Bits &a) {\n  auto [h, w] = detail::bits(a);\n  std::array<BinaryLineRun, 4>\
    \ z{};\n  constexpr int dr[] = {0, 1, 1, 1}, dc[] = {1, 0, 1, -1};\n  auto on\
    \ = [&](int r, int c) { return r >= 0 && r < h && c >= 0 && c < w && a[r][c] ==\
    \ '1'; };\n  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n\
    \      if (on(r, c)) {\n        for (int d = 0; d < 4; ++d) {\n          if (on(r\
    \ - dr[d], c - dc[d])) {\n            continue;\n          }\n          int u\
    \ = r, v = c, k = 1;\n          while (on(u + dr[d], v + dc[d])) {\n         \
    \   u += dr[d];\n            v += dc[d];\n            ++k;\n          }\n    \
    \      if (k > z[d].length) {\n            z[d] = {k, {r, c}, {u, v}};\n     \
    \     }\n        }\n      }\n    }\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StraightBinaryRuns.hpp
  requiredBy:
  - tests/sequence_grid2_46.cpp
  - tests/sequence_grid2_46_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StraightBinaryRuns.hpp
layout: document
title: "\u56DB\u3064\u306E\u8EF8\u65B9\u5411\u3067\u6700\u9577\u306E1\u306E\u9023\u7D9A\
  \u5217\u3068\u4E21\u7AEF\u3092\u6C42\u3081\u308B"
---

0/1盤の横・縦・両対角線上で、連続する1の最長区間を各方向について求める。

## API

`straight_binary_runs(board)`。方向は右・下・右下・左下。空ランの両端は(-1,-1)。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StraightBinaryRuns.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("01");b.emplace_back("10");assert(straight_binary_runs(b)[3].length==2);
}
~~~
{% endraw %}

## 正当性

直線上の直前セルが1なら途中点なので走査しない。極大ランは各方向の始点から一度だけ訪れる。

## 計算量・制約

時間 $O(HW)$、補助空間 $O(1)$。
