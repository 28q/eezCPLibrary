---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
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
    - https://28q.github.io/eezCPLibrary/daily/string/PrefixBorderIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/PrefixBorderIndex.hpp
  bundledCode: "#line 2 \"daily/string/PrefixBorderIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixBorderIndex.hpp.html\n\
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
    #line 4 \"daily/string/PrefixBorderIndex.hpp\"\n#include <bit>\n#line 6 \"daily/string/PrefixBorderIndex.hpp\"\
    \n#include <limits>\n#include <stdexcept>\n#include <utility>\n#line 10 \"daily/string/PrefixBorderIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nclass PrefixBorderIndex {\n    std::vector<std::vector<std::size_t>>\
    \ up_;\n    std::vector<std::size_t> depth_, occurrences_;\n    void check(std::size_t\
    \ n) const {\n        if (n >= depth_.size()) throw std::out_of_range(\"prefix\
    \ length outside text\");\n    }\n    std::size_t climb(std::size_t n, std::size_t\
    \ k) const {\n        for (unsigned bit = 0; k; k >>= 1, ++bit)\n            if\
    \ (k & 1) n = up_[bit][n];\n        return n;\n    }\npublic:\n    template<class\
    \ Sequence>\n    explicit PrefixBorderIndex(const Sequence& s) {\n        const\
    \ std::size_t n = s.size();\n        if (n == std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"prefix index too large\");\n        const auto pi\
    \ = prefix_function(s);\n        depth_.assign(n + 1, 0);\n        occurrences_.assign(n\
    \ + 1, 1);\n        std::vector<std::size_t> par(n + 1);\n        for (std::size_t\
    \ i = 1; i <= n; ++i) {\n            par[i] = pi[i - 1];\n            depth_[i]\
    \ = depth_[par[i]] + 1;\n        }\n        for (std::size_t i = n; i > 0; --i)\
    \ occurrences_[par[i]] += occurrences_[i];\n        up_.push_back(std::move(par));\n\
    \        for (int b = 1; b < std::bit_width(n); ++b) {\n            const auto&\
    \ prev = up_.back();\n            std::vector<std::size_t> next(n + 1);\n    \
    \        for (std::size_t i = 0; i <= n; ++i) next[i] = prev[prev[i]];\n     \
    \       up_.push_back(std::move(next));\n        }\n    }\n    std::size_t proper_border(std::size_t\
    \ n) const { check(n); return up_[0][n]; }\n    // The trivial full and empty\
    \ borders are both included (one for empty text).\n    std::size_t border_count(std::size_t\
    \ n) const { check(n); return depth_[n] + 1; }\n    std::size_t kth_border(std::size_t\
    \ n, std::size_t k) const {\n        check(n);\n        if (k > depth_[n]) throw\
    \ std::out_of_range(\"border rank outside prefix\");\n        return climb(n,\
    \ k);\n    }\n    std::size_t occurrences(std::size_t n) const { check(n); return\
    \ occurrences_[n]; }\n    std::size_t common_border(std::size_t n, std::size_t\
    \ m) const {\n        check(n); check(m);\n        if (depth_[n] < depth_[m])\
    \ std::swap(n, m);\n        n = climb(n, depth_[n] - depth_[m]);\n        if (n\
    \ == m) return n;\n        for (std::size_t k = up_.size(); k > 0; --k)\n    \
    \        if (up_[k - 1][n] != up_[k - 1][m]) {\n                n = up_[k - 1][n];\n\
    \                m = up_[k - 1][m];\n            }\n        return up_[0][n];\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PrefixBorderIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/PrefixBorderIndex.hpp.html\n\
    #include \"PrefixFunction.hpp\"\n#include <bit>\n#include <cstddef>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nclass PrefixBorderIndex {\n    std::vector<std::vector<std::size_t>>\
    \ up_;\n    std::vector<std::size_t> depth_, occurrences_;\n    void check(std::size_t\
    \ n) const {\n        if (n >= depth_.size()) throw std::out_of_range(\"prefix\
    \ length outside text\");\n    }\n    std::size_t climb(std::size_t n, std::size_t\
    \ k) const {\n        for (unsigned bit = 0; k; k >>= 1, ++bit)\n            if\
    \ (k & 1) n = up_[bit][n];\n        return n;\n    }\npublic:\n    template<class\
    \ Sequence>\n    explicit PrefixBorderIndex(const Sequence& s) {\n        const\
    \ std::size_t n = s.size();\n        if (n == std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"prefix index too large\");\n        const auto pi\
    \ = prefix_function(s);\n        depth_.assign(n + 1, 0);\n        occurrences_.assign(n\
    \ + 1, 1);\n        std::vector<std::size_t> par(n + 1);\n        for (std::size_t\
    \ i = 1; i <= n; ++i) {\n            par[i] = pi[i - 1];\n            depth_[i]\
    \ = depth_[par[i]] + 1;\n        }\n        for (std::size_t i = n; i > 0; --i)\
    \ occurrences_[par[i]] += occurrences_[i];\n        up_.push_back(std::move(par));\n\
    \        for (int b = 1; b < std::bit_width(n); ++b) {\n            const auto&\
    \ prev = up_.back();\n            std::vector<std::size_t> next(n + 1);\n    \
    \        for (std::size_t i = 0; i <= n; ++i) next[i] = prev[prev[i]];\n     \
    \       up_.push_back(std::move(next));\n        }\n    }\n    std::size_t proper_border(std::size_t\
    \ n) const { check(n); return up_[0][n]; }\n    // The trivial full and empty\
    \ borders are both included (one for empty text).\n    std::size_t border_count(std::size_t\
    \ n) const { check(n); return depth_[n] + 1; }\n    std::size_t kth_border(std::size_t\
    \ n, std::size_t k) const {\n        check(n);\n        if (k > depth_[n]) throw\
    \ std::out_of_range(\"border rank outside prefix\");\n        return climb(n,\
    \ k);\n    }\n    std::size_t occurrences(std::size_t n) const { check(n); return\
    \ occurrences_[n]; }\n    std::size_t common_border(std::size_t n, std::size_t\
    \ m) const {\n        check(n); check(m);\n        if (depth_[n] < depth_[m])\
    \ std::swap(n, m);\n        n = climb(n, depth_[n] - depth_[m]);\n        if (n\
    \ == m) return n;\n        for (std::size_t k = up_.size(); k > 0; --k)\n    \
    \        if (up_[k - 1][n] != up_[k - 1][m]) {\n                n = up_[k - 1][n];\n\
    \                m = up_[k - 1][m];\n            }\n        return up_[0][n];\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: daily/string/PrefixBorderIndex.hpp
  requiredBy:
  - tests/daily_text_structure.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/PrefixBorderIndex.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u3069\u3046\u3057\u306E\u5171\u901A\u30DC\u30FC\u30C0\u30FC\
  \u3068\u51FA\u73FE\u56DE\u6570"
---

## 問題

固定列 $S$ の各接頭辞に対して、先頭と末尾の両方に一致する長さ（ボーダー）を扱う。
指定順位のボーダー、2接頭辞に共通する最大ボーダー、接頭辞の $S$ 全体での出現数を求める。

## API

名前空間は `eez::daily`。

- `PrefixBorderIndex(s)`：`size()`、添字アクセス、等値比較ができる列を前処理する。元の列への参照は保持しない。
- `border_count(n)`、`kth_border(n,k)`：長さ $n$ の接頭辞のボーダーの個数と、長さ降順の $k$ 番目（0始まり）。全長と空を含む。長さ0の接頭辞では両者が同じなので、空のボーダー1つだけ。順位または接頭辞長が範囲外なら `std::out_of_range`。
- `common_border(n,m)`：2接頭辞に共通する最大ボーダーの長さ。片方の接頭辞そのものでもよい。
- `proper_border(n)`：全長を除いた最大ボーダー。 $n=0$ なら $0$。 `occurrences(n)`：元の列全体のどの位置にその接頭辞が現れるかを数える。各開始位置を別々に数え、出現同士が重なってもよい。 $n=0$ なら $$\lvert S\rvert+1$$。

~~~cpp
#include "daily/string/PrefixBorderIndex.hpp"
#include <cassert>
#include <string_view>
int main() {
    const eez::daily::PrefixBorderIndex idx(std::string_view("ababa"));
    assert(idx.common_border(3, 5) == 3 && idx.kth_border(5, 2) == 1);
    assert(idx.occurrences(1) == 3);
}
~~~

## 計算量

構築は長さ $N$ に対して時間・空間 $O(N\log N)$。 $N\le1$ の場合は定数時間。
順位選択・共通ボーダーは各 $O(\log N)$（$N\le1$ では定数）、個数・真の最大ボーダー・出現数は各 $O(1)$。
