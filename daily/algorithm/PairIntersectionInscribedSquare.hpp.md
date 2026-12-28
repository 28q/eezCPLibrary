---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_41.cpp
    title: tests/sequence_grid2_41.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_41_samples.cpp
    title: tests/sequence_grid2_41_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PairIntersectionInscribedSquare.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairIntersectionInscribedSquare.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PairIntersectionInscribedSquare.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PairIntersectionInscribedSquare.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairIntersectionInscribedSquare.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct SquareHost {\n  int x0, y0, x1, y1;\n};\nstruct HostSquareWitness\
    \ {\n  std::int64_t side;\n  int x, y;\n  std::size_t first, second;\n};\ninline\
    \ std::optional<HostSquareWitness>\npair_intersection_inscribed_square(const std::vector<SquareHost>\
    \ &a) {\n  std::optional<HostSquareWitness> z;\n  for (std::size_t i = 0; i <\
    \ a.size(); ++i) {\n    auto p = a[i];\n    if (p.x0 > p.x1 || p.y0 > p.y1) {\n\
    \      throw std::invalid_argument(\"bounds\");\n    }\n    for (std::size_t j\
    \ = 0; j < i; ++j) {\n      auto q = a[j];\n      int x = std::max(p.x0, q.x0),\
    \ y = std::max(p.y0, q.y0);\n      auto side =\n          std::min(std::int64_t(std::min(p.x1,\
    \ q.x1)) - x, std::int64_t(std::min(p.y1, q.y1)) - y);\n      if (side > 0 &&\
    \ (!z || side > z->side)) {\n        z = HostSquareWitness{side, x, y, j, i};\n\
    \      }\n    }\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PairIntersectionInscribedSquare.hpp
  requiredBy:
  - tests/sequence_grid2_41.cpp
  - tests/sequence_grid2_41_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PairIntersectionInscribedSquare.hpp
layout: document
title: "\u4E8C\u3064\u4EE5\u4E0A\u306E\u6307\u5B9A\u9577\u65B9\u5F62\u306B\u542B\u307E\
  \u308C\u308B\u6700\u5927\u306E\u6B63\u65B9\u5F62\u3092\u69CB\u6210\u3059\u308B"
---

平面上の軸平行な長方形を与える。少なくとも二枚の長方形の両方に入る軸平行な正方形で、正の辺長が最大のものを求める。

## API

`pair_intersection_inscribed_square(rects)`。各入力は(x0,y0,x1,y1)。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PairIntersectionInscribedSquare.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<SquareHost>a{{0,0,5,4},{2,1,7,5}}; auto z=pair_intersection_inscribed_square(a); assert(z && z->side==3);
}
~~~
{% endraw %}

## 正当性

任意の正方形は少なくとも一対の共通部分にある。二枚の共通部分は長方形なので、その幅と高さの小さい方が最大辺長であり、左下を揃えれば達成可能。

## 計算量・制約

$N$ 枚に対して時間 $O(N^2)$、追加空間 $O(1)$。32bit座標の差は64bitで計算。
