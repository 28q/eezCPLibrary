---
data:
  _extendedDependsOn: []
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
    - https://28q.github.io/eezCPLibrary/daily/string/ParameterizedMatching.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/ParameterizedMatching.hpp
  bundledCode: "#line 2 \"daily/string/ParameterizedMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ParameterizedMatching.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <map>\n#include <numeric>\n#include\
    \ <span>\n#include <string_view>\n#include <type_traits>\n#include <vector>\n\n\
    namespace eez::daily {\n\nnamespace parameterized_matching_detail {\ninline std::vector<std::size_t>\
    \ previous(std::string_view s) {\n    std::array<std::size_t, 256> pos{};\n  \
    \  std::vector<std::size_t> out(s.size());\n    for (std::size_t i = 0; i < s.size();\
    \ ++i) {\n        auto& p = pos[static_cast<unsigned char>(s[i])];\n        out[i]\
    \ = p ? i + 1 - p : 0;\n        p = i + 1;\n    }\n    return out;\n}\n\ntemplate<class\
    \ T, std::size_t E>\nstd::vector<std::size_t> previous(std::span<T, E> s) {\n\
    \    std::map<std::remove_cv_t<T>, std::size_t> pos;\n    std::vector<std::size_t>\
    \ out(s.size());\n    for (std::size_t i = 0; i < s.size(); ++i) {\n        auto\
    \ [p, is_new] = pos.try_emplace(s[i], i);\n        if (!is_new) {\n          \
    \  out[i] = i - p->second;\n            p->second = i;\n        }\n    }\n   \
    \ return out;\n}\n} // namespace parameterized_matching_detail\n\n// Matches equality\
    \ patterns, not the actual symbol values.\ntemplate<class Text, class Pattern>\n\
    std::vector<std::size_t> parameterized_occurrences(const Text& text, const Pattern&\
    \ pattern) {\n    const std::size_t n = text.size(), m = pattern.size();\n   \
    \ if (!m) {\n        std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(),\
    \ out.end(), std::size_t{0});\n        return out;\n    }\n    if (m > n) return\
    \ {};\n    const auto p = parameterized_matching_detail::previous(pattern);\n\
    \    const auto t = parameterized_matching_detail::previous(text);\n    const\
    \ auto ok = [&](std::size_t k, std::size_t d) {\n        return p[k] == 0 ? (d\
    \ == 0 || d > k) : p[k] == d;\n    };\n    std::vector<std::size_t> pi(m), out;\n\
    \    for (std::size_t i = 1, k = 0; i < m; ++i) {\n        while (k && !ok(k,\
    \ p[i])) k = pi[k - 1];\n        if (ok(k, p[i])) ++k;\n        pi[i] = k;\n \
    \   }\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k && !ok(k,\
    \ t[i])) k = pi[k - 1];\n        if (ok(k, t[i])) ++k;\n        if (k == m) {\n\
    \            out.push_back(i + 1 - m);\n            k = pi[k - 1];\n        }\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ParameterizedMatching.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ParameterizedMatching.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <map>\n#include <numeric>\n#include\
    \ <span>\n#include <string_view>\n#include <type_traits>\n#include <vector>\n\n\
    namespace eez::daily {\n\nnamespace parameterized_matching_detail {\ninline std::vector<std::size_t>\
    \ previous(std::string_view s) {\n    std::array<std::size_t, 256> pos{};\n  \
    \  std::vector<std::size_t> out(s.size());\n    for (std::size_t i = 0; i < s.size();\
    \ ++i) {\n        auto& p = pos[static_cast<unsigned char>(s[i])];\n        out[i]\
    \ = p ? i + 1 - p : 0;\n        p = i + 1;\n    }\n    return out;\n}\n\ntemplate<class\
    \ T, std::size_t E>\nstd::vector<std::size_t> previous(std::span<T, E> s) {\n\
    \    std::map<std::remove_cv_t<T>, std::size_t> pos;\n    std::vector<std::size_t>\
    \ out(s.size());\n    for (std::size_t i = 0; i < s.size(); ++i) {\n        auto\
    \ [p, is_new] = pos.try_emplace(s[i], i);\n        if (!is_new) {\n          \
    \  out[i] = i - p->second;\n            p->second = i;\n        }\n    }\n   \
    \ return out;\n}\n} // namespace parameterized_matching_detail\n\n// Matches equality\
    \ patterns, not the actual symbol values.\ntemplate<class Text, class Pattern>\n\
    std::vector<std::size_t> parameterized_occurrences(const Text& text, const Pattern&\
    \ pattern) {\n    const std::size_t n = text.size(), m = pattern.size();\n   \
    \ if (!m) {\n        std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(),\
    \ out.end(), std::size_t{0});\n        return out;\n    }\n    if (m > n) return\
    \ {};\n    const auto p = parameterized_matching_detail::previous(pattern);\n\
    \    const auto t = parameterized_matching_detail::previous(text);\n    const\
    \ auto ok = [&](std::size_t k, std::size_t d) {\n        return p[k] == 0 ? (d\
    \ == 0 || d > k) : p[k] == d;\n    };\n    std::vector<std::size_t> pi(m), out;\n\
    \    for (std::size_t i = 1, k = 0; i < m; ++i) {\n        while (k && !ok(k,\
    \ p[i])) k = pi[k - 1];\n        if (ok(k, p[i])) ++k;\n        pi[i] = k;\n \
    \   }\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k && !ok(k,\
    \ t[i])) k = pi[k - 1];\n        if (ok(k, t[i])) ++k;\n        if (k == m) {\n\
    \            out.push_back(i + 1 - m);\n            k = pi[k - 1];\n        }\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/ParameterizedMatching.hpp
  requiredBy:
  - tests/daily_text_toolbox.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/ParameterizedMatching.hpp
layout: document
title: "\u8A18\u53F7\u306E\u4E00\u5BFE\u4E00\u7F6E\u63DB\u3067\u4E00\u81F4\u3059\u308B\
  \u9023\u7D9A\u90E8\u5206\u5217\u306E\u7167\u5408"
---

## 問題

列 $T,P$ に対して、$T$ の長さ $$\lvert P\rvert$$ の連続部分列のうち、使われる記号を一対一に置換すると $$P$$ になるものの開始位置をすべて求める。

## API

名前空間は `eez::daily`。

- `parameterized_occurrences(text,pattern)`：一致の開始位置を0始まり昇順で返す。空パターンは全境界に一致する。
- バイト列は `string_view` または `string` を渡す。一般の記号列は`std::span` を渡す。配列や `vector` は `std::span{列}` に変換する。
  各列を別々に `std::less` で比較し、その順序で同値の記号は区別しない。両列で型は異なってよく、列をまたぐ比較は不要。
  対応で記号の大小関係は保たなくてよい。大小も保つ照合には `OrderPreservingMatching` を使う。
- 出現間隔を符号化し、部分列の先頭より前にある前回の出現を無視して照合する。

~~~cpp
#include "daily/string/ParameterizedMatching.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    const auto hits = eez::daily::parameterized_occurrences("abcbcd"sv, "xyx"sv);
    assert(hits.size() == 2 && hits[0] == 1 && hits[1] == 2);
}
~~~

## 計算量

テキスト長 $N$、パターン長 $M$ に対し、バイト列で時間 $O(N+M)$（固定の256種バイト表）。
一般の記号列では異なる記号の種類数 $D\ge2$ で時間 $O((N+M)\log D)$、$D\le1$ で $O(N+M)$。追加空間は $O(N+M)$。
