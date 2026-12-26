---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_13.cpp
    title: tests/sequence_grid2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_13_samples.cpp
    title: tests/sequence_grid2_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ClearDiamondCenters.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClearDiamondCenters.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ClearDiamondCenters.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ClearDiamondCenters.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClearDiamondCenters.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<Cell> clear_diamond_centers(const Bits &allowed, int radius)\
    \ {\n  auto [h, w] = detail::bits(allowed);\n  if (radius < 0) {\n    throw std::invalid_argument(\"\
    radius\");\n  }\n  std::vector<int> dist(h * w);\n  for (int r = 0; r < h; ++r)\
    \ {\n    for (int c = 0; c < w; ++c) {\n      int id = r * w + c;\n      dist[id]\
    \ = allowed[r][c] == '1' ? std::min({r + 1, c + 1, h - r, w - c}) : 0;\n     \
    \ if (r) {\n        dist[id] = std::min(dist[id], dist[id - w] + 1);\n      }\n\
    \      if (c) {\n        dist[id] = std::min(dist[id], dist[id - 1] + 1);\n  \
    \    }\n    }\n  }\n  for (int r = h - 1; r >= 0; --r) {\n    for (int c = w -\
    \ 1; c >= 0; --c) {\n      int id = r * w + c;\n      if (r + 1 < h) {\n     \
    \   dist[id] = std::min(dist[id], dist[id + w] + 1);\n      }\n      if (c + 1\
    \ < w) {\n        dist[id] = std::min(dist[id], dist[id + 1] + 1);\n      }\n\
    \    }\n  }\n  std::vector<Cell> ans;\n  for (int i = 0; i < h * w; ++i) {\n \
    \   if (dist[i] > radius) {\n      ans.push_back({i / w, i % w});\n    }\n  }\n\
    \  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ClearDiamondCenters.hpp
  requiredBy:
  - tests/sequence_grid2_13_samples.cpp
  - tests/sequence_grid2_13.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ClearDiamondCenters.hpp
layout: document
title: "\u969C\u5BB3\u3092\u542B\u307E\u305A\u76E4\u306B\u53CE\u307E\u308B\u83F1\u5F62\
  \u306E\u4E2D\u5FC3\u3092\u6570\u3048\u308B"
---

二値盤の許可セルに、マンハッタン距離が R 以下の全セルが許可される菱形を置く。盤外にはみ出さない中心をすべて求める。

## API

`clear_diamond_centers(allowed,radius)`。1=許可、0=障害。半径0なら許可セルがすべて該当。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ClearDiamondCenters.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((clear_diamond_centers({"010","111","010"},1)==std::vector<Cell>{{1,1}}));
}
~~~
{% endraw %}

## 正当性

全障害と盤外を距離0の源とみなす。境界の許可セルは距離1で初期化し、マンハッタン距離変換を前方・後方の2走査で完了する。中心から禁止領域までの距離が R より大きいことが必要十分。

## 計算量・制約

時間・領域 $O(HW)$。
