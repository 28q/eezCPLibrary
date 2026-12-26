---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_21.cpp
    title: tests/sequence_transforms/range2_21.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SignedStepMinimumSpan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedStepMinimumSpan.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SignedStepMinimumSpan.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedStepMinimumSpan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SignedStepMinimumSpan.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline int signed_step_minimum_span(const std::vector<int> &a) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  int dmax = 0;\n  for (int\
    \ d : a) {\n    if (d < 0) {\n      throw std::invalid_argument(\"negative step\"\
    );\n    }\n    dmax = std::max(dmax, d);\n  }\n  if (dmax > 200000) {\n    throw\
    \ std::length_error(\"step too large\");\n  }\n  int bound = 2 * dmax, inf = bound\
    \ + 1;\n  std::vector<int> dp(bound + 1, inf), next(dp);\n  dp[0] = 0;\n  for\
    \ (int d : a) {\n    std::fill(next.begin(), next.end(), inf);\n    for (int i\
    \ = 0; i <= bound; ++i) {\n      if (dp[i] != inf) {\n        if (i + d <= bound)\
    \ {\n          next[i + d] = std::min(next[i + d], std::max(dp[i], i + d));\n\
    \        }\n        int j = std::max(0, i - d);\n        next[j] = std::min(next[j],\
    \ dp[i] + std::max(0, d - i));\n      }\n    }\n    dp.swap(next);\n  }\n  return\
    \ *std::min_element(dp.begin(), dp.end());\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SignedStepMinimumSpan.hpp
  requiredBy:
  - tests/sequence_transforms/range2_21.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SignedStepMinimumSpan.hpp
layout: document
title: "\u9577\u3055\u901A\u308A\u306B\u5DE6\u53F3\u3078\u9032\u3093\u3067\u901A\u904E\
  \u7BC4\u56F2\u306E\u5E45\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

整数直線を零から出発し、順番の決まった各歩幅で左か右へ進む。経路全体の最大座標と最小座標の差を最小化する。

## API

`eez::daily::signed_step_minimum_span(a)`

最小の通過幅。歩幅零、空列も可。 各歩幅は非負、最大歩幅 $D\le2\cdot10^5$。大きい歩幅は length_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(ND)$ 時間、$O(D)$ 空間（全歩幅零のときは $O(N)$ 時間）。

## 使用例

~~~cpp
#include "daily/algorithm/SignedStepMinimumSpan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(signed_step_minimum_span({2,3,2})==3);
}
~~~

## 成立する理由

常に零の方向に進めば座標を $[-D,D]$ に保てる。そこで幅が $2D$ を超える状態は捨てる。左端から現在位置までの距離を固定すると幅が小さい状態が常に有利で、この距離だけを添字にして二方向を更新できる。

**関連問題：** [CF1579G](https://codeforces.com/contest/1579/problem/G)
