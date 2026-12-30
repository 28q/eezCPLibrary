---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_29.cpp
    title: tests/sequence_grid2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_29_samples.cpp
    title: tests/sequence_grid2_29_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LayeredDiamondLanding.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LayeredDiamondLanding.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LayeredDiamondLanding.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/LayeredDiamondLanding.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LayeredDiamondLanding.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <cmath>\n\
    namespace eez::daily::board {\ninline long double layered_diamond_landing(int\
    \ n, int x, int y) {\n  if (n < 0 || n > 1000000 || x < -10000 || x > 10000 ||\
    \ y < -10000 || y > 10000) {\n    throw std::invalid_argument(\"diamond range\"\
    );\n  }\n  if (y < 0 || ((std::abs(x) + y) & 1)) {\n    return 0;\n  }\n  int\
    \ l = (std::abs(x) + y) / 2, used = l * (2 * l - 1), cap = 2 * l, t = n - used;\n\
    \  if (t <= 0) {\n    return 0;\n  }\n  if (t >= 4 * l + 1) {\n    return 1;\n\
    \  }\n  if (x == 0 || y + 1 > t || y + 1 > cap) {\n    return 0;\n  }\n  if (y\
    \ + 1 <= t - cap) {\n    return 1;\n  }\n  long double ans = 0, logbase = std::lgamma(t\
    \ + 1.L) - t * std::log(2.L);\n  for (int k = y + 1; k <= t; ++k) {\n    ans +=\
    \ std::exp(logbase - std::lgamma(k + 1.L) - std::lgamma(t - k + 1.L));\n  }\n\
    \  return std::clamp(ans, 0.L, 1.L);\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LayeredDiamondLanding.hpp
  requiredBy:
  - tests/sequence_grid2_29.cpp
  - tests/sequence_grid2_29_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LayeredDiamondLanding.hpp
layout: document
title: "\u4E8C\u65B9\u5411\u306E\u5BB9\u91CF\u5236\u9650\u4ED8\u304D\u4E00\u69D8\u9078\
  \u629E\u306B\u3088\u308B\u83F1\u5F62\u683C\u5B50\u70B9\u306E\u5360\u6709\u78BA\u7387"
---

菱形を原点の鉛直線から順に落とす。空いた斜面が二つなら等確率で左右を選び、一方が満杯なら他方に落ちる。N個後に指定座標が占有される確率を求める。

## API

`layered_diamond_landing(n,x,y)`。N は0から百万、座標は絶対値1万以内、格子の非対応点の確率は0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LayeredDiamondLanding.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=layered_diamond_landing(3,2,0); assert(p>0.74999L && p<0.75001L);
}
~~~
{% endraw %}

## 正当性

層番号は (|x|+y)/2。内側の完成層を除くと左右斜面には同じ容量がある。t 回の公平な左右選択を用意したとき、一方の実際の個数は二項個数を [t−容量,容量] に切り詰めた値。したがって確定する上下限以外は通常の二項上側確率でよい。

## 計算量・制約

時間 $O(\sqrt{N})$、追加空間 $O(1)$。
