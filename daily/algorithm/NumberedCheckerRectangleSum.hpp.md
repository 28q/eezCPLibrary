---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_21.cpp
    title: tests/sequence_grid2_21.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_21_samples.cpp
    title: tests/sequence_grid2_21_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NumberedCheckerRectangleSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NumberedCheckerRectangleSum.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NumberedCheckerRectangleSum.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/NumberedCheckerRectangleSum.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NumberedCheckerRectangleSum.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::uint32_t numbered_checker_rectangle_sum(std::uint64_t width,\
    \ std::uint64_t top,\n                                                    std::uint64_t\
    \ left, std::uint64_t bottom,\n                                              \
    \      std::uint64_t right, std::uint32_t mod) {\n  if (!mod || top > bottom ||\
    \ left > right || right > width) {\n    throw std::invalid_argument(\"query\"\
    );\n  }\n  using U = std::uint64_t;\n  auto stats = [&](U l, U r, U parity) ->\
    \ std::pair<U, U> {\n    if (l == r) {\n      return {0, 0};\n    }\n    U first\
    \ = l + ((l & 1) != parity);\n    if (first >= r) {\n      return {0, 0};\n  \
    \  }\n    U diff = r - first, n = diff / 2 + (diff % 2), z = n % mod;\n    return\
    \ {z, z * ((first % mod + (n - 1) % mod) % mod) % mod};\n  };\n  U result = 0;\n\
    \  for (U p = 0; p < 2; ++p) {\n    auto [n, rs] = stats(top, bottom, p);\n  \
    \  auto [m, cs] = stats(left, right, p);\n    U x = (rs * (width % mod) % mod)\
    \ * m % mod;\n    U y = n * ((cs + m) % mod) % mod;\n    result = (result + x\
    \ + y) % mod;\n  }\n  return result;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NumberedCheckerRectangleSum.hpp
  requiredBy:
  - tests/sequence_grid2_21.cpp
  - tests/sequence_grid2_21_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NumberedCheckerRectangleSum.hpp
layout: document
title: "\u884C\u512A\u5148\u306E\u756A\u53F7\u76E4\u304B\u3089\u5E02\u677E\u6A21\u69D8\
  \u306B\u6B8B\u308B\u5024\u306E\u77E9\u5F62\u548C\u3092\u5F97\u308B"
---

幅 W でセル番号を行優先に1から振った巨大な盤で、座標和が偶数の値だけを残す。指定された長方形の値の和を求める。

## API

`numbered_checker_rectangle_sum(width,top,left,bottom,right,mod)`。座標は非負の uint64、右端は幅以下。盤面を実体化しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NumberedCheckerRectangleSum.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(numbered_checker_rectangle_sum(3,0,0,2,3,100)==9);
}
~~~
{% endraw %}

## 正当性

残るのは偶数行×偶数列と奇数行×奇数列。各軸の同じ偶奇の添字は2刻みで、先頭 f、個数 n の添字総和は n(f+n−1)。番号は行と列のアフィン関数なので二つの直積の総和を分解して足す。

## 計算量・制約

時間・空間とも $O(1)$。法は32ビットの正整数。
