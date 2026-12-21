---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_toolbox.cpp
    title: tests/daily_text_toolbox.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/ShortestCommonSuperstring.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/ShortestCommonSuperstring.hpp
  bundledCode: "#line 2 \"daily/string/ShortestCommonSuperstring.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ShortestCommonSuperstring.hpp.html\n\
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
    #line 4 \"daily/string/ShortestCommonSuperstring.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <limits>\n#include <span>\n#include <stdexcept>\n#include\
    \ <string>\n#include <string_view>\n#include <utility>\n#line 13 \"daily/string/ShortestCommonSuperstring.hpp\"\
    \n\nnamespace eez::daily {\n\n// One shortest byte string containing all words.\
    \ Equal-length answers need not\n// be lexicographically smallest. At most 18\
    \ words may remain after elimination.\ninline std::string shortest_common_superstring(std::span<const\
    \ std::string_view> words) {\n    const auto scan = [](std::string_view text,\
    \ std::string_view p, const auto& pi) {\n        std::size_t k = 0;\n        for\
    \ (char c : text) {\n            while (k && c != p[k]) k = pi[k - 1];\n     \
    \       if (c == p[k] && ++k == p.size()) return std::pair{true, k};\n       \
    \ }\n        return std::pair{false, k};\n    };\n    std::vector<std::string_view>\
    \ s;\n    std::size_t sum = 0;\n    for (std::size_t i = 0; i < words.size();\
    \ ++i) {\n        if (words[i].empty()) continue;\n        const auto pi = prefix_function(words[i]);\n\
    \        bool redundant = false;\n        for (std::size_t j = 0; j < words.size()\
    \ && !redundant; ++j)\n            if (words[j].size() > words[i].size() ||\n\
    \                (j < i && words[j].size() == words[i].size()))\n            \
    \    redundant = scan(words[j], words[i], pi).first;\n        if (redundant) continue;\n\
    \        if (s.size() == 18 || words[i].size() >= std::size_t(std::numeric_limits<int>::max())\
    \ - sum)\n            throw std::length_error(\"shortest common superstring too\
    \ large\");\n        s.push_back(words[i]);\n        sum += words[i].size();\n\
    \    }\n    if (s.empty()) return {};\n    const unsigned k = unsigned(s.size()),\
    \ full = (1u << k) - 1;\n    std::vector<std::vector<int>> append(k, std::vector<int>(k));\n\
    \    for (unsigned j = 0; j < k; ++j) {\n        const auto pi = prefix_function(s[j]);\n\
    \        for (unsigned i = 0; i < k; ++i)\n            if (i != j) append[i][j]\
    \ = int(s[j].size() - scan(s[i], s[j], pi).second);\n    }\n    constexpr auto\
    \ inf = std::numeric_limits<int>::max();\n    std::vector<int> dp((std::size_t(full)\
    \ + 1) * k, inf);\n    const auto at = [&](unsigned mask, unsigned i) -> int&\
    \ { return dp[std::size_t(mask) * k + i]; };\n    for (unsigned i = 0; i < k;\
    \ ++i) at(1u << i, i) = int(s[i].size());\n    for (unsigned mask = 1; mask <=\
    \ full; ++mask)\n        for (unsigned a = mask; a; a &= a - 1) {\n          \
    \  unsigned i = std::countr_zero(a);\n            for (unsigned b = full ^ mask;\
    \ b; b &= b - 1) {\n                unsigned j = std::countr_zero(b);\n      \
    \          auto& v = at(mask | (1u << j), j);\n                v = std::min(v,\
    \ at(mask, i) + append[i][j]);\n            }\n        }\n    unsigned last =\
    \ 0;\n    for (unsigned i = 1; i < k; ++i)\n        if (at(full, i) < at(full,\
    \ last)) last = i;\n    std::vector<unsigned> path{last};\n    for (unsigned mask\
    \ = full; mask & (mask - 1);) {\n        const auto next = mask ^ (1u << last);\n\
    \        for (unsigned a = next; a; a &= a - 1) {\n            const unsigned\
    \ i = std::countr_zero(a);\n            if (at(next, i) + append[i][last] == at(mask,\
    \ last)) {\n                path.push_back(i);\n                last = i;\n  \
    \              break;\n            }\n        }\n        mask = next;\n    }\n\
    \    std::string result(s[path.back()]);\n    for (unsigned i = unsigned(path.size())\
    \ - 1; i > 0; --i) {\n        const unsigned a = path[i], b = path[i - 1];\n \
    \       result.append(s[b].substr(s[b].size() - append[a][b]));\n    }\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ShortestCommonSuperstring.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ShortestCommonSuperstring.hpp.html\n\
    #include \"PrefixFunction.hpp\"\n#include <algorithm>\n#include <bit>\n#include\
    \ <limits>\n#include <span>\n#include <stdexcept>\n#include <string>\n#include\
    \ <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// One shortest byte string containing all words. Equal-length answers\
    \ need not\n// be lexicographically smallest. At most 18 words may remain after\
    \ elimination.\ninline std::string shortest_common_superstring(std::span<const\
    \ std::string_view> words) {\n    const auto scan = [](std::string_view text,\
    \ std::string_view p, const auto& pi) {\n        std::size_t k = 0;\n        for\
    \ (char c : text) {\n            while (k && c != p[k]) k = pi[k - 1];\n     \
    \       if (c == p[k] && ++k == p.size()) return std::pair{true, k};\n       \
    \ }\n        return std::pair{false, k};\n    };\n    std::vector<std::string_view>\
    \ s;\n    std::size_t sum = 0;\n    for (std::size_t i = 0; i < words.size();\
    \ ++i) {\n        if (words[i].empty()) continue;\n        const auto pi = prefix_function(words[i]);\n\
    \        bool redundant = false;\n        for (std::size_t j = 0; j < words.size()\
    \ && !redundant; ++j)\n            if (words[j].size() > words[i].size() ||\n\
    \                (j < i && words[j].size() == words[i].size()))\n            \
    \    redundant = scan(words[j], words[i], pi).first;\n        if (redundant) continue;\n\
    \        if (s.size() == 18 || words[i].size() >= std::size_t(std::numeric_limits<int>::max())\
    \ - sum)\n            throw std::length_error(\"shortest common superstring too\
    \ large\");\n        s.push_back(words[i]);\n        sum += words[i].size();\n\
    \    }\n    if (s.empty()) return {};\n    const unsigned k = unsigned(s.size()),\
    \ full = (1u << k) - 1;\n    std::vector<std::vector<int>> append(k, std::vector<int>(k));\n\
    \    for (unsigned j = 0; j < k; ++j) {\n        const auto pi = prefix_function(s[j]);\n\
    \        for (unsigned i = 0; i < k; ++i)\n            if (i != j) append[i][j]\
    \ = int(s[j].size() - scan(s[i], s[j], pi).second);\n    }\n    constexpr auto\
    \ inf = std::numeric_limits<int>::max();\n    std::vector<int> dp((std::size_t(full)\
    \ + 1) * k, inf);\n    const auto at = [&](unsigned mask, unsigned i) -> int&\
    \ { return dp[std::size_t(mask) * k + i]; };\n    for (unsigned i = 0; i < k;\
    \ ++i) at(1u << i, i) = int(s[i].size());\n    for (unsigned mask = 1; mask <=\
    \ full; ++mask)\n        for (unsigned a = mask; a; a &= a - 1) {\n          \
    \  unsigned i = std::countr_zero(a);\n            for (unsigned b = full ^ mask;\
    \ b; b &= b - 1) {\n                unsigned j = std::countr_zero(b);\n      \
    \          auto& v = at(mask | (1u << j), j);\n                v = std::min(v,\
    \ at(mask, i) + append[i][j]);\n            }\n        }\n    unsigned last =\
    \ 0;\n    for (unsigned i = 1; i < k; ++i)\n        if (at(full, i) < at(full,\
    \ last)) last = i;\n    std::vector<unsigned> path{last};\n    for (unsigned mask\
    \ = full; mask & (mask - 1);) {\n        const auto next = mask ^ (1u << last);\n\
    \        for (unsigned a = next; a; a &= a - 1) {\n            const unsigned\
    \ i = std::countr_zero(a);\n            if (at(next, i) + append[i][last] == at(mask,\
    \ last)) {\n                path.push_back(i);\n                last = i;\n  \
    \              break;\n            }\n        }\n        mask = next;\n    }\n\
    \    std::string result(s[path.back()]);\n    for (unsigned i = unsigned(path.size())\
    \ - 1; i > 0; --i) {\n        const unsigned a = path[i], b = path[i - 1];\n \
    \       result.append(s[b].substr(s[b].size() - append[a][b]));\n    }\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: daily/string/ShortestCommonSuperstring.hpp
  requiredBy:
  - tests/daily_text_toolbox.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/ShortestCommonSuperstring.hpp
layout: document
title: "\u6700\u77ED\u5171\u901A\u8D85\u6587\u5B57\u5217"
---

## 問題

文字列の集合に対して、すべてを連続部分文字列として含む最短のバイト列を1つ求める。

## API

名前空間は `eez::daily`。

- `shortest_common_superstring(words)`：`span<const string_view>` の各要素を含む最短解を返す。同じ長さの解の中で辞書順最小とは限らない。
- 空文字列・重複・他の入力に含まれる文字列は除く。残り $K$ が $18$ を超えるか、残りの総長が `INT_MAX` 以上になると `std::length_error`。上限は元の入力数ではなく、除外後にかかる。空集合または空文字列のみなら空文字列を返す。

~~~cpp
#include "daily/string/ShortestCommonSuperstring.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view words[]{"abc", "cde", "bc", "abc"};
    assert(eez::daily::shortest_common_superstring(words) == "abcde");
}
~~~

## 計算量

入力数 $W$、総長 $L$ に対して時間 $O(W(L+1)+K^2 2^K)$。$L$ は除外前の総長。入力数 $W=0$ では定数時間。
追加空間は $O(L+K2^K)$。
