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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ClippedSpiralWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClippedSpiralWalk.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ClippedSpiralWalk.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ClippedSpiralWalk.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClippedSpiralWalk.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<Cell> clipped_spiral_walk(int h, int w, Cell start) {\n\
    \  if (h <= 0 || w <= 0 || std::int64_t(h) * w > std::numeric_limits<int>::max()\
    \ - 1 ||\n      start.r < 0 || start.r >= h || start.c < 0 || start.c >= w) {\n\
    \    throw std::invalid_argument(\"dimensions or start\");\n  }\n  using I = std::int64_t;\n\
    \  I r = start.r, c = start.c;\n  std::vector<Cell> out{start};\n  out.reserve(h\
    \ * w);\n  for (I turn = 0; out.size() < static_cast<std::size_t>(h * w); ++turn)\
    \ {\n    int d = static_cast<int>((turn + 1) % 4);\n    I len = turn / 2 + 1,\
    \ lo = 1, hi = len;\n    auto clip = [&](I base, int step, int bound) {\n    \
    \  if (step == 0) {\n        if (base < 0 || base >= bound) {\n          hi =\
    \ 0;\n        }\n      } else if (step == 1) {\n        lo = std::max(lo, -base);\n\
    \        hi = std::min(hi, bound - 1 - base);\n      } else {\n        lo = std::max(lo,\
    \ base - bound + 1);\n        hi = std::min(hi, base);\n      }\n    };\n    clip(r,\
    \ detail::dr[d], h);\n    clip(c, detail::dc[d], w);\n    for (I t = lo; t <=\
    \ hi; ++t) {\n      out.push_back(\n          {static_cast<int>(r + t * detail::dr[d]),\
    \ static_cast<int>(c + t * detail::dc[d])});\n    }\n    r += len * detail::dr[d];\n\
    \    c += len * detail::dc[d];\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ClippedSpiralWalk.hpp
  requiredBy:
  - tests/sequence_grid2_06.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ClippedSpiralWalk.hpp
layout: document
title: "\u76E4\u5916\u3082\u901A\u308B\u53F3\u56DE\u308A\u87BA\u65CB\u306E\u8A2A\u554F\
  \u9806\u3092\u76E4\u5185\u3060\u3051\u5217\u6319\u3059\u308B"
---

長方形の開始セルから右、下、左、上の順に 1,1,2,2,3,3,… 歩ずつ進み続ける。盤外に出ても曲がり方は変えない。盤内の全セルを初めて訪れる順序を求める。

## API

`clipped_spiral_walk(h,w,start)`。縦横正、開始セルは盤内。大きく盤外を通る線分は歩数分のループを行わない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ClippedSpiralWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=clipped_spiral_walk(1,4,{0,2});
    assert((a==std::vector<Cell>{{0,2},{0,3},{0,1},{0,0}}));
}
~~~
{% endraw %}

## 正当性

各直線区間の開始・終了を歩数から直接計算し、その区間のうち長方形に含まれる添字の共通部分のみ列挙する。起点の周囲の各リングを螺旋が重複なく一周するので盤内から漏れない。

## 計算量・制約

時間 $O(HW)$、出力以外の領域 $O(1)$。直線区間数は $O(\max(H,W))$。
