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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/QuarterTurnPolylineKey.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuarterTurnPolylineKey.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/QuarterTurnPolylineKey.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/QuarterTurnPolylineKey.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuarterTurnPolylineKey.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nusing PolylineDifference = std::pair<std::int64_t, std::int64_t>;\ninline\
    \ std::vector<PolylineDifference> quarter_turn_polyline_key(const std::vector<Cell>\
    \ &p) {\n  if (p.empty()) {\n    throw std::invalid_argument(\"vertices\");\n\
    \  }\n  std::vector<PolylineDifference> d;\n  for (std::size_t i = 1; i < p.size();\
    \ ++i) {\n    d.emplace_back(std::int64_t(p[i].r) - p[i - 1].r, std::int64_t(p[i].c)\
    \ - p[i - 1].c);\n  }\n  auto best = d;\n  for (int k = 0; k < 2; ++k) {\n   \
    \ for (int t = 0; t < 4; ++t) {\n      best = std::min(best, d);\n      for (auto\
    \ &v : d) {\n        v = {-v.second, v.first};\n      }\n    }\n    std::reverse(d.begin(),\
    \ d.end());\n    for (auto &v : d) {\n      v = {-v.first, -v.second};\n    }\n\
    \  }\n  return best;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/QuarterTurnPolylineKey.hpp
  requiredBy:
  - tests/sequence_grid2_46.cpp
  - tests/sequence_grid2_46_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/QuarterTurnPolylineKey.hpp
layout: document
title: "\u4E26\u9032\u30FB\u76F4\u89D2\u56DE\u8EE2\u30FB\u9006\u9806\u3067\u4E00\u81F4\
  \u3059\u308B\u6298\u308C\u7DDA\u3092\u5206\u985E\u3059\u308B"
---

格子点列の形を平行移動・90度単位回転・逆順で同一視する。鏡映や拡縮は許さず、同形判定に使えるキーを返す。

## API

`quarter_turn_polyline_key(points)`。非空の順序付き点列。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/QuarterTurnPolylineKey.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=quarter_turn_polyline_key({{0,0},{1,0}});assert(p==quarter_turn_polyline_key({{7,4},{7,3}}));
}
~~~
{% endraw %}

## 正当性

並進は隣接差分で消える。4回転と2走査順をすべて適用した差分列の辞書順最小を取ると許容変換の軌道が一致するときに限り同じキーになる。

## 計算量・制約

時間・空間 $O(N)$。
