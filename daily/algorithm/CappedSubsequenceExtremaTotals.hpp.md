---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeCombinatorics.hpp
    title: "\u7D20\u6570\u6CD5\u306E\u7D44\u5408\u305B\u30FB\u9806\u5217"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_57.cpp
    title: tests/sequence_transforms/range2_57.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CappedSubsequenceExtremaTotals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedSubsequenceExtremaTotals.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CappedSubsequenceExtremaTotals.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedSubsequenceExtremaTotals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CappedSubsequenceExtremaTotals.hpp.html\n\
    #pragma once\n#include \"../math/PrimeCombinatorics.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct CappedExtremaTotals {\n  int\
    \ minimum, maximum;\n};\ninline CappedExtremaTotals capped_subsequence_extrema_totals(std::vector<int>\
    \ a, int k) {\n  constexpr int p = 1000000007;\n  if (k < 0) {\n    throw std::invalid_argument(\"\
    negative size cap\");\n  }\n  if (a.size() >= std::size_t(p)) {\n    throw std::length_error(\"\
    factorial limit reaches modulus\");\n  }\n  if (!k || a.empty()) {\n    return\
    \ {0, 0};\n  }\n  int n = int(a.size());\n  k = std::min(n, k);\n  std::sort(a.begin(),\
    \ a.end());\n  PrimeCombinatorics bin(p, n);\n  using I = std::int64_t;\n  I ways\
    \ = 1, lo = 0, hi = 0;\n  for (int i = 0; i < n; ++i) {\n    lo = (lo + I(a[n\
    \ - 1 - i]) * ways) % p;\n    hi = (hi + I(a[i]) * ways) % p;\n    ways = (2 *\
    \ ways - bin.choose(i, k - 1) + p) % p;\n  }\n  return {int((lo + p) % p), int((hi\
    \ + p) % p)};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/PrimeCombinatorics.hpp
  isVerificationFile: false
  path: daily/algorithm/CappedSubsequenceExtremaTotals.hpp
  requiredBy:
  - tests/sequence_transforms/range2_57.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CappedSubsequenceExtremaTotals.hpp
layout: document
title: "\u500B\u6570\u4E0A\u9650\u4ED8\u304D\u90E8\u5206\u5217\u306E\u6700\u5C0F\u5024\
  \u30FB\u6700\u5927\u5024\u3092\u5225\u3005\u306B\u5408\u8A08\u3059\u308B"
---

整数列の非空部分列で長さ $K$ 以下のもの全てに対し、最小値の総和と最大値の総和を求める。

## API

`eez::daily::capped_subsequence_extrema_totals(a,k)`

minimum と maximum を法 1000000007 で返す。同じ値でも異なる添字なら別。 $0\le K,\;N<1000000007$。空なら双方0。

**計算量：** 固定法で $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CappedSubsequenceExtremaTotals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=capped_subsequence_extrema_totals({1,2,3},2); assert(q.minimum==10 && q.maximum==14);
}
~~~

## 成立する理由

値順に並べると順位 i の項を最大とする選択数は、前の i 項から K−1 個以下を選ぶ数。この部分二項和は前順位の2倍からはみ出した1項を引けば更新できる。最小側は順位を逆にする。

**関連問題：** [LC3428](https://leetcode.com/problems/maximum-and-minimum-sums-of-at-most-size-k-subsequences/)
