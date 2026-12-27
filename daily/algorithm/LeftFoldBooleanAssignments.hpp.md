---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_38.cpp
    title: tests/sequence_transforms/range2_38.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LeftFoldBooleanAssignments.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftFoldBooleanAssignments.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LeftFoldBooleanAssignments.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftFoldBooleanAssignments.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeftFoldBooleanAssignments.hpp.html\n\
    #pragma once\n#include <array>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nenum class BooleanFoldOp\
    \ { And, Or };\ninline std::array<std::uint64_t, 2>\nleft_fold_boolean_assignments(const\
    \ std::vector<BooleanFoldOp> &ops) {\n  if (ops.size() > 62) {\n    throw std::length_error(\"\
    exact count requires <=62 operators\");\n  }\n  std::uint64_t f = 1, t = 1;\n\
    \  for (auto x : ops) {\n    switch (x) {\n    case BooleanFoldOp::And:\n    \
    \  f = 2 * f + t;\n      break;\n    case BooleanFoldOp::Or:\n      t = f + 2\
    \ * t;\n      break;\n    default:\n      throw std::invalid_argument(\"unknown\
    \ operator\");\n    }\n  }\n  return {f, t};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LeftFoldBooleanAssignments.hpp
  requiredBy:
  - tests/sequence_transforms/range2_38.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LeftFoldBooleanAssignments.hpp
layout: document
title: "\u5DE6\u304B\u3089 AND\u30FBOR \u3092\u7573\u307F\u8FBC\u3093\u3060\u771F\u507D\
  \u5024\u306E\u4EE3\u5165\u6570\u3092\u6C42\u3081\u308B"
---

独立な真偽変数を、指定された AND / OR の順で左から結合する。結果が真または偽になる代入数をそれぞれ求める。

## API

`eez::daily::left_fold_boolean_assignments(ops)`

{偽,真} の正確な代入数を 64 bit で返す。 演算子は列挙値 BooleanFoldOp::And / Or。演算子が 62 個以下なら両端を含む全ケースが表現可能。空の演算子列には変数が一つある。

**計算量：** $O(N)$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/LeftFoldBooleanAssignments.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using B=BooleanFoldOp; auto q=left_fold_boolean_assignments({B::And,B::Or}); assert(q[0]==3 && q[1]==5);
}
~~~

## 成立する理由

左までの真偽状態に対し、次の変数の 0 と 1 をそれぞれ割り振る。AND は右が 1 のときだけ真を引き継ぎ、OR は右が 0 のときだけ偽を引き継ぐ。

**関連問題：** [ABC189D](https://atcoder.jp/contests/abc189/tasks/abc189_d)
