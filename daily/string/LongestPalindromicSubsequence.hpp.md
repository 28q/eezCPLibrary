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
    - https://28q.github.io/eezCPLibrary/daily/string/LongestPalindromicSubsequence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/LongestPalindromicSubsequence.hpp
  bundledCode: "#line 2 \"daily/string/LongestPalindromicSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LongestPalindromicSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct LongestPalindromicSubsequence\
    \ {\n    std::size_t length;\n    std::vector<std::size_t> positions;\n};\n\n\
    template<class Sequence>\nLongestPalindromicSubsequence longest_palindromic_subsequence(const\
    \ Sequence& s, bool traceback = true) {\n    const auto n = s.size();\n    if\
    \ (!n) return {};\n    std::vector<unsigned char> trace;\n    if (traceback) {\n\
    \        if (n > trace.max_size() / n) throw std::length_error(\"palindromic subsequence\
    \ trace too large\");\n        trace.resize(n * n);\n    }\n    std::vector<std::size_t>\
    \ dp(n);\n    for (std::size_t i = n; i-- > 0;) {\n        std::size_t old_diagonal\
    \ = 0;\n        dp[i] = 1;\n        for (std::size_t j = i + 1; j < n; ++j) {\n\
    \            const auto old = dp[j];\n            unsigned char move = 0;\n  \
    \          if (s[i] == s[j]) dp[j] = old_diagonal + 2;\n            else if (dp[j\
    \ - 1] > old) { dp[j] = dp[j - 1]; move = 2; }\n            else move = 1;\n \
    \           if (traceback) trace[i * n + j] = move;\n            old_diagonal\
    \ = old;\n        }\n    }\n    LongestPalindromicSubsequence out{dp.back(), {}};\n\
    \    if (!traceback) return out;\n    out.positions.resize(out.length);\n    std::size_t\
    \ left = 0, right = out.length;\n    for (std::size_t i = 0, j = n - 1; i <= j;)\
    \ {\n        if (i == j) { out.positions[left] = i; break; }\n        const auto\
    \ move = trace[i * n + j];\n        if (move == 0) { out.positions[left++] = i++;\
    \ out.positions[--right] = j--; }\n        else if (move == 1) ++i;\n        else\
    \ --j;\n    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LongestPalindromicSubsequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/LongestPalindromicSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct LongestPalindromicSubsequence\
    \ {\n    std::size_t length;\n    std::vector<std::size_t> positions;\n};\n\n\
    template<class Sequence>\nLongestPalindromicSubsequence longest_palindromic_subsequence(const\
    \ Sequence& s, bool traceback = true) {\n    const auto n = s.size();\n    if\
    \ (!n) return {};\n    std::vector<unsigned char> trace;\n    if (traceback) {\n\
    \        if (n > trace.max_size() / n) throw std::length_error(\"palindromic subsequence\
    \ trace too large\");\n        trace.resize(n * n);\n    }\n    std::vector<std::size_t>\
    \ dp(n);\n    for (std::size_t i = n; i-- > 0;) {\n        std::size_t old_diagonal\
    \ = 0;\n        dp[i] = 1;\n        for (std::size_t j = i + 1; j < n; ++j) {\n\
    \            const auto old = dp[j];\n            unsigned char move = 0;\n  \
    \          if (s[i] == s[j]) dp[j] = old_diagonal + 2;\n            else if (dp[j\
    \ - 1] > old) { dp[j] = dp[j - 1]; move = 2; }\n            else move = 1;\n \
    \           if (traceback) trace[i * n + j] = move;\n            old_diagonal\
    \ = old;\n        }\n    }\n    LongestPalindromicSubsequence out{dp.back(), {}};\n\
    \    if (!traceback) return out;\n    out.positions.resize(out.length);\n    std::size_t\
    \ left = 0, right = out.length;\n    for (std::size_t i = 0, j = n - 1; i <= j;)\
    \ {\n        if (i == j) { out.positions[left] = i; break; }\n        const auto\
    \ move = trace[i * n + j];\n        if (move == 0) { out.positions[left++] = i++;\
    \ out.positions[--right] = j--; }\n        else if (move == 1) ++i;\n        else\
    \ --j;\n    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/LongestPalindromicSubsequence.hpp
  requiredBy:
  - tests/daily_text_structure.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/LongestPalindromicSubsequence.hpp
layout: document
title: "\u6700\u9577\u56DE\u6587\u90E8\u5206\u5217\u3068\u6DFB\u5B57\u306E\u5FA9\u5143"
---

## 問題

列 $S$ から、順序を変えずに要素を選び、前後を逆に読んでも同じになる列の最大長と一例を求める。
選んだ位置は連続でなくてよい。

## API

- `eez::daily::longest_palindromic_subsequence(s,traceback=true)`：結果の `length` は最大長、`positions` は採用した0始まり添字を昇順に並べたもの。
- `traceback=false` なら長さだけを計算し、`positions` は空。`size()`、添字アクセス、要素の等値比較が可能な列を渡す。空列では `length=0` かつ `positions` は空。
- 最大長の解が複数あるとき、辞書順最小などの選択は保証しない。連続する最長回文が必要なら `Manacher` を使う。

~~~cpp
#include "daily/string/LongestPalindromicSubsequence.hpp"
#include <cassert>
#include <string_view>
int main() {
    const auto p = eez::daily::longest_palindromic_subsequence(std::string_view("bbbab"));
    assert(p.length == 4 && p.positions.size() == 4);
}
~~~

## 計算量

長さ $N$ に対して時間 $O(N^2)$。追加空間は復元ありで $O(N^2)$、復元なしで $O(N)$。復元用の $N^2$ 要素がベクトルの最大要素数を超えると `std::length_error`。
