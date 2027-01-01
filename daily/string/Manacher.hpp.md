---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/OneIntervalRearrangement.hpp
    title: "1 \u533A\u9593\u306E\u53CD\u8EE2\u30FB\u5DE1\u56DE\u30B7\u30D5\u30C8\u3067\
      \ 2 \u5217\u3092\u4E00\u81F4\u3055\u305B\u308B"
  - icon: ':warning:'
    path: daily/string/GreedyPartitionAndMirrorPrograms.hpp
    title: "1\u5B57\u7DE8\u96C6\u5F8C\u306E\u8CAA\u6B32\u5206\u5272\u30FB\u96A3\u63A5\
      \u6D88\u53BB\u30FB\u4E8C\u8A9E\u56DE\u6587"
  - icon: ':warning:'
    path: daily/string/OneWayCopyAndRunGrammar.hpp
    title: "\u5DE6\u96A3\u306E\u540C\u6642\u30B3\u30D4\u30FC\u30FB\u4E8C\u5024\u5217\
      \u7F6E\u63DB\u30FB\u6587\u5B57\u5217\u5727\u7E2E"
  - icon: ':warning:'
    path: daily/string/PalindromeEditOperations.hpp
    title: "\u56DE\u6587\u3078\u5909\u63DB\u3059\u308B\u56FA\u5B9A\u64CD\u4F5C"
  - icon: ':warning:'
    path: daily/string/PalindromeRadiiReconstruction.hpp
    title: "\u56DE\u6587\u534A\u5F84\u304B\u3089\u306E\u6574\u6570\u5217\u306E\u5FA9\
      \u5143"
  - icon: ':warning:'
    path: daily/string/PalindromeRangeCounts.hpp
    title: "\u533A\u9593\u306B\u542B\u307E\u308C\u308B\u56DE\u6587\u9023\u7D9A\u90E8\
      \u5206\u5217\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/string/PalindromeRangeIndex.hpp
    title: "\u6307\u5B9A\u533A\u9593\u5185\u306E\u6700\u9577\u56DE\u6587"
  - icon: ':warning:'
    path: daily/string/PrefixErasureAndScreenPlans.hpp
    title: "\u5148\u982D\u524A\u9664\u30FB\u5168\u6587\u30B3\u30D4\u30FC\u30FB\u672B\
      \u5C3E\u8FFD\u52A0\u306B\u3088\u308B\u6587\u5B57\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/string/WordSelectionAndBrackets.hpp
    title: "\u62EC\u5F27\u30FB\u8A9E\u306E\u9078\u629E\u30FB\u8F9E\u66F8\u7167\u5408"
  - icon: ':warning:'
    path: daily/string/WordSupplyAndMatching.hpp
    title: "\u6587\u5B57\u983B\u5EA6\u30FB\u8F9E\u66F8\u63A5\u982D\u8F9E\u30FB\u6587\
      \u5B57\u5217\u7167\u5408"
  - icon: ':warning:'
    path: tests/daily_one_interval_rearrangement.cpp
    title: tests/daily_one_interval_rearrangement.cpp
  - icon: ':warning:'
    path: tests/daily_palindrome_radii_reconstruction.cpp
    title: tests/daily_palindrome_radii_reconstruction.cpp
  - icon: ':warning:'
    path: tests/daily_palindrome_range_counts.cpp
    title: tests/daily_palindrome_range_counts.cpp
  - icon: ':warning:'
    path: tests/daily_string.cpp
    title: tests/daily_string.cpp
  - icon: ':warning:'
    path: tests/daily_substring_queries.cpp
    title: tests/daily_substring_queries.cpp
  - icon: ':warning:'
    path: tests/fixed_string_operations_03.cpp
    title: tests/fixed_string_operations_03.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_05.cpp
    title: tests/sequence_text2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_06.cpp
    title: tests/sequence_text2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_21.cpp
    title: tests/sequence_text2_21.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_21_samples.cpp
    title: tests/sequence_text2_21_samples.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_24.cpp
    title: tests/sequence_text2_24.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_24_samples.cpp
    title: tests/sequence_text2_24_samples.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_27.cpp
    title: tests/sequence_text2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_27_samples.cpp
    title: tests/sequence_text2_27_samples.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-string/yosupo-enumerate-palindromes.test.cpp
    title: verify/verify-yosupo-string/yosupo-enumerate-palindromes.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/Manacher.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/Manacher.hpp
  bundledCode: "#line 2 \"daily/string/Manacher.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/Manacher.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass Manacher {\n    std::vector<std::size_t>\
    \ odd_, even_;\n\n    template<bool Odd, class Seq>\n    static std::vector<std::size_t>\
    \ radii(const Seq& s) {\n        const std::size_t n = s.size();\n        std::vector<std::size_t>\
    \ d(n);\n        for (std::size_t i = 0, l = 0, r = 0; i < n; ++i) {\n       \
    \     // [l,r) is the previously reached rightmost palindrome.\n            auto\
    \ k = i < r ? std::min(r - i, d[l + (r - 1 - i) + !Odd]) : std::size_t{Odd};\n\
    \            while (k < i + Odd && k < n - i && s[i - k - !Odd] == s[i + k]) ++k;\n\
    \            d[i] = k;\n            if (i + k > r) {\n                l = i -\
    \ (k - Odd);\n                r = i + k;\n            }\n        }\n        return\
    \ d;\n    }\n\npublic:\n    template<class Seq>\n    explicit Manacher(const Seq&\
    \ s) : odd_(radii<true>(s)), even_(radii<false>(s)) {}\n\n    const std::vector<std::size_t>&\
    \ odd() const { return odd_; }\n    const std::vector<std::size_t>& even() const\
    \ { return even_; }\n\n    bool is_palindrome(std::size_t l, std::size_t r) const\
    \ {\n        assert(l <= r && r <= odd_.size());\n        const auto len = r -\
    \ l, m = l + len / 2;\n        return !len || (len % 2 ? odd_[m] > len / 2 : even_[m]\
    \ >= len / 2);\n    }\n\n    std::pair<std::size_t, std::size_t> longest() const\
    \ {\n        std::size_t l = 0, r = 0;\n        for (std::size_t i = 0; i < odd_.size();\
    \ ++i) {\n            if (odd_[i] + (odd_[i] - 1) > r - l) {\n               \
    \ l = i - (odd_[i] - 1);\n                r = i + odd_[i];\n            }\n  \
    \          if (even_[i] + even_[i] > r - l) {\n                l = i - even_[i];\n\
    \                r = i + even_[i];\n            }\n        }\n        return {l,\
    \ r};\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/Manacher.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/Manacher.hpp.html\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nclass Manacher {\n    std::vector<std::size_t>\
    \ odd_, even_;\n\n    template<bool Odd, class Seq>\n    static std::vector<std::size_t>\
    \ radii(const Seq& s) {\n        const std::size_t n = s.size();\n        std::vector<std::size_t>\
    \ d(n);\n        for (std::size_t i = 0, l = 0, r = 0; i < n; ++i) {\n       \
    \     // [l,r) is the previously reached rightmost palindrome.\n            auto\
    \ k = i < r ? std::min(r - i, d[l + (r - 1 - i) + !Odd]) : std::size_t{Odd};\n\
    \            while (k < i + Odd && k < n - i && s[i - k - !Odd] == s[i + k]) ++k;\n\
    \            d[i] = k;\n            if (i + k > r) {\n                l = i -\
    \ (k - Odd);\n                r = i + k;\n            }\n        }\n        return\
    \ d;\n    }\n\npublic:\n    template<class Seq>\n    explicit Manacher(const Seq&\
    \ s) : odd_(radii<true>(s)), even_(radii<false>(s)) {}\n\n    const std::vector<std::size_t>&\
    \ odd() const { return odd_; }\n    const std::vector<std::size_t>& even() const\
    \ { return even_; }\n\n    bool is_palindrome(std::size_t l, std::size_t r) const\
    \ {\n        assert(l <= r && r <= odd_.size());\n        const auto len = r -\
    \ l, m = l + len / 2;\n        return !len || (len % 2 ? odd_[m] > len / 2 : even_[m]\
    \ >= len / 2);\n    }\n\n    std::pair<std::size_t, std::size_t> longest() const\
    \ {\n        std::size_t l = 0, r = 0;\n        for (std::size_t i = 0; i < odd_.size();\
    \ ++i) {\n            if (odd_[i] + (odd_[i] - 1) > r - l) {\n               \
    \ l = i - (odd_[i] - 1);\n                r = i + odd_[i];\n            }\n  \
    \          if (even_[i] + even_[i] > r - l) {\n                l = i - even_[i];\n\
    \                r = i + even_[i];\n            }\n        }\n        return {l,\
    \ r};\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/Manacher.hpp
  requiredBy:
  - tests/sequence_text2_05.cpp
  - tests/fixed_string_operations_03.cpp
  - tests/sequence_text2_21_samples.cpp
  - tests/sequence_text2_24.cpp
  - tests/sequence_text2_27.cpp
  - tests/sequence_text2_21.cpp
  - tests/daily_string.cpp
  - tests/daily_palindrome_radii_reconstruction.cpp
  - tests/daily_palindrome_range_counts.cpp
  - tests/daily_one_interval_rearrangement.cpp
  - tests/sequence_text2_06.cpp
  - tests/sequence_text2_27_samples.cpp
  - tests/daily_substring_queries.cpp
  - tests/sequence_text2_24_samples.cpp
  - daily/algorithm/OneIntervalRearrangement.hpp
  - daily/string/PrefixErasureAndScreenPlans.hpp
  - daily/string/OneWayCopyAndRunGrammar.hpp
  - daily/string/WordSelectionAndBrackets.hpp
  - daily/string/PalindromeEditOperations.hpp
  - daily/string/PalindromeRangeIndex.hpp
  - daily/string/WordSupplyAndMatching.hpp
  - daily/string/PalindromeRadiiReconstruction.hpp
  - daily/string/PalindromeRangeCounts.hpp
  - daily/string/GreedyPartitionAndMirrorPrograms.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-string/yosupo-enumerate-palindromes.test.cpp
