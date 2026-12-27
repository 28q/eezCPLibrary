---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_11.cpp
    title: tests/sequence_grid2_11.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_11_samples.cpp
    title: tests/sequence_grid2_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/KnightSurvivalProbability.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnightSurvivalProbability.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/KnightSurvivalProbability.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/KnightSurvivalProbability.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnightSurvivalProbability.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline long double knight_survival_probability(int h, int w, Cell s, int\
    \ k) {\n  if (h <= 0 || w <= 0 || std::int64_t(h) * w > std::numeric_limits<int>::max()\
    \ - 1 || s.r < 0 ||\n      s.r >= h || s.c < 0 || s.c >= w || k < 0) {\n    throw\
    \ std::invalid_argument(\"size/start/steps\");\n  }\n  std::vector<long double>\
    \ a(h * w), b(h * w);\n  a[s.r * w + s.c] = 1;\n  constexpr int dy[] = {-2, -2,\
    \ -1, -1, 1, 1, 2, 2}, dx[] = {-1, 1, -2, 2, -2, 2, -1, 1};\n  for (int t = 0;\
    \ t < k; ++t) {\n    std::fill(b.begin(), b.end(), 0);\n    for (int i = 0; i\
    \ < h * w; ++i) {\n      if (a[i] == 0) {\n        continue;\n      }\n      for\
    \ (int d = 0; d < 8; ++d) {\n        auto r = std::int64_t(i / w) + dy[d], c =\
    \ std::int64_t(i % w) + dx[d];\n        if (r >= 0 && r < h && c >= 0 && c < w)\
    \ {\n          b[r * w + c] += a[i] / 8;\n        }\n      }\n    }\n    a.swap(b);\n\
    \  }\n  long double p = 0;\n  for (auto x : a) {\n    p += x;\n  }\n  return p;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/KnightSurvivalProbability.hpp
  requiredBy:
  - tests/sequence_grid2_11_samples.cpp
  - tests/sequence_grid2_11.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/KnightSurvivalProbability.hpp
layout: document
title: "\u5404\u624B\u30678\u65B9\u5411\u3092\u7B49\u78BA\u7387\u306B\u9078\u3076\u30CA\
  \u30A4\u30C8\u304C\u76E4\u4E0A\u306B\u7559\u307E\u308B\u78BA\u7387"
---

長方形盤上の指定セルから、毎手ナイトの8着地点を等確率で選ぶ。盤外に出ればそこで失敗とし、K手すべてが盤内に留まる確率を求める。

## API

`knight_survival_probability(h,w,start,k)`。合法着地だけから等確率に選ぶ規則ではない。長い手数では浮動小数の丸め・アンダーフローがあり得る。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/KnightSurvivalProbability.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(knight_survival_probability(3,3,{0,0},2)==0.0625L);
}
~~~
{% endraw %}

## 正当性

各セルの「それまでに脱落せずここにいる」確率質量を8等分して盤内の遷移先にだけ加える。盤外分を捨てることが吸収を表す。最終分布の全和が求める確率となる。

## 計算量・制約

時間 $O(HW(K+1))$、領域 $O(HW)$。
