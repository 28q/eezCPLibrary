---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_48.cpp
    title: tests/sequence_grid2_48.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_48_samples.cpp
    title: tests/sequence_grid2_48_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CenterReturnBilliards.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CenterReturnBilliards.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CenterReturnBilliards.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CenterReturnBilliards.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CenterReturnBilliards.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <cmath>\n\n\
    namespace eez::daily::board {\nstruct CenterReturnShot {\n  long double degrees,\
    \ speed, vx, vy;\n};\ninline CenterReturnShot center_return_billiards(int w, int\
    \ h, long double seconds, int vertical,\n                                    \
    \            int horizontal) {\n  if (w <= 0 || h <= 0 || !std::isfinite(seconds)\
    \ || seconds <= 0 || vertical < 0 ||\n      horizontal < 0) {\n    throw std::invalid_argument(\"\
    table/time/count\");\n  }\n  long double x = static_cast<long double>(w) * vertical\
    \ / seconds,\n              y = static_cast<long double>(h) * horizontal / seconds;\n\
    \  return {std::atan2(y, x) * 180 / std::acos(-1.L), std::hypot(x, y), x, y};\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CenterReturnBilliards.hpp
  requiredBy:
  - tests/sequence_grid2_48_samples.cpp
  - tests/sequence_grid2_48.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CenterReturnBilliards.hpp
layout: document
title: "\u9577\u65B9\u5F62\u53F0\u306E\u4E2D\u592E\u3078\u623B\u308B\u53CD\u5C04\u56DE\
  \u6570\u304B\u3089\u521D\u901F\u3068\u89D2\u5EA6\u3092\u6C42\u3081\u308B"
---

長方形台の中央から第一象限へ球を送り、指定時間後に中央へ戻す。縦壁・横壁での反射回数を与えて発射角、初速、水平・鉛直速度を求める。

## API

`center_return_billiards(w,h,seconds,vertical,horizontal)`。角での同時反射は両方に数える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CenterReturnBilliards.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=center_return_billiards(3,4,1,1,1);assert(z.speed==5);
}
~~~
{% endraw %}

## 正当性

反射の度に台を鏡映して展開する。中央の像と元の中央の差は各方向の辺長と反射数の積。この直線変位を経過時間で割ればよい。

## 計算量・制約

時間・空間 $O(1)$。