documentation_of: daily/string/Manacher.hpp
layout: document
title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
---

## 問題

列に対して、各要素および要素間を中心とする最長回文の半径を求める。半径を使って指定区間が回文か判定する。

## API

名前空間は `eez::daily`。

- `Manacher(s)`：`size()` と添字アクセスを備える列を、要素の `==` で比較して前処理する。元の列は保持しない。
- `odd()[i] = k`：位置 $i$ を中心とする最長回文は $[i-k+1,i+k)$。$k$ は中心を含む半径。
- `even()[i] = k`：位置 $i$ の直前を中心とする最長回文は $[i-k,i+k)$。末尾の直後を中心とする長さ $0$ の区間は格納しない。
- `is_palindrome(l, r)`：$$0\le l\le r\le \lvert S\rvert$$ に対して、$$[l,r)$$ が回文なら真。空区間は回文とする。添字の範囲はデバッグ時の `assert` で検査するが、範囲外の例外や戻り値は保証しない。
- `longest()`：最長回文を表す0始まり半開区間の両端 `{l,r}` を返す。同長なら最左、空列では `{0,0}`。

~~~cpp
#include "daily/string/Manacher.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    eez::daily::Manacher m("abbae"sv);
    assert(m.odd()[2] == 1 && m.even()[2] == 2);
    assert(m.is_palindrome(0, 4) && !m.is_palindrome(1, 4));
    auto [l, r] = m.longest();
    assert(l == 0 && r == 4);
}
~~~

## 計算量

非空の入力で、要素比較が定数時間なら構築は時間・空間 $$O(\lvert S\rvert)$$。半径配列の参照と区間判定は $$O(1)$$。
`longest()` は半径を毎回走査するため $$O(\lvert S\rvert)$$。空入力での構築と最長区間の取得は定数時間。

## 検証

[Library Checker: Enumerate Palindromes](https://judge.yosupo.jp/problem/enumerate_palindromes)
