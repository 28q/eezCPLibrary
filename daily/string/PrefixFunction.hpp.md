---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_string.cpp
    title: tests/daily_string.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://github.com/28q/eezCPLibrary
  bundledCode: "#line 2 \"daily/string/PrefixFunction.hpp\"\n// eez CP Library: https://github.com/28q/eezCPLibrary\n\
    #include <cstddef>\n#include <numeric>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Seq>\nstd::vector<std::size_t> prefix_function(const Seq&\
    \ s) {\n    const std::size_t n = s.size();\n    std::vector<std::size_t> pi(n);\n\
    \    for (std::size_t i = 1; i < n; ++i) {\n        auto k = pi[i - 1];\n    \
    \    while (k && !(s[i] == s[k])) k = pi[k - 1];\n        if (s[i] == s[k]) ++k;\n\
    \        pi[i] = k;\n    }\n    return pi;\n}\n\ntemplate<class Text, class Pattern>\n\
    std::vector<std::size_t> kmp_occurrences(const Text& text, const Pattern& pattern)\
    \ {\n    const std::size_t n = text.size(), m = pattern.size();\n    if (!m) {\n\
    \        std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(),\
    \ out.end(), std::size_t{0});\n        return out;\n    }\n    if (m > n) return\
    \ {};\n    const auto pi = eez::daily::prefix_function(pattern);\n    std::vector<std::size_t>\
    \ out;\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k &&\
    \ !(text[i] == pattern[k])) k = pi[k - 1];\n        if (text[i] == pattern[k])\
    \ ++k;\n        if (k == m) {\n            out.push_back(i + 1 - m);\n       \
    \     k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once\n// eez CP Library: https://github.com/28q/eezCPLibrary\n#include\
    \ <cstddef>\n#include <numeric>\n#include <vector>\n\nnamespace eez::daily {\n\
    \ntemplate<class Seq>\nstd::vector<std::size_t> prefix_function(const Seq& s)\
    \ {\n    const std::size_t n = s.size();\n    std::vector<std::size_t> pi(n);\n\
    \    for (std::size_t i = 1; i < n; ++i) {\n        auto k = pi[i - 1];\n    \
    \    while (k && !(s[i] == s[k])) k = pi[k - 1];\n        if (s[i] == s[k]) ++k;\n\
    \        pi[i] = k;\n    }\n    return pi;\n}\n\ntemplate<class Text, class Pattern>\n\
    std::vector<std::size_t> kmp_occurrences(const Text& text, const Pattern& pattern)\
    \ {\n    const std::size_t n = text.size(), m = pattern.size();\n    if (!m) {\n\
    \        std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(),\
    \ out.end(), std::size_t{0});\n        return out;\n    }\n    if (m > n) return\
    \ {};\n    const auto pi = eez::daily::prefix_function(pattern);\n    std::vector<std::size_t>\
    \ out;\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k &&\
    \ !(text[i] == pattern[k])) k = pi[k - 1];\n        if (text[i] == pattern[k])\
    \ ++k;\n        if (k == m) {\n            out.push_back(i + 1 - m);\n       \
    \     k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/PrefixFunction.hpp
  requiredBy:
  - tests/daily_string.cpp
  timestamp: '2026-12-19 00:17:26+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/PrefixFunction.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
---

## 問題

列 $S$ の各接頭辞について、その接頭辞より短く、接頭部と接尾部の両方に現れる最長の長さを求める。
また、本文 $T$ とパターン $P$ に対して、$P$ と等しい連続部分列の開始位置をすべて求める。

## API

名前空間は `eez::daily`。

- `prefix_function(s)`：`pi[i]` は、長さ $i+1$ の接頭辞に対する答え。自身は除き、該当しなければ $0$。空列には空の結果を返す。
- `kmp_occurrences(text, pattern)`：開始位置を昇順に返す。重なる出現も含む。空パターンは $0$ から $|T|$ までの全境界に出現する。
- 入力は `size()` と添字アクセスを備え、比較には `==` を用いる（例：`std::string_view`、`std::vector<int>`）。

~~~cpp
#include "daily/string/PrefixFunction.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace eez::daily;
    using namespace std::literals;
    assert(prefix_function("ababa"sv).back() == 3);
    auto positions = kmp_occurrences("ababa"sv, "aba"sv);
    assert(positions.size() == 2 && positions[0] == 0 && positions[1] == 2);
}
~~~

## 計算量

- 接頭辞関数：時間・出力込み空間 $O(|S|)$。
- 検索：時間 $O(|T|+|P|)$、出力を除く空間 $O(|P|)$。

不一致時は、すでに得た接頭辞関数をたどって一致済みの長さを短くする。
