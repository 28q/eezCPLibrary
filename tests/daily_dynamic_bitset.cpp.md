---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicBitset.hpp
    title: "\u52D5\u7684 bitset\u30FB\u30B7\u30D5\u30C8\u30FB\u5171\u901A\u8981\u7D20\
      \u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ namespace eez::daily\n#line 2 \"tests/daily_dynamic_bitset.cpp\"\n\n#include\
    \ <cassert>\n#include <random>\n#line 6 \"tests/daily_dynamic_bitset.cpp\"\n\n\
    using Bits = eez::daily::DynamicBitset;\nusing Size = std::size_t;\nusing Model\
    \ = std::vector<int>;\n\nstatic void check(const Bits& b, const Model& a) {\n\
    \    const Size n = a.size();\n    assert(b.size() == n && b.empty() == a.empty());\n\
    \    Size ones = 0, last = n;\n    for (Size i = 0; i < n; ++i) {\n        assert(b.test(i)\
    \ == a[i] && b[i] == a[i]);\n        assert(b.find_prev(i) == last);\n       \
    \ if (a[i]) ++ones, last = i;\n    }\n    assert(b.find_last() == last && b.find_prev(n)\
    \ == last);\n    Size next = n;\n    for (Size i = n; i > 0; --i) {\n        assert(b.find_next(i\
    \ - 1) == next);\n        if (a[i - 1]) next = i - 1;\n    }\n    assert(b.find_first()\
    \ == next && b.find_next(n) == n);\n    assert(b.count() == ones && b.count(0,\
    \ n) == ones);\n    assert(b.all() == (ones == n) && b.none() == !ones && b.any()\
    \ == (ones != 0));\n    assert(Bits(b.to_string()) == b);\n}\n\ntemplate<class\
    \ Exception, class F>\nstatic void rejects(F f) {\n    try { f(); } catch (const\
    \ Exception&) { return; }\n    assert(false);\n}\n\nint main() {\n    Bits x(\"\
    10010\");\n    assert(x[1] && !x[0] && x.to_string() == \"10010\");\n    x[0]\
    \ = x[1];\n    x[1] = x[2];\n    x[3].flip();\n    assert(x.to_string() == \"\
    11001\");\n    assert(x != Bits(6));\n    rejects<std::invalid_argument>([] {\
    \ Bits bad(\"10a\"); });\n    rejects<std::invalid_argument>([&] { x |= Bits(6);\
    \ });\n    rejects<std::invalid_argument>([&] { x &= Bits(); });\n    rejects<std::invalid_argument>([&]\
    \ { x ^= Bits(1); });\n    rejects<std::invalid_argument>([&] { x.count_and(Bits(4));\
    \ });\n    rejects<std::out_of_range>([&] { x.set(5); });\n    rejects<std::out_of_range>([&]\
    \ { x.test(5); });\n    rejects<std::out_of_range>([&] { x.count(2, 1); });\n\
    \    rejects<std::out_of_range>([&] { x.count(0, 6); });\n\n    std::mt19937 rng(777);\n\
    \    for (Size n : {0, 1, 2, 63, 64, 65, 127, 128, 129, 191, 257}) {\n       \
    \ Bits b(n), c(n);\n        Model a(n), d(n);\n        check(b, a);\n        check(b.set(),\
    \ Model(n, 1));\n        check(b.flip(), a);\n        for (Size i = 0; i < n;\
    \ ++i) {\n            a[i] = rng() % 2;\n            d[i] = rng() % 2;\n     \
    \       b.set(i, a[i]);\n            c[i] = d[i];\n        }\n        check(b,\
    \ a);\n        Model tmp(n);\n        for (Size i = 0; i < n; ++i) tmp[i] = a[i]\
    \ & d[i];\n        check(b & c, tmp);\n        assert(b.count_and(c) == (b & c).count());\n\
    \        for (Size i = 0; i < n; ++i) tmp[i] = a[i] | d[i];\n        check(b |\
    \ c, tmp);\n        for (Size i = 0; i < n; ++i) tmp[i] = a[i] ^ d[i];\n     \
    \   check(b ^ c, tmp);\n        for (Size i = 0; i < n; ++i) tmp[i] = !a[i];\n\
    \        check(~b, tmp);\n        for (Size l = 0; l <= n; ++l) {\n          \
    \  Size cnt = 0;\n            for (Size r = l; r <= n; ++r) {\n              \
    \  assert(b.count(l, r) == cnt);\n                if (r < n) cnt += a[r];\n  \
    \          }\n        }\n        for (Size k = 0; k <= n + 65; ++k) {\n      \
    \      Model left(n), right(n);\n            for (Size i = k; i < n; ++i) left[i]\
    \ = a[i - k], right[i - k] = a[i];\n            check(b << k, left);\n       \
    \     check(b >> k, right);\n            for (Size i = 0; i < n; ++i) left[i]\
    \ |= a[i], right[i] |= a[i];\n            check(Bits(b).or_shift_left(k), left);\n\
    \            check(Bits(b).or_shift_right(k), right);\n        }\n        assert((b\
    \ << Size(-1)).none() && (b >> Size(-1)).none());\n        check(c ^= c, Model(n));\n\
    \        check(b.reset(), Model(n));\n    }\n\n    Bits b;\n    Model a;\n   \
    \ for (int t = 0; t < 5000; ++t) {\n        const Size n = rng() % 301;\n    \
    \    const bool value = rng() % 2;\n        b.resize(n, value);\n        a.resize(n,\
    \ value);\n        if (n) {\n            const Size i = rng() % n, j = rng() %\
    \ n;\n            b.flip(i).reset(j);\n            a[i] ^= 1;\n            a[j]\
    \ = 0;\n        }\n        check(b, a);\n    }\n    Bits dp(257);\n    dp[0] =\
    \ true;\n    for (int w : {3, 61, 64, 129}) dp.or_shift_left(w);\n    assert(dp[128]\
    \ && dp[193] && !dp[6] && dp.count() == 13);\n}\n"
  code: "#include \"../daily/data-structure/DynamicBitset.hpp\"\n\n#include <cassert>\n\
    #include <random>\n#include <utility>\n\nusing Bits = eez::daily::DynamicBitset;\n\
    using Size = std::size_t;\nusing Model = std::vector<int>;\n\nstatic void check(const\
    \ Bits& b, const Model& a) {\n    const Size n = a.size();\n    assert(b.size()\
    \ == n && b.empty() == a.empty());\n    Size ones = 0, last = n;\n    for (Size\
    \ i = 0; i < n; ++i) {\n        assert(b.test(i) == a[i] && b[i] == a[i]);\n \
    \       assert(b.find_prev(i) == last);\n        if (a[i]) ++ones, last = i;\n\
    \    }\n    assert(b.find_last() == last && b.find_prev(n) == last);\n    Size\
    \ next = n;\n    for (Size i = n; i > 0; --i) {\n        assert(b.find_next(i\
    \ - 1) == next);\n        if (a[i - 1]) next = i - 1;\n    }\n    assert(b.find_first()\
    \ == next && b.find_next(n) == n);\n    assert(b.count() == ones && b.count(0,\
    \ n) == ones);\n    assert(b.all() == (ones == n) && b.none() == !ones && b.any()\
    \ == (ones != 0));\n    assert(Bits(b.to_string()) == b);\n}\n\ntemplate<class\
    \ Exception, class F>\nstatic void rejects(F f) {\n    try { f(); } catch (const\
    \ Exception&) { return; }\n    assert(false);\n}\n\nint main() {\n    Bits x(\"\
    10010\");\n    assert(x[1] && !x[0] && x.to_string() == \"10010\");\n    x[0]\
    \ = x[1];\n    x[1] = x[2];\n    x[3].flip();\n    assert(x.to_string() == \"\
    11001\");\n    assert(x != Bits(6));\n    rejects<std::invalid_argument>([] {\
    \ Bits bad(\"10a\"); });\n    rejects<std::invalid_argument>([&] { x |= Bits(6);\
    \ });\n    rejects<std::invalid_argument>([&] { x &= Bits(); });\n    rejects<std::invalid_argument>([&]\
    \ { x ^= Bits(1); });\n    rejects<std::invalid_argument>([&] { x.count_and(Bits(4));\
    \ });\n    rejects<std::out_of_range>([&] { x.set(5); });\n    rejects<std::out_of_range>([&]\
    \ { x.test(5); });\n    rejects<std::out_of_range>([&] { x.count(2, 1); });\n\
    \    rejects<std::out_of_range>([&] { x.count(0, 6); });\n\n    std::mt19937 rng(777);\n\
    \    for (Size n : {0, 1, 2, 63, 64, 65, 127, 128, 129, 191, 257}) {\n       \
    \ Bits b(n), c(n);\n        Model a(n), d(n);\n        check(b, a);\n        check(b.set(),\
    \ Model(n, 1));\n        check(b.flip(), a);\n        for (Size i = 0; i < n;\
    \ ++i) {\n            a[i] = rng() % 2;\n            d[i] = rng() % 2;\n     \
    \       b.set(i, a[i]);\n            c[i] = d[i];\n        }\n        check(b,\
    \ a);\n        Model tmp(n);\n        for (Size i = 0; i < n; ++i) tmp[i] = a[i]\
    \ & d[i];\n        check(b & c, tmp);\n        assert(b.count_and(c) == (b & c).count());\n\
    \        for (Size i = 0; i < n; ++i) tmp[i] = a[i] | d[i];\n        check(b |\
    \ c, tmp);\n        for (Size i = 0; i < n; ++i) tmp[i] = a[i] ^ d[i];\n     \
    \   check(b ^ c, tmp);\n        for (Size i = 0; i < n; ++i) tmp[i] = !a[i];\n\
    \        check(~b, tmp);\n        for (Size l = 0; l <= n; ++l) {\n          \
    \  Size cnt = 0;\n            for (Size r = l; r <= n; ++r) {\n              \
    \  assert(b.count(l, r) == cnt);\n                if (r < n) cnt += a[r];\n  \
    \          }\n        }\n        for (Size k = 0; k <= n + 65; ++k) {\n      \
    \      Model left(n), right(n);\n            for (Size i = k; i < n; ++i) left[i]\
    \ = a[i - k], right[i - k] = a[i];\n            check(b << k, left);\n       \
    \     check(b >> k, right);\n            for (Size i = 0; i < n; ++i) left[i]\
    \ |= a[i], right[i] |= a[i];\n            check(Bits(b).or_shift_left(k), left);\n\
    \            check(Bits(b).or_shift_right(k), right);\n        }\n        assert((b\
    \ << Size(-1)).none() && (b >> Size(-1)).none());\n        check(c ^= c, Model(n));\n\
    \        check(b.reset(), Model(n));\n    }\n\n    Bits b;\n    Model a;\n   \
    \ for (int t = 0; t < 5000; ++t) {\n        const Size n = rng() % 301;\n    \
    \    const bool value = rng() % 2;\n        b.resize(n, value);\n        a.resize(n,\
    \ value);\n        if (n) {\n            const Size i = rng() % n, j = rng() %\
    \ n;\n            b.flip(i).reset(j);\n            a[i] ^= 1;\n            a[j]\
    \ = 0;\n        }\n        check(b, a);\n    }\n    Bits dp(257);\n    dp[0] =\
    \ true;\n    for (int w : {3, 61, 64, 129}) dp.or_shift_left(w);\n    assert(dp[128]\
    \ && dp[193] && !dp[6] && dp.count() == 13);\n}\n"
  dependsOn:
  - daily/data-structure/DynamicBitset.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_bitset.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_bitset.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_bitset.cpp
- /library/tests/daily_dynamic_bitset.cpp.html
title: tests/daily_dynamic_bitset.cpp
---
