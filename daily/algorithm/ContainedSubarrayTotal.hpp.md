---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_55.cpp
    title: tests/sequence_transforms/range2_55.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ContainedSubarrayTotal.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContainedSubarrayTotal.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ContainedSubarrayTotal.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContainedSubarrayTotal.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ContainedSubarrayTotal.hpp.html\n\
    #pragma once\n#include <array>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass ContainedSubarrayTotal {\n  using U = std::uint64_t;\n  using I = std::int64_t;\n\
    \  std::vector<std::array<U, 3>> p;\n\npublic:\n  explicit ContainedSubarrayTotal(const\
    \ std::vector<int> &a) {\n    if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    U\
    \ n = a.size(), absmax = 0;\n    for (int x : a) {\n      U u = x < 0 ? U(-I(x))\
    \ : U(x);\n      if (u > absmax) {\n        absmax = u;\n      }\n    }\n    if\
    \ (absmax) {\n      U budget = U(std::numeric_limits<I>::max()) / absmax;\n  \
    \    std::array<U, 3> factors{n, n + 1, n + 2};\n      for (U div : {2U, 3U})\
    \ {\n        for (auto &x : factors) {\n          if (x % div == 0) {\n      \
    \      x /= div;\n            break;\n          }\n        }\n      }\n      for\
    \ (U x : factors) {\n        if (x && x > budget) {\n          throw std::length_error(\"\
    exact output may exceed int64\");\n        }\n        if (x) {\n          budget\
    \ /= x;\n        }\n      }\n    }\n    p.push_back({});\n    for (U i = 0; i\
    \ < n; ++i) {\n      auto z = p.back();\n      U w = U(I(a[i]));\n      z[0] +=\
    \ w;\n      z[1] += i * w;\n      z[2] += i * i * w;\n      p.push_back(z);\n\
    \    }\n  }\n  I total(int l, int r) const {\n    if (l < 0 || r < l || std::size_t(r)\
    \ >= p.size()) {\n      throw std::out_of_range(\"invalid range\");\n    }\n \
    \   U a = U(l), b = U(r);\n    std::array<U, 3> s;\n    for (int j = 0; j < 3;\
    \ ++j) {\n      s[j] = p[r][j] - p[l][j];\n    }\n    U x = (1 - a) * b * s[0]\
    \ + (b + a - 1) * s[1] - s[2];\n    return std::bit_cast<I>(x);\n  }\n};\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ContainedSubarrayTotal.hpp
  requiredBy:
  - tests/sequence_transforms/range2_55.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ContainedSubarrayTotal.hpp
layout: document
title: "\u6307\u5B9A\u533A\u9593\u306B\u542B\u307E\u308C\u308B\u5168\u3066\u306E\u9023\
  \u7D9A\u90E8\u5206\u5217\u306E\u548C\u3092\u5408\u8A08\u3059\u308B"
---

静的な整数列と添字の半開区間が与えられる。指定区間に丸ごと含まれる各非空連続部分列の要素和をすべて足す。

## API

`eez::daily::ContainedSubarrayTotal(a)`

total(l,r) は区間内の総和を int64 で返す。空区間では0。 全出力が符号付き64ビットに収まる十分条件 $\max|a_i|\binom{N+2}{3}\le 2^{63}-1$ を検査。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$ 時間・空間、各照会 $O(1)$ 時間。

## 使用例

~~~cpp
#include "daily/algorithm/ContainedSubarrayTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ContainedSubarrayTotal t({2,-1,3}); assert(t.total(0,3)==11 && t.total(1,1)==0);
}
~~~

## 成立する理由

位置 i は (i−l+1)(r−i) 回数えられる。この係数を i の二次式に展開し、重み 1, i, i² の三つの接頭和で計算する。中間値は符号なし64ビットの剰余で扱い、最終値は保証された符号付き値に戻す。

**関連問題：** [ABC423E](https://atcoder.jp/contests/abc423/tasks/abc423_e)
