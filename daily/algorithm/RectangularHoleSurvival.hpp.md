---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_28.cpp
    title: tests/sequence_grid2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_28_samples.cpp
    title: tests/sequence_grid2_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RectangularHoleSurvival.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangularHoleSurvival.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RectangularHoleSurvival.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RectangularHoleSurvival.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangularHoleSurvival.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <cmath>\n\
    namespace eez::daily::board {\ninline long double rectangular_hole_survival(int\
    \ h, int w, Cell l, Cell r) {\n  if (h <= 0 || w <= 0 || h > 100000 || w > 100000\
    \ || l.r < 0 || l.c < 0 || l.r > r.r ||\n      l.c > r.c || r.r >= h || r.c >=\
    \ w) {\n    throw std::invalid_argument(\"rectangle\");\n  }\n  if ((l.r == 0\
    \ && l.c == 0) || (r.r == h - 1 && r.c == w - 1)) {\n    return 0;\n  }\n  auto\
    \ side = [](int x, int count) {\n    long double s = 0, ln = std::log(2.L);\n\
    \    for (int y = 0; y < count; ++y) {\n      long double a = std::lgamma(1.L\
    \ + x + y) - std::lgamma(1.L + x) - std::lgamma(1.L + y) -\n                 \
    \     (x + y + 1.L) * ln;\n      s += std::exp(a);\n    }\n    return s;\n  };\n\
    \  return std::clamp((r.c + 1 < w ? side(r.c, l.r) : 0.L) + (r.r + 1 < h ? side(r.r,\
    \ l.c) : 0.L),\n                    0.L, 1.L);\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RectangularHoleSurvival.hpp
  requiredBy:
  - tests/sequence_grid2_28_samples.cpp
  - tests/sequence_grid2_28.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RectangularHoleSurvival.hpp
layout: document
title: "\u9577\u65B9\u5F62\u7981\u6B62\u9818\u57DF\u4ED8\u304D\u306E\u53F3\u4E0B\u30E9\
  \u30F3\u30C0\u30E0\u30A6\u30A9\u30FC\u30AF\u5230\u9054\u78BA\u7387"
---

右か下に等確率で進み、外周で一方しか選べなければ必ずその方向に進むロボットに対し、欠落した長方形を避けて左上から右下へ到達する確率を求める。

## API

`rectangular_hole_survival(h,w,top_left,bottom_right)`。穴は両端を含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RectangularHoleSurvival.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=rectangular_hole_survival(3,3,{1,1},{1,1}); assert(p>0.499999L && p<0.500001L);
}
~~~
{% endraw %}

## 正当性

生存経路は穴の上を通って右辺を越えるか、左を通って下辺を越えるかのどちらか一方。その一歩の直前までは右端・下端に触れないので、到達確率は二項係数と2の累乗で表せる。出発点か終点が穴なら成功確率は0。

## 計算量・制約

時間 $O(H+W)$、追加空間 $O(1)$。各辺は公式制約と同じ $10^5$ 以下。
