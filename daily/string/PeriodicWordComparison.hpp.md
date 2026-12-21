---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_grammar_and_packing.cpp
    title: tests/daily_text_grammar_and_packing.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/PeriodicWordComparison.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/PeriodicWordComparison.hpp
  bundledCode: "#line 2 \"daily/string/PeriodicWordComparison.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PeriodicWordComparison.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <string_view>\n\nnamespace\
    \ eez::daily {\n\nstruct PeriodicWordComparison { std::uint64_t lcp; int order;\
    \ };\n\n// Compare a repeated copies_a times with b repeated copies_b times, without\
    \ expansion.\ninline PeriodicWordComparison compare_periodic_words(std::string_view\
    \ a, std::uint64_t copies_a,\n                                               \
    \        std::string_view b, std::uint64_t copies_b) {\n    constexpr auto max\
    \ = std::numeric_limits<std::uint64_t>::max();\n    const auto length = [&](std::size_t\
    \ n, std::uint64_t k) -> std::uint64_t {\n        if (k && n > max / k) throw\
    \ std::length_error(\"periodic word length exceeds uint64_t\");\n        return\
    \ std::uint64_t(n) * k;\n    };\n    const auto n = length(a.size(), copies_a),\
    \ m = length(b.size(), copies_b);\n    const auto smaller = std::min(n, m);\n\
    \    if (!smaller || a == b) return {smaller, (n > m) - (n < m)};\n    const auto\
    \ p = std::uint64_t(a.size()), q = std::uint64_t(b.size());\n    const auto effective\
    \ = p - std::gcd(p, q);\n    // Fine-Wilf: at this many equal symbols the two\
    \ infinite periodic words coincide.\n    const auto limit = effective > max -\
    \ q ? smaller : std::min(smaller, effective + q);\n    std::size_t i = 0, j =\
    \ 0;\n    for (std::uint64_t k = 0; k < limit; ++k) {\n        const auto x =\
    \ static_cast<unsigned char>(a[i]), y = static_cast<unsigned char>(b[j]);\n  \
    \      if (x != y) return {k, x < y ? -1 : 1};\n        if (++i == a.size()) i\
    \ = 0;\n        if (++j == b.size()) j = 0;\n    }\n    return {smaller, (n >\
    \ m) - (n < m)};\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PeriodicWordComparison.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/PeriodicWordComparison.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <string_view>\n\nnamespace\
    \ eez::daily {\n\nstruct PeriodicWordComparison { std::uint64_t lcp; int order;\
    \ };\n\n// Compare a repeated copies_a times with b repeated copies_b times, without\
    \ expansion.\ninline PeriodicWordComparison compare_periodic_words(std::string_view\
    \ a, std::uint64_t copies_a,\n                                               \
    \        std::string_view b, std::uint64_t copies_b) {\n    constexpr auto max\
    \ = std::numeric_limits<std::uint64_t>::max();\n    const auto length = [&](std::size_t\
    \ n, std::uint64_t k) -> std::uint64_t {\n        if (k && n > max / k) throw\
    \ std::length_error(\"periodic word length exceeds uint64_t\");\n        return\
    \ std::uint64_t(n) * k;\n    };\n    const auto n = length(a.size(), copies_a),\
    \ m = length(b.size(), copies_b);\n    const auto smaller = std::min(n, m);\n\
    \    if (!smaller || a == b) return {smaller, (n > m) - (n < m)};\n    const auto\
    \ p = std::uint64_t(a.size()), q = std::uint64_t(b.size());\n    const auto effective\
    \ = p - std::gcd(p, q);\n    // Fine-Wilf: at this many equal symbols the two\
    \ infinite periodic words coincide.\n    const auto limit = effective > max -\
    \ q ? smaller : std::min(smaller, effective + q);\n    std::size_t i = 0, j =\
    \ 0;\n    for (std::uint64_t k = 0; k < limit; ++k) {\n        const auto x =\
    \ static_cast<unsigned char>(a[i]), y = static_cast<unsigned char>(b[j]);\n  \
    \      if (x != y) return {k, x < y ? -1 : 1};\n        if (++i == a.size()) i\
    \ = 0;\n        if (++j == b.size()) j = 0;\n    }\n    return {smaller, (n >\
    \ m) - (n < m)};\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/PeriodicWordComparison.hpp
  requiredBy:
  - tests/daily_text_grammar_and_packing.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/PeriodicWordComparison.hpp
layout: document
title: "\u53CD\u5FA9\u3067\u8868\u3057\u305F2\u5217\u306E\u53B3\u5BC6\u306A\u8F9E\u66F8\
  \u9806\u6BD4\u8F03"
---

## 問題

それぞれ別のバイト列を指定回数だけ繰り返して得た2つの列に対して、展開せずに共通接頭辞長と辞書順を求める。

## API

- `eez::daily::compare_periodic_words(a,copies_a,b,copies_b)`： `{lcp,order}` を返す。比較値 `order` は、第1列が第2列より小さい・等しい・大きいとき、それぞれ $-1,0,1$。バイトは符号なしとして比較し、一方が接頭辞なら短い方が先。
- 反復回数0や空ブロックは空列を表す。反復回数は符号なし64ビット。どちらかの展開長が同型に収まらない場合、相手が空でも `std::length_error`。ハッシュは使わない。

~~~cpp
#include "daily/string/PeriodicWordComparison.hpp"
#include <cassert>
int main() {
    const auto r = eez::daily::compare_periodic_words("ab", 1000000000, "abab", 500000000);
    assert(r.lcp == 2000000000 && r.order == 0);
}
~~~

## 計算量

ブロック長 $P,Q$、短い方の展開長 $L$ に対して時間 $O(\log(\min(P,Q)+1)+\min(L,P+Q-\gcd(P,Q)))$、追加空間 $O(1)$。一方の展開が空なら定数時間。
Fine–Wilf の定理から、十分長い一致が続けば以降の反復も等しい。
