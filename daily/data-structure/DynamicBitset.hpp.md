---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dynamic_bitset.cpp
    title: tests/daily_dynamic_bitset.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicBitset.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicBitset.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicBitset.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicBitset.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass DynamicBitset {\n    using\
    \ Word = std::uint64_t;\n    using Size = std::size_t;\n    std::vector<Word>\
    \ words_;\n    Size n_ = 0;\n\n    static Size blocks(Size n) { return n / 64\
    \ + (n % 64 != 0); }\n    static Word bit(Size i) { return Word{1} << (i % 64);\
    \ }\n    static Word tail(Size n) { return ~Word{0} >> ((64 - n % 64) % 64); }\n\
    \n    // Unused high bits stay zero, including after shrinking.\n    void trim()\
    \ {\n        if (n_ % 64) words_.back() &= tail(n_);\n    }\n    void check(Size\
    \ i) const {\n        if (i >= n_) throw std::out_of_range(\"DynamicBitset index\"\
    );\n    }\n    void same_size(const DynamicBitset& b) const {\n        if (n_\
    \ != b.n_) throw std::invalid_argument(\"DynamicBitset size mismatch\");\n   \
    \ }\n\n    // Visit destinations before overwriting their sources, even for in-place\
    \ OR.\n    template<bool Left, bool Merge>\n    DynamicBitset& shift(Size k) {\n\
    \        if (!k) return *this;\n        if (k >= n_) {\n            if constexpr\
    \ (!Merge) reset();\n            return *this;\n        }\n        const Size\
    \ q = k / 64, r = k % 64, m = words_.size();\n        auto put = [&](Size i, Word\
    \ x) {\n            if constexpr (Merge) words_[i] |= x;\n            else words_[i]\
    \ = x;\n        };\n        if constexpr (Left) {\n            for (Size i = m;\
    \ i > q;) {\n                --i;\n                Word x = words_[i - q] << r;\n\
    \                if (r && i > q) x |= words_[i - q - 1] >> (64 - r);\n       \
    \         put(i, x);\n            }\n            if constexpr (!Merge) std::fill_n(words_.begin(),\
    \ q, Word{0});\n            trim();\n        } else {\n            for (Size i\
    \ = 0; i < m - q; ++i) {\n                Word x = words_[i + q] >> r;\n     \
    \           if (r && i + q + 1 < m) x |= words_[i + q + 1] << (64 - r);\n    \
    \            put(i, x);\n            }\n            if constexpr (!Merge) std::fill(words_.end()\
    \ - q, words_.end(), Word{0});\n        }\n        return *this;\n    }\n\npublic:\n\
    \    class reference {\n        friend class DynamicBitset;\n        Word& word_;\n\
    \        Word mask_;\n        reference(Word& word, Word mask) : word_(word),\
    \ mask_(mask) {}\n    public:\n        reference(const reference&) = default;\n\
    \        operator bool() const { return (word_ & mask_) != 0; }\n        reference&\
    \ operator=(bool value) {\n            if (value) word_ |= mask_;\n          \
    \  else word_ &= ~mask_;\n            return *this;\n        }\n        reference&\
    \ operator=(const reference& b) { return *this = bool(b); }\n        reference&\
    \ flip() { word_ ^= mask_; return *this; }\n        bool operator~() const { return\
    \ !bool(*this); }\n    };\n\n    DynamicBitset() = default;\n    DynamicBitset(const\
    \ DynamicBitset&) = default;\n    DynamicBitset& operator=(const DynamicBitset&)\
    \ = default;\n    DynamicBitset(DynamicBitset&& b) noexcept : n_(std::exchange(b.n_,\
    \ 0)) {\n        words_.swap(b.words_);\n    }\n    DynamicBitset& operator=(DynamicBitset&&\
    \ b) noexcept {\n        words_.swap(b.words_);\n        std::swap(n_, b.n_);\n\
    \        return *this;\n    }\n    explicit DynamicBitset(Size n, bool value =\
    \ false)\n        : words_(blocks(n), value ? ~Word{0} : 0), n_(n) { trim(); }\n\
    \    explicit DynamicBitset(std::string_view s) : DynamicBitset(s.size()) {\n\
    \        for (Size i = 0; i < n_; ++i) {\n            const char c = s[n_ - 1\
    \ - i];\n            if (c == '1') words_[i / 64] |= bit(i);\n            else\
    \ if (c != '0') throw std::invalid_argument(\"DynamicBitset non-bit\");\n    \
    \    }\n    }\n\n    Size size() const { return n_; }\n    bool empty() const\
    \ { return n_ == 0; }\n    void resize(Size n, bool value = false) {\n       \
    \ words_.resize(blocks(n), value ? ~Word{0} : 0);\n        if (value && n > n_\
    \ && n_ % 64) words_[n_ / 64] |= ~tail(n_);\n        n_ = n;\n        trim();\n\
    \    }\n\n    bool test(Size i) const { check(i); return (words_[i / 64] & bit(i))\
    \ != 0; }\n    bool operator[](Size i) const { return test(i); }\n    reference\
    \ operator[](Size i) { check(i); return {words_[i / 64], bit(i)}; }\n    DynamicBitset&\
    \ set(Size i, bool value = true) { (*this)[i] = value; return *this; }\n    DynamicBitset&\
    \ reset(Size i) { return set(i, false); }\n    DynamicBitset& flip(Size i) { (*this)[i].flip();\
    \ return *this; }\n    DynamicBitset& set() {\n        std::fill(words_.begin(),\
    \ words_.end(), ~Word{0});\n        trim();\n        return *this;\n    }\n  \
    \  DynamicBitset& reset() {\n        std::fill(words_.begin(), words_.end(), Word{0});\n\
    \        return *this;\n    }\n    DynamicBitset& flip() {\n        for (auto&\
    \ w : words_) w = ~w;\n        trim();\n        return *this;\n    }\n\n    bool\
    \ any() const {\n        for (Word w : words_) if (w) return true;\n        return\
    \ false;\n    }\n    bool none() const { return !any(); }\n    bool all() const\
    \ {\n        if (empty()) return true;\n        for (Size i = 0; i + 1 < words_.size();\
    \ ++i)\n            if (words_[i] != ~Word{0}) return false;\n        return words_.back()\
    \ == tail(n_);\n    }\n    Size count() const {\n        Size total = 0;\n   \
    \     for (Word w : words_) total += std::popcount(w);\n        return total;\n\
    \    }\n    Size count(Size l, Size r) const {\n        if (l > r || r > n_) throw\
    \ std::out_of_range(\"DynamicBitset range\");\n        if (l == r) return 0;\n\
    \        const Size a = l / 64, b = (r - 1) / 64;\n        const Word first =\
    \ words_[a] & (~Word{0} << (l % 64));\n        if (a == b) return std::popcount(first\
    \ & tail(r));\n        Size total = std::popcount(first) + std::popcount(words_[b]\
    \ & tail(r));\n        for (Size i = a + 1; i < b; ++i) total += std::popcount(words_[i]);\n\
    \        return total;\n    }\n    Size count_and(const DynamicBitset& b) const\
    \ {\n        same_size(b);\n        Size total = 0;\n        for (Size i = 0;\
    \ i < words_.size(); ++i)\n            total += std::popcount(words_[i] & b.words_[i]);\n\
    \        return total;\n    }\n\n    // All searches return size() on failure.\
    \ next/prev are strict.\n    Size find_first() const {\n        for (Size i =\
    \ 0; i < words_.size(); ++i)\n            if (words_[i]) return 64 * i + std::countr_zero(words_[i]);\n\
    \        return n_;\n    }\n    Size find_next(Size i) const {\n        if (i\
    \ >= n_ || ++i == n_) return n_;\n        Size j = i / 64;\n        Word w = words_[j]\
    \ & (~Word{0} << (i % 64));\n        while (!w && ++j < words_.size()) w = words_[j];\n\
    \        return w ? 64 * j + std::countr_zero(w) : n_;\n    }\n    Size find_prev(Size\
    \ i) const {\n        i = std::min(i, n_);\n        if (!i) return n_;\n     \
    \   Size j = (i - 1) / 64;\n        Word w = words_[j] & tail(i);\n        while\
    \ (!w && j) w = words_[--j];\n        return w ? 64 * j + 63 - std::countl_zero(w)\
    \ : n_;\n    }\n    Size find_last() const { return find_prev(n_); }\n\n    bool\
    \ operator==(const DynamicBitset&) const = default;\n    DynamicBitset& operator&=(const\
    \ DynamicBitset& b) {\n        same_size(b);\n        for (Size i = 0; i < words_.size();\
    \ ++i) words_[i] &= b.words_[i];\n        return *this;\n    }\n    DynamicBitset&\
    \ operator|=(const DynamicBitset& b) {\n        same_size(b);\n        for (Size\
    \ i = 0; i < words_.size(); ++i) words_[i] |= b.words_[i];\n        return *this;\n\
    \    }\n    DynamicBitset& operator^=(const DynamicBitset& b) {\n        same_size(b);\n\
    \        for (Size i = 0; i < words_.size(); ++i) words_[i] ^= b.words_[i];\n\
    \        return *this;\n    }\n    DynamicBitset& operator<<=(Size k) { return\
    \ shift<true, false>(k); }\n    DynamicBitset& operator>>=(Size k) { return shift<false,\
    \ false>(k); }\n    DynamicBitset& or_shift_left(Size k) { return shift<true,\
    \ true>(k); }\n    DynamicBitset& or_shift_right(Size k) { return shift<false,\
    \ true>(k); }\n\n    friend DynamicBitset operator~(DynamicBitset a) { a.flip();\
    \ return a; }\n    friend DynamicBitset operator&(DynamicBitset a, const DynamicBitset&\
    \ b) { a &= b; return a; }\n    friend DynamicBitset operator|(DynamicBitset a,\
    \ const DynamicBitset& b) { a |= b; return a; }\n    friend DynamicBitset operator^(DynamicBitset\
    \ a, const DynamicBitset& b) { a ^= b; return a; }\n    friend DynamicBitset operator<<(DynamicBitset\
    \ a, Size k) { a <<= k; return a; }\n    friend DynamicBitset operator>>(DynamicBitset\
    \ a, Size k) { a >>= k; return a; }\n\n    std::string to_string() const {\n \
    \       std::string s(n_, '0');\n        for (Size i = find_first(); i < n_; i\
    \ = find_next(i)) s[n_ - 1 - i] = '1';\n        return s;\n    }\n};\n\n}  //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicBitset.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicBitset.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass DynamicBitset {\n    using\
    \ Word = std::uint64_t;\n    using Size = std::size_t;\n    std::vector<Word>\
    \ words_;\n    Size n_ = 0;\n\n    static Size blocks(Size n) { return n / 64\
    \ + (n % 64 != 0); }\n    static Word bit(Size i) { return Word{1} << (i % 64);\
    \ }\n    static Word tail(Size n) { return ~Word{0} >> ((64 - n % 64) % 64); }\n\
    \n    // Unused high bits stay zero, including after shrinking.\n    void trim()\
    \ {\n        if (n_ % 64) words_.back() &= tail(n_);\n    }\n    void check(Size\
    \ i) const {\n        if (i >= n_) throw std::out_of_range(\"DynamicBitset index\"\
    );\n    }\n    void same_size(const DynamicBitset& b) const {\n        if (n_\
    \ != b.n_) throw std::invalid_argument(\"DynamicBitset size mismatch\");\n   \
    \ }\n\n    // Visit destinations before overwriting their sources, even for in-place\
    \ OR.\n    template<bool Left, bool Merge>\n    DynamicBitset& shift(Size k) {\n\
    \        if (!k) return *this;\n        if (k >= n_) {\n            if constexpr\
    \ (!Merge) reset();\n            return *this;\n        }\n        const Size\
    \ q = k / 64, r = k % 64, m = words_.size();\n        auto put = [&](Size i, Word\
    \ x) {\n            if constexpr (Merge) words_[i] |= x;\n            else words_[i]\
    \ = x;\n        };\n        if constexpr (Left) {\n            for (Size i = m;\
    \ i > q;) {\n                --i;\n                Word x = words_[i - q] << r;\n\
    \                if (r && i > q) x |= words_[i - q - 1] >> (64 - r);\n       \
    \         put(i, x);\n            }\n            if constexpr (!Merge) std::fill_n(words_.begin(),\
    \ q, Word{0});\n            trim();\n        } else {\n            for (Size i\
    \ = 0; i < m - q; ++i) {\n                Word x = words_[i + q] >> r;\n     \
    \           if (r && i + q + 1 < m) x |= words_[i + q + 1] << (64 - r);\n    \
    \            put(i, x);\n            }\n            if constexpr (!Merge) std::fill(words_.end()\
    \ - q, words_.end(), Word{0});\n        }\n        return *this;\n    }\n\npublic:\n\
    \    class reference {\n        friend class DynamicBitset;\n        Word& word_;\n\
    \        Word mask_;\n        reference(Word& word, Word mask) : word_(word),\
    \ mask_(mask) {}\n    public:\n        reference(const reference&) = default;\n\
    \        operator bool() const { return (word_ & mask_) != 0; }\n        reference&\
    \ operator=(bool value) {\n            if (value) word_ |= mask_;\n          \
    \  else word_ &= ~mask_;\n            return *this;\n        }\n        reference&\
    \ operator=(const reference& b) { return *this = bool(b); }\n        reference&\
    \ flip() { word_ ^= mask_; return *this; }\n        bool operator~() const { return\
    \ !bool(*this); }\n    };\n\n    DynamicBitset() = default;\n    DynamicBitset(const\
    \ DynamicBitset&) = default;\n    DynamicBitset& operator=(const DynamicBitset&)\
    \ = default;\n    DynamicBitset(DynamicBitset&& b) noexcept : n_(std::exchange(b.n_,\
    \ 0)) {\n        words_.swap(b.words_);\n    }\n    DynamicBitset& operator=(DynamicBitset&&\
    \ b) noexcept {\n        words_.swap(b.words_);\n        std::swap(n_, b.n_);\n\
    \        return *this;\n    }\n    explicit DynamicBitset(Size n, bool value =\
    \ false)\n        : words_(blocks(n), value ? ~Word{0} : 0), n_(n) { trim(); }\n\
    \    explicit DynamicBitset(std::string_view s) : DynamicBitset(s.size()) {\n\
    \        for (Size i = 0; i < n_; ++i) {\n            const char c = s[n_ - 1\
    \ - i];\n            if (c == '1') words_[i / 64] |= bit(i);\n            else\
    \ if (c != '0') throw std::invalid_argument(\"DynamicBitset non-bit\");\n    \
    \    }\n    }\n\n    Size size() const { return n_; }\n    bool empty() const\
    \ { return n_ == 0; }\n    void resize(Size n, bool value = false) {\n       \
    \ words_.resize(blocks(n), value ? ~Word{0} : 0);\n        if (value && n > n_\
    \ && n_ % 64) words_[n_ / 64] |= ~tail(n_);\n        n_ = n;\n        trim();\n\
    \    }\n\n    bool test(Size i) const { check(i); return (words_[i / 64] & bit(i))\
    \ != 0; }\n    bool operator[](Size i) const { return test(i); }\n    reference\
    \ operator[](Size i) { check(i); return {words_[i / 64], bit(i)}; }\n    DynamicBitset&\
    \ set(Size i, bool value = true) { (*this)[i] = value; return *this; }\n    DynamicBitset&\
    \ reset(Size i) { return set(i, false); }\n    DynamicBitset& flip(Size i) { (*this)[i].flip();\
    \ return *this; }\n    DynamicBitset& set() {\n        std::fill(words_.begin(),\
    \ words_.end(), ~Word{0});\n        trim();\n        return *this;\n    }\n  \
    \  DynamicBitset& reset() {\n        std::fill(words_.begin(), words_.end(), Word{0});\n\
    \        return *this;\n    }\n    DynamicBitset& flip() {\n        for (auto&\
    \ w : words_) w = ~w;\n        trim();\n        return *this;\n    }\n\n    bool\
    \ any() const {\n        for (Word w : words_) if (w) return true;\n        return\
    \ false;\n    }\n    bool none() const { return !any(); }\n    bool all() const\
    \ {\n        if (empty()) return true;\n        for (Size i = 0; i + 1 < words_.size();\
    \ ++i)\n            if (words_[i] != ~Word{0}) return false;\n        return words_.back()\
    \ == tail(n_);\n    }\n    Size count() const {\n        Size total = 0;\n   \
    \     for (Word w : words_) total += std::popcount(w);\n        return total;\n\
    \    }\n    Size count(Size l, Size r) const {\n        if (l > r || r > n_) throw\
    \ std::out_of_range(\"DynamicBitset range\");\n        if (l == r) return 0;\n\
    \        const Size a = l / 64, b = (r - 1) / 64;\n        const Word first =\
    \ words_[a] & (~Word{0} << (l % 64));\n        if (a == b) return std::popcount(first\
    \ & tail(r));\n        Size total = std::popcount(first) + std::popcount(words_[b]\
    \ & tail(r));\n        for (Size i = a + 1; i < b; ++i) total += std::popcount(words_[i]);\n\
    \        return total;\n    }\n    Size count_and(const DynamicBitset& b) const\
    \ {\n        same_size(b);\n        Size total = 0;\n        for (Size i = 0;\
    \ i < words_.size(); ++i)\n            total += std::popcount(words_[i] & b.words_[i]);\n\
    \        return total;\n    }\n\n    // All searches return size() on failure.\
    \ next/prev are strict.\n    Size find_first() const {\n        for (Size i =\
    \ 0; i < words_.size(); ++i)\n            if (words_[i]) return 64 * i + std::countr_zero(words_[i]);\n\
    \        return n_;\n    }\n    Size find_next(Size i) const {\n        if (i\
    \ >= n_ || ++i == n_) return n_;\n        Size j = i / 64;\n        Word w = words_[j]\
    \ & (~Word{0} << (i % 64));\n        while (!w && ++j < words_.size()) w = words_[j];\n\
    \        return w ? 64 * j + std::countr_zero(w) : n_;\n    }\n    Size find_prev(Size\
    \ i) const {\n        i = std::min(i, n_);\n        if (!i) return n_;\n     \
    \   Size j = (i - 1) / 64;\n        Word w = words_[j] & tail(i);\n        while\
    \ (!w && j) w = words_[--j];\n        return w ? 64 * j + 63 - std::countl_zero(w)\
    \ : n_;\n    }\n    Size find_last() const { return find_prev(n_); }\n\n    bool\
    \ operator==(const DynamicBitset&) const = default;\n    DynamicBitset& operator&=(const\
    \ DynamicBitset& b) {\n        same_size(b);\n        for (Size i = 0; i < words_.size();\
    \ ++i) words_[i] &= b.words_[i];\n        return *this;\n    }\n    DynamicBitset&\
    \ operator|=(const DynamicBitset& b) {\n        same_size(b);\n        for (Size\
    \ i = 0; i < words_.size(); ++i) words_[i] |= b.words_[i];\n        return *this;\n\
    \    }\n    DynamicBitset& operator^=(const DynamicBitset& b) {\n        same_size(b);\n\
    \        for (Size i = 0; i < words_.size(); ++i) words_[i] ^= b.words_[i];\n\
    \        return *this;\n    }\n    DynamicBitset& operator<<=(Size k) { return\
    \ shift<true, false>(k); }\n    DynamicBitset& operator>>=(Size k) { return shift<false,\
    \ false>(k); }\n    DynamicBitset& or_shift_left(Size k) { return shift<true,\
    \ true>(k); }\n    DynamicBitset& or_shift_right(Size k) { return shift<false,\
    \ true>(k); }\n\n    friend DynamicBitset operator~(DynamicBitset a) { a.flip();\
    \ return a; }\n    friend DynamicBitset operator&(DynamicBitset a, const DynamicBitset&\
    \ b) { a &= b; return a; }\n    friend DynamicBitset operator|(DynamicBitset a,\
    \ const DynamicBitset& b) { a |= b; return a; }\n    friend DynamicBitset operator^(DynamicBitset\
    \ a, const DynamicBitset& b) { a ^= b; return a; }\n    friend DynamicBitset operator<<(DynamicBitset\
    \ a, Size k) { a <<= k; return a; }\n    friend DynamicBitset operator>>(DynamicBitset\
    \ a, Size k) { a >>= k; return a; }\n\n    std::string to_string() const {\n \
    \       std::string s(n_, '0');\n        for (Size i = find_first(); i < n_; i\
    \ = find_next(i)) s[n_ - 1 - i] = '1';\n        return s;\n    }\n};\n\n}  //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DynamicBitset.hpp
  requiredBy:
  - tests/daily_dynamic_bitset.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicBitset.hpp
layout: document
title: "\u52D5\u7684 bitset\u30FB\u30B7\u30D5\u30C8\u30FB\u5171\u901A\u8981\u7D20\u6570"
---

実行時に長さが決まるビット列を 64 ビットずつ処理する。
入力から決まる上限までの部分和を管理したり、グラフの隣接集合をまとめて更新したりできる。
途中で長さを変えるときは下位ビットを残す。

## API

`#include "daily/data-structure/DynamicBitset.hpp"` で `eez::daily::DynamicBitset` を使う。

- `DynamicBitset(n, value = false)` は全 $n$ ビットを同じ値で初期化。引数なしなら長さ 0。
  `DynamicBitset(s)` と `to_string()` は 01 文字列と相互変換する。右端が添字 0。
- `size()` は長さ、`empty()` は長さが 0 かを返す。
  `resize(n, value = false)` は新しく増えた部分だけを指定値で埋める。
- `b[i]` で読み書きできる。値を保存するときは `bool x = b[i];` とする。
  非 const の `b[i]` は参照用のオブジェクトで、長さ変更をまたいで保持しない。
- `test(i)` で取得、`set(i, value = true)` で代入、`reset(i)` で 0、`flip(i)` で反転。
  `set()`、`reset()`、`flip()` は全体を更新する。
- `&`、`|`、`^`、`~` は積集合・和集合・対称差・補集合。`<< k` は添字を $k$ 増やし、`>> k` は $k$ 減らす。
  範囲外のビットは捨て、空いた位置を 0 にする。複合代入と `==`、`!=` にも対応する。
- `or_shift_left(k)` は `b |= b << k`、`or_shift_right(k)` は `b |= b >> k` と同じ更新を一時配列なしで行う。
- `count()` は全体、`count(l, r)` は半開区間 $[l,r)$ の 1 の個数。
  `a.count_and(b)` は `(a & b).count()` と同じ値を一時配列なしで返す。
- `any()` は 1 が存在するか、`none()` はすべて 0 か、`all()` はすべて 1 かを返す。
  空なら `none()` と `all()` はともに真。
- `find_first()`、`find_last()` は 1 の最小・最大位置。
  `find_next(i)` は $i$ **より大きい**最小位置、`find_prev(i)` は $i$ **より小さい**最大位置。
  いずれも見つからなければ `size()` を返す。

添字は 0 始まり。点・区間の範囲違反は `std::out_of_range`。
異なる長さの集合間の演算・`count_and` と不正な文字列は `std::invalid_argument`。
等値比較は長さが異なれば偽。シフト量は非負で、長さ以上ならシフト結果はすべて 0。

## 部分和 DP

非負の重みから各要素を高々 1 回選び、和が $S$ になるかを判定する。
更新前のビットだけを読むため、大きい添字から処理する。

```cpp
eez::daily::DynamicBitset dp(S + 1);
dp[0] = true;
for (auto w : weights) dp.or_shift_left(w);
bool possible = dp[S];
```

## 計算量

長さを $N$、ワード数を $W=\lceil N/64\rceil$ とする。

- 長さ取得・空判定・点操作は $O(1)$。全体操作、集合演算、シフト、全体の個数、比較は最悪 $O(W)$。
- 長さ $L$ の区間の個数は $O(\lceil L/64\rceil)$（空なら定数時間）。前後検索は調べたワード数に比例し、
  `find_first()` と `find_next(i)` による全列挙は 1 の個数を $K$ として $O(W+K)$。
- 長さ指定の構築は $O(W)$、文字列変換は $O(N)$。
  `resize` は変更前後のワード数を $$W,W'$$ として最悪 $$O(W+W')$$。同じワード数なら $O(1)$。
- 保持領域は過去の最大ワード数に比例する。複合代入とシフト付き OR の追加領域は $O(1)$。
