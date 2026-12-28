---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_42.cpp
    title: tests/sequence_grid2_42.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_42_samples.cpp
    title: tests/sequence_grid2_42_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OccludedGuardSight.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OccludedGuardSight.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OccludedGuardSight.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OccludedGuardSight.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OccludedGuardSight.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct GuardSight {\n  int blind;\n  Matrix directions;\n};\ninline GuardSight\
    \ occluded_guard_sight(const Bits &g) {\n  auto [h, w] = detail::shape(g);\n \
    \ GuardSight z{0, Matrix(h, std::vector<int>(w))};\n  auto sweep = [&](int r,\
    \ int c, int d) {\n    bool guard = false;\n    while (r >= 0 && r < h && c >=\
    \ 0 && c < w) {\n      char x = g[r][c];\n      if (x == 'G') {\n        guard\
    \ = true;\n      } else if (x == '#') {\n        guard = false;\n      } else\
    \ if (x != '.') {\n        throw std::invalid_argument(\"cell\");\n      } else\
    \ if (guard) {\n        z.directions[r][c] |= 1 << d;\n      }\n      r += detail::dr[d];\n\
    \      c += detail::dc[d];\n    }\n  };\n  for (int r = 0; r < h; ++r) {\n   \
    \ sweep(r, 0, 1);\n    sweep(r, w - 1, 3);\n  }\n  for (int c = 0; c < w; ++c)\
    \ {\n    sweep(0, c, 2);\n    sweep(h - 1, c, 0);\n  }\n  for (int i = 0; i <\
    \ h; ++i) {\n    for (int j = 0; j < w; ++j) {\n      z.blind += g[i][j] == '.'\
    \ && !z.directions[i][j];\n    }\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OccludedGuardSight.hpp
  requiredBy:
  - tests/sequence_grid2_42_samples.cpp
  - tests/sequence_grid2_42.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OccludedGuardSight.hpp
layout: document
title: "\u906E\u853D\u7269\u30FB\u4ED6\u306E\u756A\u4EBA\u3067\u6B62\u307E\u308B\u56DB\
  \u65B9\u306E\u8996\u7DDA\u304B\u3089\u6B7B\u89D2\u3092\u6C42\u3081\u308B"
---

空きセル、壁、番人を配置した格子を与える。各番人は上下左右を見渡すが、壁か別の番人で停止する。どの方向からも見えない空きセルを数え、各セルの被視方向も返す。

## API

`occluded_guard_sight(grid)`。.は空、#は壁、Gは番人。方向ビットは視線の進行方向を北東南西0..3で表す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OccludedGuardSight.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("G.#."); auto z=occluded_guard_sight(b); assert(z.blind==1 && z.directions[0][1]==2);
}
~~~
{% endraw %}

## 正当性

各行・列を正順と逆順で走査し、直近の遮蔽物が番人であれば、次の空セルはその方向から見られる。壁はフラグを消し、番人はフラグを立てる。

## 計算量・制約

時間・空間 $O(HW)$。
