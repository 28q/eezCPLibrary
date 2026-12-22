---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/string/RunLengthIndex.hpp
    title: "\u30E9\u30F3\u30EC\u30F3\u30B0\u30B9\u5727\u7E2E\u5217\u306E\u500B\u6570\
      \u30FB\u51FA\u73FE\u4F4D\u7F6E"
  - icon: ':warning:'
    path: tests/daily_run_length_index.cpp
    title: tests/daily_run_length_index.cpp
  - icon: ':warning:'
    path: tests/daily_text_structure.cpp
    title: tests/daily_text_structure.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/RunLengthPatternMatching.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/RunLengthPatternMatching.hpp
  bundledCode: "#line 2 \"daily/string/RunLengthPatternMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/RunLengthPatternMatching.hpp.html\n\
    #line 2 \"daily/string/PrefixFunction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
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
    \     k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 5 \"daily/string/RunLengthPatternMatching.hpp\"\n#include <cstdint>\n#include\
    \ <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#line 11\
    \ \"daily/string/RunLengthPatternMatching.hpp\"\n\nnamespace eez::daily {\n\n\
    template<class T>\nstruct TextRun {\n    T symbol;\n    std::uint64_t length;\n\
    \    friend bool operator==(const TextRun&, const TextRun&) = default;\n};\n\n\
    namespace run_length_pattern_detail {\ntemplate<class T>\nstd::pair<std::vector<TextRun<T>>,\
    \ std::vector<std::uint64_t>> normalized(std::span<const TextRun<T>> input) {\n\
    \    std::vector<TextRun<T>> runs;\n    std::vector<std::uint64_t> ends{0};\n\
    \    for (const auto& r : input) {\n        if (!r.length) continue;\n       \
    \ if (r.length > std::numeric_limits<std::uint64_t>::max() - ends.back())\n  \
    \          throw std::length_error(\"decoded length too large\");\n        if\
    \ (!runs.empty() && runs.back().symbol == r.symbol) {\n            runs.back().length\
    \ += r.length;\n            ends.back() += r.length;\n        } else {\n     \
    \       runs.push_back(r);\n            ends.push_back(ends.back() + r.length);\n\
    \        }\n    }\n    return {std::move(runs), std::move(ends)};\n}\n} // namespace\
    \ run_length_pattern_detail\n\n// Result consists of inclusive intervals of starting\
    \ positions, in order.\ntemplate<class T>\nstd::vector<std::pair<std::uint64_t,\
    \ std::uint64_t>>\nrun_length_occurrences(std::span<const TextRun<T>> text, std::span<const\
    \ TextRun<T>> pattern) {\n    const auto [t, ends] = run_length_pattern_detail::normalized(text);\n\
    \    const auto [p, pends] = run_length_pattern_detail::normalized(pattern);\n\
    \    if (p.empty()) return {{0, ends.back()}};\n    if (pends.back() > ends.back())\
    \ return {};\n    std::vector<std::pair<std::uint64_t, std::uint64_t>> result;\n\
    \    if (p.size() == 1) {\n        for (std::size_t i = 0; i < t.size(); ++i)\n\
    \            if (t[i].symbol == p[0].symbol && t[i].length >= p[0].length)\n \
    \               result.emplace_back(ends[i], ends[i + 1] - p[0].length);\n   \
    \     return result;\n    }\n    const auto mid = std::span<const TextRun<T>>(p).subspan(1,\
    \ p.size() - 2);\n    for (const auto j : kmp_occurrences(t, mid)) {\n       \
    \ const std::size_t k = j + mid.size();\n        if (j == 0 || k == t.size())\
    \ continue;\n        if (t[j - 1].symbol == p.front().symbol && t[j - 1].length\
    \ >= p.front().length &&\n            t[k].symbol == p.back().symbol && t[k].length\
    \ >= p.back().length) {\n            const auto start = ends[j] - p.front().length;\n\
    \            result.emplace_back(start, start);\n        }\n    }\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/RunLengthPatternMatching.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/RunLengthPatternMatching.hpp.html\n\
    #include \"PrefixFunction.hpp\"\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nstruct TextRun {\n\
    \    T symbol;\n    std::uint64_t length;\n    friend bool operator==(const TextRun&,\
    \ const TextRun&) = default;\n};\n\nnamespace run_length_pattern_detail {\ntemplate<class\
    \ T>\nstd::pair<std::vector<TextRun<T>>, std::vector<std::uint64_t>> normalized(std::span<const\
    \ TextRun<T>> input) {\n    std::vector<TextRun<T>> runs;\n    std::vector<std::uint64_t>\
    \ ends{0};\n    for (const auto& r : input) {\n        if (!r.length) continue;\n\
    \        if (r.length > std::numeric_limits<std::uint64_t>::max() - ends.back())\n\
    \            throw std::length_error(\"decoded length too large\");\n        if\
    \ (!runs.empty() && runs.back().symbol == r.symbol) {\n            runs.back().length\
    \ += r.length;\n            ends.back() += r.length;\n        } else {\n     \
    \       runs.push_back(r);\n            ends.push_back(ends.back() + r.length);\n\
    \        }\n    }\n    return {std::move(runs), std::move(ends)};\n}\n} // namespace\
    \ run_length_pattern_detail\n\n// Result consists of inclusive intervals of starting\
    \ positions, in order.\ntemplate<class T>\nstd::vector<std::pair<std::uint64_t,\
    \ std::uint64_t>>\nrun_length_occurrences(std::span<const TextRun<T>> text, std::span<const\
    \ TextRun<T>> pattern) {\n    const auto [t, ends] = run_length_pattern_detail::normalized(text);\n\
    \    const auto [p, pends] = run_length_pattern_detail::normalized(pattern);\n\
    \    if (p.empty()) return {{0, ends.back()}};\n    if (pends.back() > ends.back())\
    \ return {};\n    std::vector<std::pair<std::uint64_t, std::uint64_t>> result;\n\
    \    if (p.size() == 1) {\n        for (std::size_t i = 0; i < t.size(); ++i)\n\
    \            if (t[i].symbol == p[0].symbol && t[i].length >= p[0].length)\n \
    \               result.emplace_back(ends[i], ends[i + 1] - p[0].length);\n   \
    \     return result;\n    }\n    const auto mid = std::span<const TextRun<T>>(p).subspan(1,\
    \ p.size() - 2);\n    for (const auto j : kmp_occurrences(t, mid)) {\n       \
    \ const std::size_t k = j + mid.size();\n        if (j == 0 || k == t.size())\
    \ continue;\n        if (t[j - 1].symbol == p.front().symbol && t[j - 1].length\
    \ >= p.front().length &&\n            t[k].symbol == p.back().symbol && t[k].length\
    \ >= p.back().length) {\n            const auto start = ends[j] - p.front().length;\n\
    \            result.emplace_back(start, start);\n        }\n    }\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: daily/string/RunLengthPatternMatching.hpp
  requiredBy:
  - tests/daily_run_length_index.cpp
  - tests/daily_text_structure.cpp
  - daily/string/RunLengthIndex.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/RunLengthPatternMatching.hpp
