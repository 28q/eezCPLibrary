---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_string_matching.cpp
    title: tests/daily_string_matching.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-string/yosupo-wildcard-pattern-matching.test.cpp
    title: verify/verify-yosupo-string/yosupo-wildcard-pattern-matching.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WildcardMatching.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WildcardMatching.hpp
  bundledCode: "#line 2 \"daily/string/WildcardMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WildcardMatching.hpp.html\n\
    #line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
    using usize = std::size_t;\ninline constexpr u32 mod = 998244353;\ninline constexpr\
    \ usize max_size = usize{1} << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n\
    \    constexpr mint() = default;\n    template<std::integral T> requires (sizeof(T)\
    \ <= sizeof(u64))\n    constexpr mint(T v) {\n        if constexpr (std::signed_integral<T>)\
    \ {\n            auto r = static_cast<std::int64_t>(v) % mod;\n            x =\
    \ static_cast<u32>(r < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
    \ % mod);\n    }\n    constexpr u32 val() const { return x; }\n    constexpr mint&\
    \ operator+=(mint b) { x += b.x; if (x >= mod) x -= mod; return *this; }\n   \
    \ constexpr mint& operator-=(mint b) { x += mod - b.x; if (x >= mod) x -= mod;\
    \ return *this; }\n    constexpr mint& operator*=(mint b) { x = static_cast<u32>(u64{x}\
    \ * b.x % mod); return *this; }\n    friend constexpr mint operator+(mint a, mint\
    \ b) { return a += b; }\n    friend constexpr mint operator-(mint a, mint b) {\
    \ return a -= b; }\n    friend constexpr mint operator*(mint a, mint b) { return\
    \ a *= b; }\n    friend constexpr bool operator==(mint, mint) = default;\n   \
    \ constexpr mint operator-() const { return mint{} - *this; }\n    constexpr mint\
    \ pow(u64 n) const {\n        mint a = *this, r = 1;\n        for (; n; n >>=\
    \ 1, a *= a) if (n & 1) r *= a;\n        return r;\n    }\n    constexpr mint\
    \ inv() const {\n        if (!x) throw std::domain_error(\"inverse of zero\");\n\
    \        return pow(mod - 2);\n    }\n};\n\nnamespace detail {\n// DIF forward\
    \ and DIT inverse: internal bit-reversed order, no permutation pass.\ntemplate<bool\
    \ inverse> void transform(std::span<mint> a) {\n    const usize n = a.size();\n\
    \    for (usize len = inverse ? 2 : n; len >= 2 && len <= n; len = inverse ? len\
    \ * 2 : len / 2) {\n        const usize h = len / 2;\n        const mint step\
    \ = mint{3}.pow(inverse ? mod - 1 - (mod - 1) / len : (mod - 1) / len);\n    \
    \    for (usize i = 0; i < n; i += len) {\n            mint w = 1;\n         \
    \   for (usize j = 0; j < h; ++j, w *= step) {\n                const mint x =\
    \ a[i+j], y = a[i+j+h];\n                if constexpr (inverse) {\n          \
    \          a[i+j] = x + y*w; a[i+j+h] = x - y*w;\n                } else {\n \
    \                   a[i+j] = x + y; a[i+j+h] = (x - y)*w;\n                }\n\
    \            }\n        }\n    }\n    if constexpr (inverse) {\n        const\
    \ mint scale = mint{n}.inv();\n        for (auto& x : a) x *= scale;\n    }\n\
    }\n}\n\ninline std::vector<mint> convolution(std::span<const mint> a, std::span<const\
    \ mint> b) {\n    if (a.empty() || b.empty()) return {};\n    if (b.size() > max_size\
    \ || a.size() > max_size - b.size() + 1)\n        throw std::length_error(\"daily\
    \ NTT result exceeds 2^23\");\n    const usize need = a.size() + b.size() - 1;\n\
    \    if (std::min(a.size(), b.size()) <= 32) {\n        std::vector<mint> c(need);\n\
    \        if (a.size() > b.size()) std::swap(a, b);\n        for (usize i = 0;\
    \ i < a.size(); ++i)\n            for (usize j = 0; j < b.size(); ++j) c[i+j]\
    \ += a[i] * b[j];\n        return c;\n    }\n    const usize n = std::bit_ceil(need);\n\
    \    std::vector<mint> x(a.begin(), a.end());\n    x.resize(n);\n    detail::transform<false>(x);\n\
    \    if (a.data() == b.data() && a.size() == b.size()) {\n        for (auto& v\
    \ : x) v *= v;\n    } else {\n        std::vector<mint> y(b.begin(), b.end());\n\
    \        y.resize(n);\n        detail::transform<false>(y);\n        for (usize\
    \ i = 0; i < n; ++i) x[i] *= y[i];\n    }\n    detail::transform<true>(x);\n \
    \   x.resize(need);\n    return x;\n}\n\ninline std::vector<mint> square(std::span<const\
    \ mint> a) { return convolution(a, a); }\n\ntemplate<std::integral T, std::integral\
    \ U>\nrequires (sizeof(T) <= sizeof(u64) && sizeof(U) <= sizeof(u64))\nstd::vector<int>\
    \ convolution_mod(const std::vector<T>& a, const std::vector<U>& b) {\n    const\
    \ auto c = convolution(std::vector<mint>(a.begin(), a.end()),\n              \
    \                 std::vector<mint>(b.begin(), b.end()));\n    std::vector<int>\
    \ out;\n    out.reserve(c.size());\n    for (auto x : c) out.push_back(static_cast<int>(x.val()));\n\
    \    return out;\n}\n}\n#line 5 \"daily/string/WildcardMatching.hpp\"\n#include\
    \ <array>\n#line 9 \"daily/string/WildcardMatching.hpp\"\n#include <string_view>\n\
    #line 11 \"daily/string/WildcardMatching.hpp\"\n\nnamespace eez::daily {\n\nenum\
    \ class WildcardSide { both, pattern_only };\n\n// Returns one bit per possible\
    \ alignment, including all N+1 boundaries for an empty pattern.\ninline std::vector<bool>\
    \ wildcard_matches(std::string_view text, std::string_view pattern,\n        \
    \                                  char wildcard = '?', WildcardSide side = WildcardSide::both)\
    \ {\n    const auto n = text.size(), m = pattern.size();\n    if (!m) return std::vector<bool>(n\
    \ + 1, true);\n    if (m > n) return {};\n    std::vector<bool> answer(n - m +\
    \ 1, true);\n    const auto is_text_wild = [&](char c) { return side == WildcardSide::both\
    \ && c == wildcard; };\n    if (std::min(m, answer.size()) <= 8) {\n        for\
    \ (std::size_t i = 0; i < answer.size(); ++i)\n            for (std::size_t j\
    \ = 0; j < m; ++j)\n                if (pattern[j] != wildcard && !is_text_wild(text[i\
    \ + j]) && text[i + j] != pattern[j]) {\n                    answer[i] = false;\n\
    \                    break;\n                }\n        return answer;\n    }\n\
    \    if (m > ntt998::max_size || n > ntt998::max_size - (m - 1))\n        throw\
    \ std::length_error(\"wildcard convolution is too large\");\n\n    std::array<int,\
    \ 256> code;\n    code.fill(-1);\n    int sigma = 0;\n    const auto encode =\
    \ [&](unsigned char c) {\n        if (code[c] < 0) code[c] = sigma++;\n      \
    \  return code[c];\n    };\n    std::vector<int> a(n), b(m), ak(n), bk(m);\n \
    \   for (std::size_t i = 0; i < n; ++i)\n        if ((ak[i] = !is_text_wild(text[i])))\
    \ a[i] = encode(static_cast<unsigned char>(text[i]));\n    for (std::size_t i\
    \ = 0; i < m; ++i)\n        if ((bk[m - 1 - i] = pattern[i] != wildcard)) b[m\
    \ - 1 - i] = encode(static_cast<unsigned char>(pattern[i]));\n    if (sigma <=\
    \ 1) return answer;\n    const bool a_known = std::all_of(ak.begin(), ak.end(),\
    \ [](int x) { return x != 0; });\n    const bool b_known = std::all_of(bk.begin(),\
    \ bk.end(), [](int x) { return x != 0; });\n    const bool split = std::uint64_t(sigma\
    \ - 1) * (sigma - 1) * m >= ntt998::mod;\n    // Each digit has mismatch score\
    \ at most 15^2*m. Under the NTT size bound and m<=n it is < mod.\n    for (int\
    \ shift = 0; shift <= (split ? 4 : 0); shift += 4) {\n        std::vector<int>\
    \ x(n), y(m), xx(n), yy(m);\n        for (std::size_t i = 0; i < n; ++i) {\n \
    \           x[i] = split ? (a[i] >> shift) & 15 : a[i];\n            xx[i] = x[i]\
    \ * x[i];\n        }\n        for (std::size_t i = 0; i < m; ++i) {\n        \
    \    y[i] = split ? (b[i] >> shift) & 15 : b[i];\n            yy[i] = y[i] * y[i];\n\
    \        }\n        std::vector<std::int64_t> score(answer.size());\n        const\
    \ auto apply = [&](const std::vector<int>& u, const std::vector<int>& v, int mul)\
    \ {\n            const auto c = ntt998::convolution_mod(u, v);\n            for\
    \ (std::size_t i = 0; i < score.size(); ++i) score[i] += std::int64_t(mul) * c[i\
    \ + m - 1];\n        };\n        apply(x, y, -2);\n        if (!b_known) apply(xx,\
    \ bk, 1);\n        else {\n            std::int64_t win = 0;\n            for\
    \ (std::size_t j = 0; j < m; ++j) win += xx[j];\n            for (std::size_t\
    \ i = 0; i < score.size(); ++i) {\n                score[i] += win;\n        \
    \        if (i + 1 < score.size()) win += xx[i + m] - xx[i];\n            }\n\
    \        }\n        if (!a_known) apply(ak, yy, 1);\n        else {\n        \
    \    std::int64_t sum = 0;\n            for (int z : yy) sum += z;\n         \
    \   for (auto& z : score) z += sum;\n        }\n        for (std::size_t i = 0;\
    \ i < score.size(); ++i)\n            answer[i] = answer[i] && score[i] % ntt998::mod\
    \ == 0;\n    }\n    return answer;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WildcardMatching.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WildcardMatching.hpp.html\n\
    #include \"../convolution/ntt998.hpp\"\n#include <algorithm>\n#include <array>\n\
    #include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nenum class WildcardSide { both,\
    \ pattern_only };\n\n// Returns one bit per possible alignment, including all\
    \ N+1 boundaries for an empty pattern.\ninline std::vector<bool> wildcard_matches(std::string_view\
    \ text, std::string_view pattern,\n                                          char\
    \ wildcard = '?', WildcardSide side = WildcardSide::both) {\n    const auto n\
    \ = text.size(), m = pattern.size();\n    if (!m) return std::vector<bool>(n +\
    \ 1, true);\n    if (m > n) return {};\n    std::vector<bool> answer(n - m + 1,\
    \ true);\n    const auto is_text_wild = [&](char c) { return side == WildcardSide::both\
    \ && c == wildcard; };\n    if (std::min(m, answer.size()) <= 8) {\n        for\
    \ (std::size_t i = 0; i < answer.size(); ++i)\n            for (std::size_t j\
    \ = 0; j < m; ++j)\n                if (pattern[j] != wildcard && !is_text_wild(text[i\
    \ + j]) && text[i + j] != pattern[j]) {\n                    answer[i] = false;\n\
    \                    break;\n                }\n        return answer;\n    }\n\
    \    if (m > ntt998::max_size || n > ntt998::max_size - (m - 1))\n        throw\
    \ std::length_error(\"wildcard convolution is too large\");\n\n    std::array<int,\
    \ 256> code;\n    code.fill(-1);\n    int sigma = 0;\n    const auto encode =\
    \ [&](unsigned char c) {\n        if (code[c] < 0) code[c] = sigma++;\n      \
    \  return code[c];\n    };\n    std::vector<int> a(n), b(m), ak(n), bk(m);\n \
    \   for (std::size_t i = 0; i < n; ++i)\n        if ((ak[i] = !is_text_wild(text[i])))\
    \ a[i] = encode(static_cast<unsigned char>(text[i]));\n    for (std::size_t i\
    \ = 0; i < m; ++i)\n        if ((bk[m - 1 - i] = pattern[i] != wildcard)) b[m\
    \ - 1 - i] = encode(static_cast<unsigned char>(pattern[i]));\n    if (sigma <=\
    \ 1) return answer;\n    const bool a_known = std::all_of(ak.begin(), ak.end(),\
    \ [](int x) { return x != 0; });\n    const bool b_known = std::all_of(bk.begin(),\
    \ bk.end(), [](int x) { return x != 0; });\n    const bool split = std::uint64_t(sigma\
    \ - 1) * (sigma - 1) * m >= ntt998::mod;\n    // Each digit has mismatch score\
    \ at most 15^2*m. Under the NTT size bound and m<=n it is < mod.\n    for (int\
    \ shift = 0; shift <= (split ? 4 : 0); shift += 4) {\n        std::vector<int>\
    \ x(n), y(m), xx(n), yy(m);\n        for (std::size_t i = 0; i < n; ++i) {\n \
    \           x[i] = split ? (a[i] >> shift) & 15 : a[i];\n            xx[i] = x[i]\
    \ * x[i];\n        }\n        for (std::size_t i = 0; i < m; ++i) {\n        \
    \    y[i] = split ? (b[i] >> shift) & 15 : b[i];\n            yy[i] = y[i] * y[i];\n\
    \        }\n        std::vector<std::int64_t> score(answer.size());\n        const\
    \ auto apply = [&](const std::vector<int>& u, const std::vector<int>& v, int mul)\
    \ {\n            const auto c = ntt998::convolution_mod(u, v);\n            for\
    \ (std::size_t i = 0; i < score.size(); ++i) score[i] += std::int64_t(mul) * c[i\
    \ + m - 1];\n        };\n        apply(x, y, -2);\n        if (!b_known) apply(xx,\
    \ bk, 1);\n        else {\n            std::int64_t win = 0;\n            for\
    \ (std::size_t j = 0; j < m; ++j) win += xx[j];\n            for (std::size_t\
    \ i = 0; i < score.size(); ++i) {\n                score[i] += win;\n        \
    \        if (i + 1 < score.size()) win += xx[i + m] - xx[i];\n            }\n\
    \        }\n        if (!a_known) apply(ak, yy, 1);\n        else {\n        \
    \    std::int64_t sum = 0;\n            for (int z : yy) sum += z;\n         \
    \   for (auto& z : score) z += sum;\n        }\n        for (std::size_t i = 0;\
    \ i < score.size(); ++i)\n            answer[i] = answer[i] && score[i] % ntt998::mod\
    \ == 0;\n    }\n    return answer;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  isVerificationFile: false
  path: daily/string/WildcardMatching.hpp
  requiredBy:
  - tests/daily_string_matching.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-string/yosupo-wildcard-pattern-matching.test.cpp
documentation_of: daily/string/WildcardMatching.hpp
layout: document
title: "\u30EF\u30A4\u30EB\u30C9\u30AB\u30FC\u30C9\u4ED8\u304D\u306E\u5B8C\u5168\u4E00\
  \u81F4"
---

## 問題

本文 $S$ とパターン $P$ に対して、各開始位置 $i$ で $S[i,i+|P|)$ と $P$ が一致するか求める。
指定したワイルドカードは任意の 1 バイトに一致する。挿入・削除・可変長展開は行わない。

## API

名前空間は `eez::daily`。

- `wildcard_matches(text, pattern, wildcard='?', side=WildcardSide::both)`：テキスト・パターンは `std::string_view`。長さ $N-M+1$（$M\le N$）の `std::vector<bool>` を返し、その添字が開始位置。既定では両入力の指定バイトをワイルドカードとみなす。
- `WildcardSide::pattern_only`：パターンだけでワイルドカードを解釈する。本文に同じバイトがあっても文字として扱う。
- 空パターンは全 $N+1$ 境界に一致し、本文より長いパターンは空の結果を返す。NUL を含む列には長さを明示したビューを渡す。指定したワイルドカードをリテラルに戻すエスケープはない。

~~~cpp
#include "daily/string/WildcardMatching.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((wildcard_matches("a?caxc", "abc") ==
            std::vector<bool>{true, false, false, false}));
    const auto only = wildcard_matches("a?caxc", "abc", '?', WildcardSide::pattern_only);
    assert(!only[0] && !only[3]);
}
~~~

## 計算量

$N=|S|$、$M=|P|$ とする。NTT を使うときの時間は $O((N+M)\log(N+M))$、空間は $O(N+M)$。
通常の積の長さ $N+M-1$ は $2^{23}$ 以下。違反は `std::length_error`。
非空パターンで $M\le N$ の場合、$M$ と開始位置数 $A=N-M+1$ の小さい方が8以下なら直接比較し、時間 $O(AM)$ で NTT 上限は使わない。空パターンの出力は $N+1$ 件で、本文が非空なら $O(N)$ 時間、空なら定数時間。$M>N$ は定数時間。

比較対象の両方が通常文字である位置ごとに、符号の差の二乗を加える。
和が NTT の法未満になるよう、必要なら符号を桁に分ける。それぞれの和が 0 かを判定するため、ハッシュ衝突はない。

## 検証

[Library Checker: Wildcard Pattern Matching](https://judge.yosupo.jp/problem/wildcard_pattern_matching)
