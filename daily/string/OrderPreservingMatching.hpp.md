---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_indices.cpp
    title: tests/daily_text_indices.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/OrderPreservingMatching.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/OrderPreservingMatching.hpp
  bundledCode: "#line 2 \"daily/string/OrderPreservingMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/OrderPreservingMatching.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <iterator>\n#include <numeric>\n\
    #include <set>\n#include <vector>\n\nnamespace eez::daily {\n\n// Find windows\
    \ with the same pairwise <, =, > relations as the pattern.\ntemplate<class Text,\
    \ class Pattern, class Compare = std::less<>>\nstd::vector<std::size_t> order_preserving_occurrences(const\
    \ Text& text, const Pattern& pattern,\n                                      \
    \                 Compare cmp = {}) {\n    const std::size_t n = text.size(),\
    \ m = pattern.size();\n    if (!m) {\n        std::vector<std::size_t> out(n +\
    \ 1);\n        std::iota(out.begin(), out.end(), std::size_t{0});\n        return\
    \ out;\n    }\n    if (m > n) return {};\n    struct Bound { std::size_t lower,\
    \ upper, equal; };\n    std::vector<Bound> bounds(m, {m, m, m});\n    const auto\
    \ less_at = [&](std::size_t i, std::size_t j) { return cmp(pattern[i], pattern[j]);\
    \ };\n    std::set<std::size_t, decltype(less_at)> seen(less_at);\n    for (std::size_t\
    \ i = 0; i < m; ++i) {\n        const auto it = seen.lower_bound(i);\n       \
    \ if (it != seen.end() && !less_at(i, *it)) {\n            bounds[i].equal = *it;\n\
    \        } else {\n            if (it != seen.end()) bounds[i].upper = *it;\n\
    \            if (it != seen.begin()) bounds[i].lower = *std::prev(it);\n     \
    \       seen.insert(it, i);\n        }\n    }\n    const auto fits = [&](const\
    \ auto& seq, std::size_t i, std::size_t k) {\n        const auto [lo, hi, eq]\
    \ = bounds[k];\n        const auto start = i - k;\n        if (eq != m) return\
    \ !cmp(seq[i], seq[start + eq]) && !cmp(seq[start + eq], seq[i]);\n        return\
    \ (lo == m || cmp(seq[start + lo], seq[i])) &&\n               (hi == m || cmp(seq[i],\
    \ seq[start + hi]));\n    };\n    std::vector<std::size_t> pi(m), out;\n    for\
    \ (std::size_t i = 1, k = 0; i < m; ++i) {\n        while (k && !fits(pattern,\
    \ i, k)) k = pi[k - 1];\n        if (fits(pattern, i, k)) ++k;\n        pi[i]\
    \ = k;\n    }\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while\
    \ (k && !fits(text, i, k)) k = pi[k - 1];\n        if (fits(text, i, k)) ++k;\n\
    \        if (k == m) {\n            out.push_back(i + 1 - m);\n            k =\
    \ pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/OrderPreservingMatching.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/OrderPreservingMatching.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <iterator>\n#include <numeric>\n\
    #include <set>\n#include <vector>\n\nnamespace eez::daily {\n\n// Find windows\
    \ with the same pairwise <, =, > relations as the pattern.\ntemplate<class Text,\
    \ class Pattern, class Compare = std::less<>>\nstd::vector<std::size_t> order_preserving_occurrences(const\
    \ Text& text, const Pattern& pattern,\n                                      \
    \                 Compare cmp = {}) {\n    const std::size_t n = text.size(),\
    \ m = pattern.size();\n    if (!m) {\n        std::vector<std::size_t> out(n +\
    \ 1);\n        std::iota(out.begin(), out.end(), std::size_t{0});\n        return\
    \ out;\n    }\n    if (m > n) return {};\n    struct Bound { std::size_t lower,\
    \ upper, equal; };\n    std::vector<Bound> bounds(m, {m, m, m});\n    const auto\
    \ less_at = [&](std::size_t i, std::size_t j) { return cmp(pattern[i], pattern[j]);\
    \ };\n    std::set<std::size_t, decltype(less_at)> seen(less_at);\n    for (std::size_t\
    \ i = 0; i < m; ++i) {\n        const auto it = seen.lower_bound(i);\n       \
    \ if (it != seen.end() && !less_at(i, *it)) {\n            bounds[i].equal = *it;\n\
    \        } else {\n            if (it != seen.end()) bounds[i].upper = *it;\n\
    \            if (it != seen.begin()) bounds[i].lower = *std::prev(it);\n     \
    \       seen.insert(it, i);\n        }\n    }\n    const auto fits = [&](const\
    \ auto& seq, std::size_t i, std::size_t k) {\n        const auto [lo, hi, eq]\
    \ = bounds[k];\n        const auto start = i - k;\n        if (eq != m) return\
    \ !cmp(seq[i], seq[start + eq]) && !cmp(seq[start + eq], seq[i]);\n        return\
    \ (lo == m || cmp(seq[start + lo], seq[i])) &&\n               (hi == m || cmp(seq[i],\
    \ seq[start + hi]));\n    };\n    std::vector<std::size_t> pi(m), out;\n    for\
    \ (std::size_t i = 1, k = 0; i < m; ++i) {\n        while (k && !fits(pattern,\
    \ i, k)) k = pi[k - 1];\n        if (fits(pattern, i, k)) ++k;\n        pi[i]\
    \ = k;\n    }\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while\
    \ (k && !fits(text, i, k)) k = pi[k - 1];\n        if (fits(text, i, k)) ++k;\n\
    \        if (k == m) {\n            out.push_back(i + 1 - m);\n            k =\
    \ pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/OrderPreservingMatching.hpp
  requiredBy:
  - tests/daily_text_indices.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/OrderPreservingMatching.hpp
layout: document
title: "\u5927\u5C0F\u95A2\u4FC2\u30FB\u7B49\u53F7\u95A2\u4FC2\u3092\u4FDD\u3064\u9023\
  \u7D9A\u90E8\u5206\u5217\u306E\u7167\u5408"
---

## 問題

列 $T,P$ に対して、$T$ の各長さ $$\lvert P\rvert$$ の連続部分列のうち、任意の2位置間の大小・等しさが $$P$$ と同じものの開始位置を求める。

## API

- `eez::daily::order_preserving_occurrences(text,pattern,cmp=std::less<>{})`：一致する開始位置を0始まり昇順で返す。空パターンは全境界に一致する。
- `size()` と添字アクセスができる列を渡す。比較は列ごとにのみ行い、列をまたぐ比較は不要。
  `cmp` は、それぞれの列の要素型上で厳密弱順序を定める関数とする。両方向が偽の値は同順位。
  同じ記号の出現位置だけを比べ、大小を保つ必要がない場合は `ParameterizedMatching` を使う。

~~~cpp
#include "daily/string/OrderPreservingMatching.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<int> t{8, 2, 3, 2, 7}, p{1, 5, 1};
    const auto hits = eez::daily::order_preserving_occurrences(t, p);
    assert(hits.size() == 1 && hits[0] == 1);
}
~~~

## 計算量

テキスト長 $N$、パターン長 $M$、パターンの値の同値類数 $D$ に対し、$D\ge2$ なら時間 $O(N+M\log D)$、$D\le1$ なら $O(N+M)$。追加空間は出力を除き $O(M)$。
