---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/PrefixComparableThreeSplits.hpp
    title: "\u96A3\u308A\u5408\u3046\u4E8C\u533A\u9593\u304C\u63A5\u982D\u8F9E\u95A2\
      \u4FC2\u306B\u306A\u308B\u4E09\u5206\u5272\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/string/FixedWordBuildAndRewrite.hpp
    title: "\u5168\u6587\u8907\u88FD\u30FB\u4E00\u62EC\u6607\u683C\u30FB\u30ED\u30B0\
      \u5FA9\u5143\u306A\u3069\u306E\u6587\u5B57\u5217\u69CB\u7BC9"
  - icon: ':warning:'
    path: daily/string/PrefixCoverIndex.hpp
    title: "\u6587\u5B57\u5217\u5168\u4F53\u3092\u8986\u3046\u63A5\u982D\u8F9E\u306E\
      \u9577\u3055"
  - icon: ':warning:'
    path: daily/string/TandemAndMirrorWordConstructions.hpp
    title: "\u93E1\u6620\u3068\u53CD\u5468\u671F\u30FB\u4E8C\u8A9E\u306E\u5171\u6709\
      \u30FB\u4EA4\u4E92\u8A9E\u7247\u306E\u69CB\u6210"
  - icon: ':warning:'
    path: daily/string/TandemPrefixDeletionPlan.hpp
    title: "\u63A5\u982D\u8F9E\u304C 2 \u56DE\u7D9A\u304F\u3068\u304D\u3060\u3051\u524D\
      \u534A\u3092\u6D88\u3059"
  - icon: ':warning:'
    path: daily/string/WordCatalogAndIntervals.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u8A9E\u9078\u629E\u3068\u7DE8\u96C6\u5F8C\u306E\
      \u533A\u9593\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/string/WordSplicesAndWindowCovers.hpp
    title: "\u8A9E\u306E\u9699\u9593\u7A4D\u30FB\u5206\u5272\u30FB\u88AB\u8986\u306E\
      \u69CB\u6210"
  - icon: ':warning:'
    path: tests/daily_string.cpp
    title: tests/daily_string.cpp
  - icon: ':warning:'
    path: tests/daily_text_cover_and_fuzzy.cpp
    title: tests/daily_text_cover_and_fuzzy.cpp
  - icon: ':warning:'
    path: tests/fixed_string_operations_01.cpp
    title: tests/fixed_string_operations_01.cpp
  - icon: ':warning:'
    path: tests/fixed_string_operations_02.cpp
    title: tests/fixed_string_operations_02.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_12.cpp
    title: tests/sequence_text2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_12_samples.cpp
    title: tests/sequence_text2_12_samples.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_23.cpp
    title: tests/sequence_text2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_23_samples.cpp
    title: tests/sequence_text2_23_samples.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_36.cpp
    title: tests/sequence_text2_36.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_36_samples.cpp
    title: tests/sequence_text2_36_samples.cpp
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_57.cpp
    title: tests/sequence_transforms/range2_57.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-string/yosupo-zalgorithm.test.cpp
    title: verify/verify-yosupo-string/yosupo-zalgorithm.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/ZAlgorithm.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/ZAlgorithm.hpp
  bundledCode: "#line 2 \"daily/string/ZAlgorithm.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ZAlgorithm.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Seq>\nstd::vector<std::size_t> z_algorithm(const Seq& s)\
    \ {\n    const std::size_t n = s.size();\n    std::vector<std::size_t> z(n);\n\
    \    if (!n) return z;\n    z[0] = n;\n    for (std::size_t i = 1, l = 0, r =\
    \ 0; i < n; ++i) {\n        if (i < r) z[i] = std::min(r - i, z[i - l]);\n   \
    \     while (z[i] < n - i && s[z[i]] == s[i + z[i]]) ++z[i];\n        if (i +\
    \ z[i] > r) {\n            l = i;\n            r = i + z[i];\n        }\n    }\n\
    \    return z;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ZAlgorithm.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ZAlgorithm.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <vector>\n\nnamespace eez::daily {\n\
    \ntemplate<class Seq>\nstd::vector<std::size_t> z_algorithm(const Seq& s) {\n\
    \    const std::size_t n = s.size();\n    std::vector<std::size_t> z(n);\n   \
    \ if (!n) return z;\n    z[0] = n;\n    for (std::size_t i = 1, l = 0, r = 0;\
    \ i < n; ++i) {\n        if (i < r) z[i] = std::min(r - i, z[i - l]);\n      \
    \  while (z[i] < n - i && s[z[i]] == s[i + z[i]]) ++z[i];\n        if (i + z[i]\
    \ > r) {\n            l = i;\n            r = i + z[i];\n        }\n    }\n  \
    \  return z;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/ZAlgorithm.hpp
  requiredBy:
  - daily/algorithm/PrefixComparableThreeSplits.hpp
  - daily/string/WordCatalogAndIntervals.hpp
  - daily/string/TandemPrefixDeletionPlan.hpp
  - daily/string/TandemAndMirrorWordConstructions.hpp
  - daily/string/WordSplicesAndWindowCovers.hpp
  - daily/string/FixedWordBuildAndRewrite.hpp
  - daily/string/PrefixCoverIndex.hpp
  - tests/sequence_transforms/range2_57.cpp
  - tests/fixed_string_operations_02.cpp
  - tests/sequence_text2_36.cpp
  - tests/fixed_string_operations_01.cpp
  - tests/daily_text_cover_and_fuzzy.cpp
  - tests/sequence_text2_23.cpp
  - tests/sequence_text2_12_samples.cpp
  - tests/sequence_text2_23_samples.cpp
  - tests/daily_string.cpp
  - tests/sequence_text2_36_samples.cpp
  - tests/sequence_text2_12.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-string/yosupo-zalgorithm.test.cpp
documentation_of: daily/string/ZAlgorithm.hpp
layout: document
title: "\u5404\u4F4D\u7F6E\u3068\u63A5\u982D\u8F9E\u306E\u6700\u9577\u4E00\u81F4\uFF08\
  Z \u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF09"
---

## 問題

列 $S$ に対して、各位置 $i$ から始まる接尾辞と、列全体の最長共通接頭辞の長さを求める。

## API

名前空間は `eez::daily`。

- `z_algorithm(s)`：長さ $$\lvert S\rvert$$ の `std::vector<std::size_t>` を返す。`z[i]` に $$S$$ と $$S[i:]$$ の最長共通接頭辞長を返す。空でなければ `z[0]` は $$\lvert S\rvert$$（0を入れる実装とは異なる）。空列の結果は空。
- 入力は `size()` と添字アクセスを備え、比較には `==` を用いる（例：`std::string_view`、`std::vector<int>`）。

~~~cpp
#include "daily/string/ZAlgorithm.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    auto z = eez::daily::z_algorithm("ababa"sv);
    assert(z[0] == 5 && z[1] == 0 && z[2] == 3);
}
~~~

## 計算量

比較・添字アクセスを定数時間とすると時間 $O(|S|)$、結果以外の追加空間 $O(1)$。
パターンとテキストの照合にも使える。両方に現れない区切り値を挟んで連結し、テキスト側でパターン長以上の一致を探す。すでに見つけた最も右まで届く一致区間を使い、既知の部分の比較を省く。

## 検証

[Library Checker: Z Algorithm](https://judge.yosupo.jp/problem/zalgorithm)
