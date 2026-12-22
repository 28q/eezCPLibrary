---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/alignment_hamming_binary.cpp
    title: benchmarks/alignment_hamming_binary.cpp
  - icon: ':warning:'
    path: tests/daily_text_cover_and_fuzzy.cpp
    title: tests/daily_text_cover_and_fuzzy.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/PackedBinaryHamming.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/PackedBinaryHamming.hpp
  bundledCode: "#line 2 \"daily/string/PackedBinaryHamming.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PackedBinaryHamming.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass PackedBinaryHamming {\n    using U = std::uint64_t;\n\
    \    std::size_t n_;\n    std::vector<U> a_;\n    void check(std::size_t p, std::size_t\
    \ len) const {\n        if (p > n_ || len > n_ - p) throw std::out_of_range(\"\
    packed binary substring\");\n    }\n    U block(std::size_t p) const {\n     \
    \   const std::size_t i = p / 64;\n        const auto offset = p % 64;\n     \
    \   const auto hi = offset && i + 1 < a_.size() ? a_[i + 1] << (64 - offset) :\
    \ U{0};\n        return (a_[i] >> offset) | hi;\n    }\n    template<class Visit>\n\
    \    void scan(std::size_t l, const PackedBinaryHamming& other, std::size_t r,\
    \ std::size_t len,\n              Visit visit) const {\n        check(l, len);\n\
    \        other.check(r, len);\n        for (std::size_t at = 0; at < len;) {\n\
    \            const std::size_t take = std::min<std::size_t>(len - at, 64);\n \
    \           U diff = block(l + at) ^ other.block(r + at);\n            if (take\
    \ != 64) diff &= (U{1} << take) - 1;\n            if (diff && !visit(at, diff))\
    \ return;\n            at += take;\n        }\n    }\npublic:\n    explicit PackedBinaryHamming(std::size_t\
    \ n, bool bit = false)\n        : n_(n), a_(n / 64 + (n % 64 != 0), bit ? ~U{0}\
    \ : U{0}) {}\n    explicit PackedBinaryHamming(std::string_view s) : PackedBinaryHamming(s.size())\
    \ {\n        for (std::size_t i = 0; i < s.size(); ++i)\n            if (s[i]\
    \ == '1') set(i, true);\n            else if (s[i] != '0') throw std::invalid_argument(\"\
    expected binary digit\");\n    }\n    std::size_t size() const { return n_; }\n\
    \    bool get(std::size_t p) const { check(p, 1); return (a_[p / 64] >> (p % 64))\
    \ & 1; }\n    void set(std::size_t p, bool bit) {\n        check(p, 1);\n    \
    \    U& x = a_[p / 64];\n        const U mask = U{1} << (p % 64);\n        if\
    \ (bit) x |= mask;\n        else x &= ~mask;\n    }\n    void flip(std::size_t\
    \ p) { check(p, 1); a_[p / 64] ^= U{1} << (p % 64); }\n    std::size_t distance(std::size_t\
    \ l, const PackedBinaryHamming& other, std::size_t r,\n                      \
    \   std::size_t len) const {\n        std::size_t sum = 0;\n        scan(l, other,\
    \ r, len, [&](std::size_t, U x) { sum += std::popcount(x); return true; });\n\
    \        return sum;\n    }\n    std::optional<std::size_t> first_mismatch(std::size_t\
    \ l, const PackedBinaryHamming& other,\n                                     \
    \          std::size_t r, std::size_t len) const {\n        std::optional<std::size_t>\
    \ result;\n        scan(l, other, r, len, [&](std::size_t i, U x) { result = i\
    \ + std::countr_zero(x); return false; });\n        return result;\n    }\n  \
    \  std::vector<std::size_t> mismatches(std::size_t l, const PackedBinaryHamming&\
    \ other,\n                                       std::size_t r, std::size_t len)\
    \ const {\n        std::vector<std::size_t> result;\n        scan(l, other, r,\
    \ len, [&](std::size_t i, U x) {\n            while (x) { result.push_back(i +\
    \ std::countr_zero(x)); x &= x - 1; }\n            return true;\n        });\n\
    \        return result;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PackedBinaryHamming.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/PackedBinaryHamming.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass PackedBinaryHamming {\n    using U = std::uint64_t;\n\
    \    std::size_t n_;\n    std::vector<U> a_;\n    void check(std::size_t p, std::size_t\
    \ len) const {\n        if (p > n_ || len > n_ - p) throw std::out_of_range(\"\
    packed binary substring\");\n    }\n    U block(std::size_t p) const {\n     \
    \   const std::size_t i = p / 64;\n        const auto offset = p % 64;\n     \
    \   const auto hi = offset && i + 1 < a_.size() ? a_[i + 1] << (64 - offset) :\
    \ U{0};\n        return (a_[i] >> offset) | hi;\n    }\n    template<class Visit>\n\
    \    void scan(std::size_t l, const PackedBinaryHamming& other, std::size_t r,\
    \ std::size_t len,\n              Visit visit) const {\n        check(l, len);\n\
    \        other.check(r, len);\n        for (std::size_t at = 0; at < len;) {\n\
    \            const std::size_t take = std::min<std::size_t>(len - at, 64);\n \
    \           U diff = block(l + at) ^ other.block(r + at);\n            if (take\
    \ != 64) diff &= (U{1} << take) - 1;\n            if (diff && !visit(at, diff))\
    \ return;\n            at += take;\n        }\n    }\npublic:\n    explicit PackedBinaryHamming(std::size_t\
    \ n, bool bit = false)\n        : n_(n), a_(n / 64 + (n % 64 != 0), bit ? ~U{0}\
    \ : U{0}) {}\n    explicit PackedBinaryHamming(std::string_view s) : PackedBinaryHamming(s.size())\
    \ {\n        for (std::size_t i = 0; i < s.size(); ++i)\n            if (s[i]\
    \ == '1') set(i, true);\n            else if (s[i] != '0') throw std::invalid_argument(\"\
    expected binary digit\");\n    }\n    std::size_t size() const { return n_; }\n\
    \    bool get(std::size_t p) const { check(p, 1); return (a_[p / 64] >> (p % 64))\
    \ & 1; }\n    void set(std::size_t p, bool bit) {\n        check(p, 1);\n    \
    \    U& x = a_[p / 64];\n        const U mask = U{1} << (p % 64);\n        if\
    \ (bit) x |= mask;\n        else x &= ~mask;\n    }\n    void flip(std::size_t\
    \ p) { check(p, 1); a_[p / 64] ^= U{1} << (p % 64); }\n    std::size_t distance(std::size_t\
    \ l, const PackedBinaryHamming& other, std::size_t r,\n                      \
    \   std::size_t len) const {\n        std::size_t sum = 0;\n        scan(l, other,\
    \ r, len, [&](std::size_t, U x) { sum += std::popcount(x); return true; });\n\
    \        return sum;\n    }\n    std::optional<std::size_t> first_mismatch(std::size_t\
    \ l, const PackedBinaryHamming& other,\n                                     \
    \          std::size_t r, std::size_t len) const {\n        std::optional<std::size_t>\
    \ result;\n        scan(l, other, r, len, [&](std::size_t i, U x) { result = i\
    \ + std::countr_zero(x); return false; });\n        return result;\n    }\n  \
    \  std::vector<std::size_t> mismatches(std::size_t l, const PackedBinaryHamming&\
    \ other,\n                                       std::size_t r, std::size_t len)\
    \ const {\n        std::vector<std::size_t> result;\n        scan(l, other, r,\
    \ len, [&](std::size_t i, U x) {\n            while (x) { result.push_back(i +\
    \ std::countr_zero(x)); x &= x - 1; }\n            return true;\n        });\n\
    \        return result;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/PackedBinaryHamming.hpp
  requiredBy:
  - benchmarks/alignment_hamming_binary.cpp
  - tests/daily_text_cover_and_fuzzy.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/PackedBinaryHamming.hpp
