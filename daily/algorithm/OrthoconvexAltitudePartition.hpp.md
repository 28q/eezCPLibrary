---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_25.cpp
    title: tests/sequence_grid2_25.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_25_samples.cpp
    title: tests/sequence_grid2_25_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrthoconvexAltitudePartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrthoconvexAltitudePartition.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrthoconvexAltitudePartition.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OrthoconvexAltitudePartition.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrthoconvexAltitudePartition.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::int64_t> orthoconvex_altitude_partition(const Matrix\
    \ &a) {\n  auto [h, w] = detail::shape(a);\n  if (h * w < 2) {\n    return std::nullopt;\n\
    \  }\n  using I = std::int64_t;\n  I mn = a[0][0], mx = mn;\n  for (auto &row\
    \ : a) {\n    for (int x : row) {\n      mn = std::min(mn, I(x));\n      mx =\
    \ std::max(mx, I(x));\n    }\n  }\n  auto ok = [&](I t) {\n    if (mx - mn <=\
    \ t) {\n      return true;\n    }\n    for (int f = 0; f < 4; ++f) {\n      int\
    \ bound = w;\n      bool good = true;\n      for (int i = 0; i < h && good; ++i)\
    \ {\n        int r = (f & 1) ? h - 1 - i : i;\n        for (int j = 0; j < w;\
    \ ++j) {\n          I x = a[r][(f & 2) ? w - 1 - j : j];\n          if (x > mn\
    \ + t) {\n            bound = std::min(bound, j);\n          }\n          if (j\
    \ >= bound && x < mx - t) {\n            good = false;\n            break;\n \
    \         }\n        }\n      }\n      if (good) {\n        return true;\n   \
    \   }\n    }\n    return false;\n  };\n  I l = -1, r = mx - mn;\n  while (r -\
    \ l > 1) {\n    I m = l + (r - l) / 2;\n    if (ok(m)) {\n      r = m;\n    }\
    \ else {\n      l = m;\n    }\n  }\n  return r;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrthoconvexAltitudePartition.hpp
  requiredBy:
  - tests/sequence_grid2_25_samples.cpp
  - tests/sequence_grid2_25.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrthoconvexAltitudePartition.hpp
layout: document
title: "\u884C\u3068\u5217\u3067\u9023\u7D9A\u306A\u4E8C\u5730\u57DF\u306B\u5206\u3051\
  \u3066\u6700\u5927\u6A19\u9AD8\u5DEE\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

標高盤を空でない二つの四連結地域に分ける。各行・列でも各地域が連続する。各地域内の標高差のうち大きい方を最小化する。

## API

`orthoconvex_altitude_partition(heights)`。高度はint32、答えはint64。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrthoconvexAltitudePartition.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(orthoconvex_altitude_partition({{2,1,9},{1,8,8}})==1);
}
~~~
{% endraw %}

## 正当性

両地域が行・列の全てで連続で四連結なら、境界は盤の端と端を結ぶ単調な階段となる。境界が同じ行間・列間を逆方向にまたぐといずれかの地域が行または列で分断される。盤の上下左右を反転した四通りで、低い地域が左上に閉じる場合を試せばよい。許容幅 T が全体幅未満なら最大値と最小値は別地域。各行で低い領域に入れられる最大の接頭部分を求めて上の行の幅以下に切り詰め、外側の全セルが高い地域の下限以上かを検査する。

## 計算量・制約

$S=HW$、標高幅 $V$ として時間 $O(S\log(V+2))$、追加空間 $O(1)$。
