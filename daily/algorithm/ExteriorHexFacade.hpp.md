---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_23.cpp
    title: tests/sequence_grid2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_23_samples.cpp
    title: tests/sequence_grid2_23_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExteriorHexFacade.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExteriorHexFacade.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ExteriorHexFacade.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ExteriorHexFacade.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExteriorHexFacade.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t exterior_hex_facade(const Bits &a) {\n  auto [h, w] =\
    \ detail::bits(a);\n  if (!h || !w) {\n    return 0;\n  }\n  if ((std::int64_t(h)\
    \ + 2) * (std::int64_t(w) + 2) >= std::numeric_limits<int>::max()) {\n    throw\
    \ std::length_error(\"padded board\");\n  }\n  int H = h + 2, W = w + 2;\n  std::vector<unsigned\
    \ char> seen(H * W);\n  std::vector<int> q{0};\n  seen[0] = 1;\n  std::int64_t\
    \ ans = 0;\n  for (std::size_t i = 0; i < q.size(); ++i) {\n    int r = q[i] /\
    \ W, c = q[i] % W, offset = r % 2 ? 1 : -1;\n    for (auto [y, x] :\n        \
    \ {std::pair{r, c - 1}, std::pair{r, c + 1}, std::pair{r - 1, c}, std::pair{r\
    \ + 1, c},\n          std::pair{r - 1, c + offset}, std::pair{r + 1, c + offset}})\
    \ {\n      if (y < 0 || y >= H || x < 0 || x >= W) {\n        continue;\n    \
    \  }\n      if (y >= 1 && y <= h && x >= 1 && x <= w && a[y - 1][x - 1] == '1')\
    \ {\n        ++ans;\n        continue;\n      }\n      int j = y * W + x;\n  \
    \    if (!seen[j]) {\n        seen[j] = 1;\n        q.push_back(j);\n      }\n\
    \    }\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExteriorHexFacade.hpp
  requiredBy:
  - tests/sequence_grid2_23_samples.cpp
  - tests/sequence_grid2_23.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExteriorHexFacade.hpp
layout: document
title: "\u516D\u89D2\u5F62\u306E\u5EFA\u7269\u3067\u5916\u304B\u3089\u98FE\u308C\u308B\
  \u58C1\u306E\u9577\u3055\u3092\u6570\u3048\u308B"
---

六角格子上の建物の並びに対し、外から空地だけを通って到達できる壁の辺数を求める。建物に囲まれた中庭の壁は含めない。

## API

`exterior_hex_facade(building)`。1が建物。0始まりの偶数行は右にずれており、斜め隣は上下行の同列と一つ右の列。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExteriorHexFacade.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(exterior_hex_facade({"11"})==10);
}
~~~
{% endraw %}

## 正当性

一周の外余白を付けて空地だけを六近傍探索する。探索が建物の隣面を見るたびに1を加える。中庭には到達しないため、その壁は自動的に除かれる。

## 計算量・制約

時間・空間 $O((H+2)(W+2))$。正の縦横なら $O(HW)$。
