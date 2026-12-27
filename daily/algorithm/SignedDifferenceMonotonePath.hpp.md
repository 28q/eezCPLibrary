---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_19.cpp
    title: tests/sequence_grid2_19.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_19_samples.cpp
    title: tests/sequence_grid2_19_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SignedDifferenceMonotonePath.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedDifferenceMonotonePath.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SignedDifferenceMonotonePath.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedDifferenceMonotonePath.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedDifferenceMonotonePath.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline int signed_difference_monotone_path(const Matrix &a, const Matrix\
    \ &b) {\n  auto s = detail::shape(a);\n  auto [h, w] = s;\n  if (s != detail::shape(b)\
    \ || !h || !w) {\n    throw std::invalid_argument(\"shape\");\n  }\n  using L\
    \ = std::int64_t;\n  L maxd = 0;\n  for (int i = 0; i < h; ++i) {\n    for (int\
    \ j = 0; j < w; ++j) {\n      maxd = std::max<L>(maxd, std::abs(L(a[i][j]) - b[i][j]));\n\
    \    }\n  }\n  if (maxd > 1000000 / (L(h) + w - 1)) {\n    throw std::length_error(\"\
    signed sum radius\");\n  }\n  int B = static_cast<int>(maxd * (L(h) + w - 1)),\
    \ words = (2 * B + 64) / 64;\n  using U = std::uint64_t;\n  std::vector<std::vector<U>>\
    \ dp(w, std::vector<U>(words));\n  std::vector<U> src(words);\n  for (int r =\
    \ 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      for (int k = 0; k\
    \ < words; ++k) {\n        src[k] = dp[c][k] | (c ? dp[c - 1][k] : 0);\n     \
    \ }\n      if (!r && !c) {\n        src[B / 64] = U(1) << (B % 64);\n      }\n\
    \      std::fill(dp[c].begin(), dp[c].end(), 0);\n      int d = static_cast<int>(std::abs(L(a[r][c])\
    \ - b[r][c])), q = d / 64, k = d % 64;\n      for (int j = 0; j < words; ++j)\
    \ {\n        U x = src[j];\n        if (j + q < words) {\n          dp[c][j +\
    \ q] |= x << k;\n        }\n        if (k && j + q + 1 < words) {\n          dp[c][j\
    \ + q + 1] |= x >> (64 - k);\n        }\n        if (j >= q) {\n          dp[c][j\
    \ - q] |= x >> k;\n        }\n        if (k && j > q) {\n          dp[c][j - q\
    \ - 1] |= x << (64 - k);\n        }\n      }\n    }\n  }\n  for (int v = 0; v\
    \ <= B; ++v) {\n    if (dp.back()[(B + v) / 64] >> ((B + v) % 64) & 1u) {\n  \
    \    return v;\n    }\n  }\n  throw std::logic_error(\"reachable sum\");\n}\n\
    } // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SignedDifferenceMonotonePath.hpp
  requiredBy:
  - tests/sequence_grid2_19.cpp
  - tests/sequence_grid2_19_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SignedDifferenceMonotonePath.hpp
layout: document
title: "\u5358\u8ABF\u8DEF\u4E0A\u3067\u4E8C\u679A\u306E\u76E4\u306E\u5DEE\u306B\u7B26\
  \u53F7\u3092\u9078\u3093\u3067\u91E3\u308A\u5408\u308F\u305B\u308B"
---

同サイズの二枚の整数盤の左上から右下へ右・下に進む。各訪問マスで両盤の値の差を加えるか引くか選び、終点での合計の絶対値を最小化する。

## API

`signed_difference_monotone_path(a,b)`。空盤不可。絶対差の最大値×訪問マス数は100万以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SignedDifferenceMonotonePath.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(signed_difference_monotone_path({{1,3}},{{0,0}})==2);
}
~~~
{% endraw %}

## 正当性

上・左の到達可能な合計を和集合にし、そのビット集合を絶対差だけ左右にシフトする。全経路と各符号の選択はこの二通りずつの分岐に尽くされる。

## 計算量・制約

$S=HW$、合計の絶対値上限を $B$ とすると時間 $O(S\lceil(2B+1)/64\rceil)$、空間 $O(W\lceil(2B+1)/64\rceil)$。
