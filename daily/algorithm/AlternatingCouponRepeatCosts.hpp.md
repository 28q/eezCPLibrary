---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_52.cpp
    title: tests/sequence_transforms/range2_52.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingCouponRepeatCosts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingCouponRepeatCosts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AlternatingCouponRepeatCosts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingCouponRepeatCosts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingCouponRepeatCosts.hpp.html\n\
    #pragma once\n#include \"../math/ModInt.hpp\"\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct CouponRepeatCosts {\n  int current, other;\n};\ninline std::vector<CouponRepeatCosts>\
    \ alternating_coupon_repeat_costs(int n) {\n  constexpr int mod = 998244353;\n\
    \  using M = ModInt<mod>;\n  if (n < 1) {\n    throw std::invalid_argument(\"\
    positive type count required\");\n  }\n  if (n > (mod - 1) / 2) {\n    throw std::length_error(\"\
    state count too large\");\n  }\n  std::vector<CouponRepeatCosts> ans(n + 1);\n\
    \  M nextA = 0, nextB = 0, scale = M(n).inv();\n  for (int i = n - 1; i >= 0;\
    \ --i) {\n    M p = M(i) * scale, q = M(1) - p;\n    M current = (p + p * q *\
    \ nextA + q * nextB) / (M(1) - p * p);\n    M other = p * current + q * nextA;\n\
    \    ans[i] = {int(current.value()), int(other.value())};\n    nextA = current;\n\
    \    nextB = other;\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: daily/algorithm/AlternatingCouponRepeatCosts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_52.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingCouponRepeatCosts.hpp
layout: document
title: "\u5168 N \u8A18\u53F7\u304C\u51FA\u308B\u307E\u3067\u306E\u5FA9\u5143\u62BD\
  \u51FA\u306E\u91CD\u8907\u56DE\u6570\u306E\u671F\u5F85\u5024\uFF08\u624B\u756A\u5225\
  \uFF09"
---

N 種類の記号を二人が交互に一様復元抽出し、全種が出た時点で終了する。既出記号を抽出した回数の期待値を手番別・既出種類数別に求める。

## API

`eez::daily::alternating_coupon_repeat_costs(n)`

出力 [i] の current と other は i 種既出のとき手番側と相手側の期待回数（法 998244353）。 $1\le N\le499122176$。

**計算量：** 法を $p$ として $O(N\log p)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingCouponRepeatCosts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=alternating_coupon_repeat_costs(1); assert(q[0].current==0 && q[0].other==0);
}
~~~

## 成立する理由

重複確率を s=i/N とする。重複すれば手番側だけ1回加算し、新種なら既出数が増える。どちらも手番は交代するので、同一iの2状態の一次方程式を解き i=N から戻せる。

**関連問題：** [ARC174C](https://atcoder.jp/contests/arc174/tasks/arc174_c)