layout: document
title: "\u66F4\u65B0\u3067\u304D\u308B\u30D3\u30C3\u30C8\u5217\u306E\u533A\u9593\u30CF\
  \u30DF\u30F3\u30B0\u8DDD\u96E2"
---

## 問題

更新可能な2つのビット列に対して、指定された同じ長さの区間を比較し、異なる位置の個数や添字を求める。
同じ列の2区間を比較してもよい。

## API

- `eez::daily::PackedBinaryHamming(s)`：`'0'`・`'1'` の列で構築。異なるバイトは `std::invalid_argument`。 `PackedBinaryHamming(n,bit=false)` は初期値を揃える。
- `size()` は長さ。`get(i)`、`set(i,bit)`、`flip(i)` は0始まりで1点の読み取り・更新。範囲外は `std::out_of_range`。
- `distance(l,other,r,len)`：この列の位置 $l$ と `other` の位置 $r$ から長さ `len` を比較。両方の区間が各列に収まること。長さ0なら各列の末尾も開始位置として使える。区間が範囲外なら `std::out_of_range`。64の倍数にそろえる必要はない。
- `first_mismatch(l,other,r,len)` と `mismatches(l,other,r,len)`：最初の不一致位置、または全不一致位置。返す位置は区間先頭からの相対添字。最初の不一致がなければ `std::nullopt`。全不一致位置は相対添字の昇順で返す。

~~~cpp
#include "daily/string/PackedBinaryHamming.hpp"
#include <cassert>
int main() {
    eez::daily::PackedBinaryHamming a("10110");
    const eez::daily::PackedBinaryHamming b("00101");
    assert(a.distance(1, b, 0, 4) == 1 && a.first_mismatch(1, b, 0, 4) == 1);
    a.flip(2);
    assert(a.distance(1, b, 0, 4) == 0);
}
~~~

## 計算量

長さ $N$ の列を $O(\lceil N/64\rceil)$ ワードで保持する。点操作は $O(1)$。
比較長 $L>0$ に対し距離と最初の不一致は最悪 $O(\lceil L/64\rceil)$ ワード演算、後者は不一致が見つかればそのワードで終了する。全列挙はこの時間に不一致数を加えたもの。$L=0$ は定数時間。
