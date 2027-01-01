---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_39.cpp
    title: tests/sequence_grid2_39.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_39_samples.cpp
    title: tests/sequence_grid2_39_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SquareFullSideContactLimit.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareFullSideContactLimit.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SquareFullSideContactLimit.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SquareFullSideContactLimit.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareFullSideContactLimit.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct SquareFullSideContact {\n  std::int64_t pairs, width, full_rows, tail;\n\
    };\ninline SquareFullSideContact square_full_side_contact_limit(std::int64_t n)\
    \ {\n  if (n < 1 || n > 1000000000000000000LL) {\n    throw std::invalid_argument(\"\
    n\");\n  }\n  std::int64_t lo = 1, hi = 1000000000;\n  while (lo < hi) {\n   \
    \ auto m = (lo + hi) / 2;\n    if (m * m >= n) {\n      hi = m;\n    } else {\n\
    \      lo = m + 1;\n    }\n  }\n  auto w = lo, h = n / w + (n % w != 0);\n  return\
    \ {2 * n - w - h, w, n / w, n % w};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SquareFullSideContactLimit.hpp
  requiredBy:
  - tests/sequence_grid2_39_samples.cpp
  - tests/sequence_grid2_39.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SquareFullSideContactLimit.hpp
layout: document
title: "\u540C\u3058\u6B63\u65B9\u5F62\u3092\u91CD\u306D\u305A\u306B\u7F6E\u304F\u3068\
  \u304D\u8FBA\u5168\u4F53\u304C\u4E00\u81F4\u3059\u308B\u5BFE\u6570\u3092\u6700\u5927\
  \u5316\u3059\u308B"
---

同じ大きさの正方形N枚を平面に重ならず置く。角や辺の一部分だけでなく、一辺全体が一致する正方形対の最大個数と最適な配置寸法を求める。

## API

`square_full_side_contact_limit(n)`。左揃えで完全な行の後に端数行を置く。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SquareFullSideContactLimit.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto x=square_full_side_contact_limit(7); assert(x.pairs==8 && x.width*x.full_rows+x.tail==7);
}
~~~
{% endraw %}

## 正当性

全辺接触で連結な各成分は一つの正方格子に乗る。別成分は回転・移動して境界の一辺を付けられるので最適解を連結にできる。H行W列にまたがる配置の露出辺は少なくとも2(H+W)。HW≥Nを満たす最小のH+Wは幅を⌈√N⌉としたコンパクトな配置で達成される。

## 計算量・制約

$1\le N\le10^{18}$。整数二分探索で時間 $O(\log N)$、空間 $O(1)$。
