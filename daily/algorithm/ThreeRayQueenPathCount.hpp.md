---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_20.cpp
    title: tests/sequence_grid2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_20_samples.cpp
    title: tests/sequence_grid2_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeRayQueenPathCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeRayQueenPathCount.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ThreeRayQueenPathCount.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeRayQueenPathCount.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeRayQueenPathCount.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::uint32_t three_ray_queen_path_count(const Bits &a, std::uint32_t\
    \ mod) {\n  auto [h, w] = detail::bits(a);\n  if (!mod) {\n    throw std::invalid_argument(\"\
    modulus\");\n  }\n  using U = std::uint32_t;\n  using L = std::uint64_t;\n  std::vector<U>\
    \ col(w), diag(w);\n  U ways = 0;\n  for (int r = 0; r < h; ++r) {\n    U row\
    \ = 0, prev = 0;\n    for (int c = 0; c < w; ++c) {\n      U next = diag[c];\n\
    \      if (a[r][c] == '1') {\n        ways = row = col[c] = diag[c] = 0;\n   \
    \   } else {\n        ways = !r && !c ? 1 % mod : (L(row) + col[c] + prev) % mod;\n\
    \        row = (L(row) + ways) % mod;\n        col[c] = (L(col[c]) + ways) % mod;\n\
    \        diag[c] = (L(prev) + ways) % mod;\n      }\n      prev = next;\n    }\n\
    \  }\n  return ways;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeRayQueenPathCount.hpp
  requiredBy:
  - tests/sequence_grid2_20.cpp
  - tests/sequence_grid2_20_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeRayQueenPathCount.hpp
layout: document
title: "\u58C1\u306B\u906E\u3089\u308C\u308B\u4E09\u65B9\u5411\u306E\u9577\u3044\u79FB\
  \u52D5\u3067\u53F3\u4E0B\u306B\u7740\u304F\u7D4C\u8DEF\u3092\u6570\u3048\u308B"
---

格子上で右・下・右下へ、壁を通らず好きな正の距離だけ伸びる操作を1手とする。左上から右下へ行く手順数を求める。

## API

`three_ray_queen_path_count(wall,mod)`。壁は1、床は0。開始または終点に壁があれば0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeRayQueenPathCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(three_ray_queen_path_count({"00","00"},97)==3);
}
~~~
{% endraw %}

## 正当性

同じ行・列・斜線上で最後の壁以降の経路数の累積を保つと、直前にいた位置からの寄与を三つの和として得る。壁で三方向の累積を切る。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(W)$。
