---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_27.cpp
    title: tests/sequence_grid2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_27_samples.cpp
    title: tests/sequence_grid2_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OverlayIslandContainment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OverlayIslandContainment.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OverlayIslandContainment.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OverlayIslandContainment.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OverlayIslandContainment.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct OverlayIsland {\n  Cell seed;\n  int cells, overlap;\n};\ninline std::vector<OverlayIsland>\
    \ overlay_island_containment(const Bits &base, const Bits &mask) {\n  auto [h,\
    \ w] = detail::bits(base);\n  if (detail::bits(mask) != detail::Shape{h, w}) {\n\
    \    throw std::invalid_argument(\"shape mismatch\");\n  }\n  std::vector<char>\
    \ seen(h * w);\n  std::vector<OverlayIsland> out;\n  std::vector<int> q;\n  for\
    \ (int s = 0; s < h * w; ++s) {\n    if (!seen[s] && mask[s / w][s % w] == '1')\
    \ {\n      q.assign(1, s);\n      seen[s] = 1;\n      int inside = 0;\n      for\
    \ (std::size_t i = 0; i < q.size(); ++i) {\n        int t = q[i];\n        inside\
    \ += base[t / w][t % w] == '1';\n        for (int d = 0; d < 4; ++d) {\n     \
    \     int r = t / w + detail::dr[d], c = t % w + detail::dc[d];\n          if\
    \ (r >= 0 && r < h && c >= 0 && c < w && !seen[r * w + c] && mask[r][c] == '1')\
    \ {\n            seen[r * w + c] = 1;\n            q.push_back(r * w + c);\n \
    \         }\n        }\n      }\n      out.push_back({{s / w, s % w}, int(q.size()),\
    \ inside});\n    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OverlayIslandContainment.hpp
  requiredBy:
  - tests/sequence_grid2_27.cpp
  - tests/sequence_grid2_27_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OverlayIslandContainment.hpp
layout: document
title: "\u4E8C\u679A\u306E\u5730\u56F3\u3067\u9678\u5730\u6210\u5206\u304C\u4E38\u3054\
  \u3068\u8F09\u3063\u3066\u3044\u308B\u304B\u3092\u8ABF\u3079\u308B"
---

同じ形の二値地図を重ねる。二枚目の各四連結な島について、一枚目の一つの島に完全に含まれるかと、対応する陸地の個数を求める。

## API

`overlay_island_containment(base,overlay)`。配列は代表セルの行優先順。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OverlayIslandContainment.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=overlay_island_containment({"110","000"},{"111","000"}); assert(v.size()==1 && v[0].cells==3 && v[0].overlap==2);
}
~~~
{% endraw %}

## 正当性

二枚目の各島は四近傍でつながっているため、全てのマスが一枚目でも陸地ならそのまま一枚目の一連結成分に属する。成分探索中に重なりを数えれば十分。

## 計算量・制約

時間・空間 $O(HW)$。
