---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_structure.cpp
    title: tests/daily_text_structure.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/DamerauLevenshtein.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/DamerauLevenshtein.hpp
  bundledCode: "#line 2 \"daily/string/DamerauLevenshtein.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DamerauLevenshtein.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <stdexcept>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Unrestricted unit-cost distance, not optimal string\
    \ alignment (OSA).\ninline std::size_t damerau_levenshtein(std::string_view a,\
    \ std::string_view b) {\n    const auto n = a.size(), m = b.size();\n    if (!n\
    \ || !m) return std::max(n, m);\n    constexpr auto max = std::numeric_limits<std::size_t>::max();\n\
    \    std::vector<std::size_t> dp;\n    if (n == max || m == max || n + 1 > dp.max_size()\
    \ / (m + 1))\n        throw std::length_error(\"Damerau-Levenshtein table too\
    \ large\");\n    dp.resize((n + 1) * (m + 1));\n    const auto at = [&](std::size_t\
    \ i, std::size_t j) -> std::size_t& { return dp[i * (m + 1) + j]; };\n    for\
    \ (std::size_t i = 1; i <= n; ++i) at(i, 0) = i;\n    for (std::size_t j = 1;\
    \ j <= m; ++j) at(0, j) = j;\n    std::array<std::size_t, 256> last_a{};\n   \
    \ for (std::size_t i = 1; i <= n; ++i) {\n        std::size_t last_b = 0;\n  \
    \      for (std::size_t j = 1; j <= m; ++j) {\n            const auto bi = static_cast<unsigned\
    \ char>(b[j - 1]);\n            const auto p = last_a[bi], q = last_b;\n     \
    \       const bool equal = a[i - 1] == b[j - 1];\n            if (equal) last_b\
    \ = j;\n            auto value = std::min({at(i - 1, j) + 1, at(i, j - 1) + 1,\
    \ at(i - 1, j - 1) + !equal});\n            if (p && q)\n                value\
    \ = std::min(value, at(p - 1, q - 1) + (i - p - 1) + 1 + (j - q - 1));\n     \
    \       at(i, j) = value;\n        }\n        last_a[static_cast<unsigned char>(a[i\
    \ - 1])] = i;\n    }\n    return at(n, m);\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DamerauLevenshtein.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/DamerauLevenshtein.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <stdexcept>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Unrestricted unit-cost distance, not optimal string\
    \ alignment (OSA).\ninline std::size_t damerau_levenshtein(std::string_view a,\
    \ std::string_view b) {\n    const auto n = a.size(), m = b.size();\n    if (!n\
    \ || !m) return std::max(n, m);\n    constexpr auto max = std::numeric_limits<std::size_t>::max();\n\
    \    std::vector<std::size_t> dp;\n    if (n == max || m == max || n + 1 > dp.max_size()\
    \ / (m + 1))\n        throw std::length_error(\"Damerau-Levenshtein table too\
    \ large\");\n    dp.resize((n + 1) * (m + 1));\n    const auto at = [&](std::size_t\
    \ i, std::size_t j) -> std::size_t& { return dp[i * (m + 1) + j]; };\n    for\
    \ (std::size_t i = 1; i <= n; ++i) at(i, 0) = i;\n    for (std::size_t j = 1;\
    \ j <= m; ++j) at(0, j) = j;\n    std::array<std::size_t, 256> last_a{};\n   \
    \ for (std::size_t i = 1; i <= n; ++i) {\n        std::size_t last_b = 0;\n  \
    \      for (std::size_t j = 1; j <= m; ++j) {\n            const auto bi = static_cast<unsigned\
    \ char>(b[j - 1]);\n            const auto p = last_a[bi], q = last_b;\n     \
    \       const bool equal = a[i - 1] == b[j - 1];\n            if (equal) last_b\
    \ = j;\n            auto value = std::min({at(i - 1, j) + 1, at(i, j - 1) + 1,\
    \ at(i - 1, j - 1) + !equal});\n            if (p && q)\n                value\
    \ = std::min(value, at(p - 1, q - 1) + (i - p - 1) + 1 + (j - q - 1));\n     \
    \       at(i, j) = value;\n        }\n        last_a[static_cast<unsigned char>(a[i\
    \ - 1])] = i;\n    }\n    return at(n, m);\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/DamerauLevenshtein.hpp
  requiredBy:
  - tests/daily_text_structure.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/DamerauLevenshtein.hpp
layout: document
title: "\u96A3\u63A5\u4EA4\u63DB\u3092\u542B\u3080\u7DE8\u96C6\u8DDD\u96E2"
---

## 問題

バイト列 $A,B$ に対して、挿入・削除・置換・隣接する2文字の交換を各1回と数え、$A$ を $B$ に変える最小回数を求める。
同じ位置付近を複数回編集できる非制限版であり、OSA（Optimal String Alignment）距離とは異なる。

## API

- `eez::daily::damerau_levenshtein(a,b)`：最小操作回数を `size_t` で返す。入力型は `std::string_view`。比較も隣接交換もバイト単位で、UTF-8 のコードポイント単位ではない。埋め込み NUL を含む列では長さが正しいビューを渡す。操作列の復元は行わない。

~~~cpp
#include "daily/string/DamerauLevenshtein.hpp"
#include <cassert>
int main() {
    assert(eez::daily::damerau_levenshtein("CA", "ABC") == 2); // CA -> AC -> ABC
    assert(eez::daily::damerau_levenshtein(std::string_view("a\0", 2),
                                            std::string_view("\0a", 2)) == 1);
}
~~~

## 計算量

$$N=\lvert A\rvert, M=\lvert B\rvert$$ が正なら、時間・空間ともに $$O(NM)$$。片方が空なら $$O(1)$$。