layout: document
title: "\u30E9\u30F3\u30EC\u30F3\u30B0\u30B9\u5727\u7E2E\u306E\u307E\u307E\u30D1\u30BF\
  \u30FC\u30F3\u3092\u7167\u5408"
---

## 問題

ランレングス符号化されたテキストとパターンに対して、展開したときに一致する開始位置を求める。
位置が連続する場合は区間のまま返す。

## API

名前空間は `eez::daily`。

- `TextRun<T>{symbol,length}`：同じ記号の連続。長さ0のランは無視し、同じ記号の隣接ランは結合する。
- `run_length_occurrences<T>(text,pattern)`：`span<const TextRun<T>>` を2つ渡す。
  開始位置の集合を、昇順の閉区間 `[first,last]` を表す `vector<pair<uint64_t,uint64_t>>` で返す。位置は0始まり。空パターンは $[0,N]$ に一致する。
- どちらかの展開長が `UINT64_MAX` を超えると `std::length_error`。ちょうど上限なら有効で、空パターンには開始位置を列挙せず $[0,N]$ を1区間で返す。
  2ラン以上のパターンでは、先頭と末尾がテキストランの途中にあってよい。内部ランでは記号とラン長の両方が一致する必要がある。

~~~cpp
#include "daily/string/RunLengthPatternMatching.hpp"
#include <cassert>
int main() {
    using eez::daily::TextRun;
    const TextRun<char> text[]{ {'a', 8}, {'b', 3}}, pat[]{ {'a', 2}};
    const auto a = eez::daily::run_length_occurrences<char>(text, pat);
    assert(a.size() == 1 && a[0].first == 0 && a[0].second == 6);
}
~~~

## 計算量

テキスト・パターンの入力ラン数 $R,P$ に対して時間・空間 $O(R+P)$（両入力が空なら $O(1)$）。展開長には依存しない。
