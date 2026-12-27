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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedColorRookCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedColorRookCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SeparatedColorRookCounts.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedColorRookCounts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedColorRookCounts.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline int separated_color_rook_counts(int h, int w, int black, int white)\
    \ {\n  if (h < 0 || h > 50 || w < 0 || w > 50 || black < 0 || white < 0) {\n \
    \   throw std::invalid_argument(\"dimensions\");\n  }\n  if (black > h * w ||\
    \ white > h * w - black) {\n    return 0;\n  }\n  constexpr int P = 998244353;\n\
    \  using L = std::int64_t;\n  int n = std::max({h, w, h * w});\n  std::vector<L>\
    \ f(n + 1, 1), inv(n + 1, 1);\n  for (int i = 1; i <= n; ++i) {\n    f[i] = f[i\
    \ - 1] * i % P;\n  }\n  L x = f[n], v = 1;\n  for (int e = P - 2; e; e /= 2) {\n\
    \    if (e % 2) {\n      v = v * x % P;\n    }\n    x = x * x % P;\n  }\n  inv[n]\
    \ = v;\n  for (int i = n; i > 0; --i) {\n    inv[i - 1] = inv[i] * i % P;\n  }\n\
    \  auto choose = [&](int u, int k) -> L {\n    return k < 0 || k > u ? 0 : f[u]\
    \ * inv[k] % P * inv[u - k] % P;\n  };\n  L ans = 0;\n  for (int r = 0; r <= h;\
    \ ++r) {\n    for (int c = 0; c <= w; ++c) {\n      if (r * c < black) {\n   \
    \     continue;\n      }\n      L onto = 0;\n      for (int i = 0; i <= r; ++i)\
    \ {\n        for (int j = 0; j <= c; ++j) {\n          L z = choose(r, i) * choose(c,\
    \ j) % P * choose(i * j, black) % P;\n          if ((r - i + c - j) % 2) {\n \
    \           onto -= z;\n          } else {\n            onto += z;\n         \
    \ }\n        }\n      }\n      onto = (onto % P + P) % P;\n      L z = choose(h,\
    \ r) * choose(w, c) % P * onto % P * choose((h - r) * (w - c), white) % P;\n \
    \     ans = (ans + z) % P;\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SeparatedColorRookCounts.hpp
  requiredBy:
  - tests/sequence_grid2_20.cpp
  - tests/sequence_grid2_20_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SeparatedColorRookCounts.hpp
layout: document
title: "\u767D\u9ED2\u306E\u98DB\u8ECA\u304C\u4E92\u3044\u3092\u53D6\u308C\u306A\u3044\
  \u914D\u7F6E\u3092\u6570\u3048\u308B"
---

長方形盤に同色内で区別しない黒と白の飛車を指定数置く。異色同士が飛車の1手で取り合わない配置数を求める。

## API

`separated_color_rook_counts(h,w,black,white)`。各辺50以下。各色0個も可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SeparatedColorRookCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(separated_color_rook_counts(2,2,1,1)==4);
}
~~~
{% endraw %}

## 正当性

一つの行または列で両色が混在すれば、駒を順に見たとき隣り合う異色対が必ず攻撃し合う。黒の行列支持と白の行列支持を互いに素に選ぶ。固定支持の全ての行列を黒が使う配置を包除で数え、空き部分の任意のセルから白を選ぶ。

## 計算量・制約

$H,W\le50$。時間 $O(H^2W^2+HW)$、空間 $O(HW)$。法は固定。
