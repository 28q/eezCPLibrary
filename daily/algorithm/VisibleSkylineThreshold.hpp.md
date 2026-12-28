---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/RationalCompare.hpp
    title: "\u6709\u7406\u6570\u306E\u53B3\u5BC6\u6BD4\u8F03"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_54.cpp
    title: tests/sequence_transforms/range2_54.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/VisibleSkylineThreshold.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VisibleSkylineThreshold.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/VisibleSkylineThreshold.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VisibleSkylineThreshold.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/VisibleSkylineThreshold.hpp.html\n\
    #pragma once\n#include \"../math/RationalCompare.hpp\"\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct SkylineThreshold\
    \ {\n  std::int64_t numerator;\n  int denominator, front, back;\n};\ninline std::optional<SkylineThreshold>\n\
    visible_skyline_threshold(const std::vector<std::pair<int, int>> &buildings) {\n\
    \  if (buildings.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"too many buildings\");\n  }\n  std::optional<SkylineThreshold>\
    \ best;\n  for (int i = 0; i < int(buildings.size()); ++i) {\n    auto [x, h]\
    \ = buildings[i];\n    if (x <= 0 || h < 0 || (i && x <= buildings[i - 1].first))\
    \ {\n      throw std::invalid_argument(\n          \"positions must increase from\
    \ positive x and heights be nonnegative\");\n    }\n    if (!i) {\n      continue;\n\
    \    }\n    auto [u, v] = buildings[i - 1];\n    auto top = std::int64_t(x) *\
    \ v - std::int64_t(u) * h;\n    int den = x - u;\n    if (top >= 0 && (!best ||\
    \ rational_compare(top, den, best->numerator, best->denominator) > 0)) {\n   \
    \   best = SkylineThreshold{top, den, i - 1, i};\n    }\n  }\n  return best;\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/RationalCompare.hpp
  isVerificationFile: false
  path: daily/algorithm/VisibleSkylineThreshold.hpp
  requiredBy:
  - tests/sequence_transforms/range2_54.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/VisibleSkylineThreshold.hpp
layout: document
title: "\u5168\u3066\u306E\u5EFA\u7269\u3092\u898B\u901A\u305B\u306A\u3044\u89B3\u6E2C\
  \u9AD8\u3055\u306E\u4E0A\u9650\u3092\u6C42\u3081\u308B"
---

正の座標に並んだ垂直な建物について、原点上の高さ $h\ge0$ から全てを見通せない最大の高さと遮る隣接対を求める。

## API

`eez::daily::visible_skyline_threshold(buildings)`

該当する高さがなければ nullopt。あれば numerator/denominator と建物対 front, back。 座標は正の狭義昇順、各高さは非負 int。視線が途中の建物の上端に触れても不可。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 回の64ビット有理比較、$O(1)$ 補助空間。

## 使用例

~~~cpp
#include "daily/algorithm/VisibleSkylineThreshold.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=visible_skyline_threshold({ {1,3},{2,4} }); assert(q && q->numerator==2 && q->denominator==1);
}
~~~

## 成立する理由

全屋根への視線の傾きが手前から厳密に増加することが必要十分。各隣接対で傾きが等しい観測高さは二屋根を結ぶ直線の切片であり、その最大値で初めて全対の境界を越える。

**関連問題：** [ABC385F](https://atcoder.jp/contests/abc385/tasks/abc385_f)
