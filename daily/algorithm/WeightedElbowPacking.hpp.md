---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_18.cpp
    title: tests/sequence_grid2_18.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_18_samples.cpp
    title: tests/sequence_grid2_18_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedElbowPacking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedElbowPacking.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/WeightedElbowPacking.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedElbowPacking.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedElbowPacking.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t weighted_elbow_packing(const Matrix &a) {\n  auto [h,\
    \ w] = detail::shape(a);\n  int n = h * w;\n  if (n > 25) {\n    throw std::length_error(\"\
    25 cells\");\n  }\n  using U = std::uint32_t;\n  using L = std::int64_t;\n  struct\
    \ Piece {\n    U bits;\n    L score;\n  };\n  std::vector<std::vector<Piece>>\
    \ shapes(n);\n  for (int i = 0; i < n; ++i) {\n    for (int k = 0; k < 4; ++k)\
    \ {\n      int z = (k + 1) % 4, r = i / w, c = i % w, x = r + detail::dr[k], y\
    \ = c + detail::dc[k],\n          p = r + detail::dr[z], q = c + detail::dc[z];\n\
    \      if (x >= 0 && x < h && y >= 0 && y < w && p >= 0 && p < h && q >= 0 &&\
    \ q < w) {\n        shapes[i].push_back({(U(1) << i) | (U(1) << (x * w + y)) |\
    \ (U(1) << (p * w + q)),\n                             2 * L(a[r][c]) + a[x][y]\
    \ + a[p][q]});\n      }\n    }\n  }\n  auto search = [&](auto &&self, int i, U\
    \ used) -> L {\n    if (i == n) {\n      return 0;\n    }\n    L best = self(self,\
    \ i + 1, used);\n    for (auto s : shapes[i]) {\n      if (!(s.bits & used) &&\
    \ s.score > 0) {\n        best = std::max(best, s.score + self(self, i + 1, used\
    \ | s.bits));\n      }\n    }\n    return best;\n  };\n  return search(search,\
    \ 0, 0);\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WeightedElbowPacking.hpp
  requiredBy:
  - tests/sequence_grid2_18_samples.cpp
  - tests/sequence_grid2_18.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WeightedElbowPacking.hpp
layout: document
title: "\u4E2D\u5FC3\u3092\u4E8C\u91CD\u306B\u8A55\u4FA1\u3059\u308BL\u5B57\u90E8\u54C1\
  \u3092\u8A70\u3081\u308B"
---

重み付きの小盤に、中心と直交する二つの隣マスを覆うL字部品を重なりなく配置する。各中心の重みを二重に、両腕の重みを一重に数えた合計の最大値を求める。

## API

`weighted_elbow_packing(weights)`。25マス以下。符号付き int32。部品の向きは四通り。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WeightedElbowPacking.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(weighted_elbow_packing({{1,2},{3,4}})==13);
}
~~~
{% endraw %}

## 正当性

各マスを中心として使わない場合と、隣の二マスが空いている各向きを分けて列挙する。一つの部品には中心が一意なので、全ての配置がこれらの分岐に現れる。

## 計算量・制約

$S=HW\le25$ として時間 $O(5^S)$、空間 $O(S)$。実際には占有マスの重複で枝が減る。
