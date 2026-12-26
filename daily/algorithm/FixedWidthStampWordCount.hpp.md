---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_05.cpp
    title: tests/sequence_transforms/range2_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FixedWidthStampWordCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedWidthStampWordCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/FixedWidthStampWordCount.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedWidthStampWordCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedWidthStampWordCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline int\
    \ fixed_width_stamp_word_count(int n, int colors, int width, int mod) {\n  if\
    \ (n < 0 || colors < 0 || width <= 0 || mod <= 0) {\n    throw std::invalid_argument(\"\
    invalid paint parameters\");\n  }\n  if (n > std::numeric_limits<int>::max() /\
    \ 2) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (n == 0)\
    \ {\n    return 1 % mod;\n  }\n  if (width > n || !colors) {\n    return 0;\n\
    \  }\n  std::int64_t total = 1 % mod, window = 0;\n  std::vector<int> missing(n\
    \ + 1);\n  for (int i = 1; i <= n; ++i) {\n    total = total * colors % mod;\n\
    \    if (width == 1) {\n      continue;\n    }\n    missing[i] =\n        i <\
    \ width ? static_cast<int>(total) : static_cast<int>(window * (colors - 1) % mod);\n\
    \    window = (window + missing[i]) % mod;\n    if (i >= width) {\n      window\
    \ = (window - missing[i - width + 1] + mod) % mod;\n    }\n  }\n  return static_cast<int>((total\
    \ - missing[n] + mod) % mod);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedWidthStampWordCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedWidthStampWordCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline int\
    \ fixed_width_stamp_word_count(int n, int colors, int width, int mod) {\n  if\
    \ (n < 0 || colors < 0 || width <= 0 || mod <= 0) {\n    throw std::invalid_argument(\"\
    invalid paint parameters\");\n  }\n  if (n > std::numeric_limits<int>::max() /\
    \ 2) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (n == 0)\
    \ {\n    return 1 % mod;\n  }\n  if (width > n || !colors) {\n    return 0;\n\
    \  }\n  std::int64_t total = 1 % mod, window = 0;\n  std::vector<int> missing(n\
    \ + 1);\n  for (int i = 1; i <= n; ++i) {\n    total = total * colors % mod;\n\
    \    if (width == 1) {\n      continue;\n    }\n    missing[i] =\n        i <\
    \ width ? static_cast<int>(total) : static_cast<int>(window * (colors - 1) % mod);\n\
    \    window = (window + missing[i]) % mod;\n    if (i >= width) {\n      window\
    \ = (window - missing[i - width + 1] + mod) % mod;\n    }\n  }\n  return static_cast<int>((total\
    \ - missing[n] + mod) % mod);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FixedWidthStampWordCount.hpp
  requiredBy:
  - tests/sequence_transforms/range2_05.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FixedWidthStampWordCount.hpp
layout: document
title: "\u56FA\u5B9A\u5E45\u306E\u5358\u8272\u30B9\u30BF\u30F3\u30D7\u3067\u5168\u9762\
  \u3092\u5857\u308C\u308B\u914D\u8272\u6570\u3092\u6C42\u3081\u308B"
---

長さ $N$ の空の列に、$M$ 色から選んだ幅 $K$ の単色スタンプを上書きできる。空白を残さず作れる相異なる最終配色を数える。

## API

`eez::daily::fixed_width_stamp_word_count(n, colors, width, mod)`

配色数を指定した正整数で割った余り。塗り順違いは数えない。 空列は空の配色が 1 通り。$M\ge0,K\ge1,\mathrm{mod}\ge1$。条件外は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/FixedWidthStampWordCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(fixed_width_stamp_word_count(3,2,2,1000000007)==6);
}
~~~

## 成立する理由

最後のスタンプの幅だけ同じ色が連続する必要がある。逆に長さ $K$ の同色部分があれば、その左側の各点を左から右へ右向きに、右側の各点を右から左へ左向きに押し、最後に同色部分を塗れる。補集合の、どの連も長さ $K$ 未満である配色を末尾の連長で分類する。長さ $i\ge K$ では直前の $K-1$ 個の DP 値の和に $M-1$ を掛ければよい。

**関連問題：** [USACO 2018 January Gold Stamp Painting](https://usaco.org/index.php?page=viewproblem2&cpid=791)
