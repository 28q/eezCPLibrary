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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TiltedBoxFill.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TiltedBoxFill.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TiltedBoxFill.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TiltedBoxFill.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TiltedBoxFill.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <cmath>\n\n\
    namespace eez::daily::board {\nstruct TiltedBoxVolume {\n  long double left, spilled;\n\
    };\ninline TiltedBoxVolume tilted_box_fill(long double l, long double w, long\
    \ double h, long double deg,\n                                       long double\
    \ initial) {\n  if (!std::isfinite(l) || !std::isfinite(w) || !std::isfinite(h)\
    \ || !std::isfinite(deg) ||\n      !std::isfinite(initial) || l <= 0 || h <= 0\
    \ || w <= 0 || deg < 0 || deg > 90 || initial < 0 ||\n      initial > l * w *\
    \ h) {\n    throw std::invalid_argument(\"prism\");\n  }\n  long double cap =\
    \ l * w * h;\n  if (deg == 90) {\n    cap = 0;\n  } else if (deg > 0) {\n    long\
    \ double t = std::tan(deg * std::acos(-1.L) / 180);\n    cap = w * (l * t <= h\
    \ ? l * (h - l * t / 2) : h * (h / t) / 2);\n  }\n  auto left = std::min(initial,\
    \ cap);\n  return {left, initial - left};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TiltedBoxFill.hpp
  requiredBy:
  - tests/sequence_grid2_46.cpp
  - tests/sequence_grid2_46_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TiltedBoxFill.hpp
layout: document
title: "\u958B\u3044\u305F\u76F4\u65B9\u4F53\u3092\u50BE\u3051\u305F\u5F8C\u306E\u6DB2\
  \u4F53\u306E\u6B8B\u91CF\u3068\u6D41\u51FA\u91CF\u3092\u6C42\u3081\u308B"
---

長さL、幅W、高さHの箱に初期体積の液体を入れ、幅に平行な底辺を軸に指定角度まで傾ける。こぼれた後の体積を求める。

## API

`tilted_box_fill(l,w,h,degrees,initial)`。0度から90度まで。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TiltedBoxFill.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(std::abs(tilted_box_fill(2,1,2,45,4).left-2)<1e-10L);
}
~~~
{% endraw %}

## 正当性

開口側の縁を通る水平線より下だけに液体が残る。長さ方向の断面が台形か三角形かで切り替え、その面積に幅を掛けて保持容量を得る。

## 計算量・制約

時間・空間 $O(1)$、浮動小数。
