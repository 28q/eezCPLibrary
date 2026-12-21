---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/StaticBitVector.hpp
    title: "\u9759\u7684\u30D3\u30C3\u30C8\u5217\u306E rank / select"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_subarray_xor_ending_index.cpp
    title: tests/daily_subarray_xor_ending_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayXorEndingIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayXorEndingIndex.hpp
  bundledCode: "#line 2 \"daily/algorithm/SubarrayXorEndingIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayXorEndingIndex.hpp.html\n\
    #line 2 \"daily/data-structure/StaticBitVector.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/StaticBitVector.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n\
    #include <cstdint>\n#include <vector>\n\nnamespace eez::daily {\n\nclass StaticBitVector\
    \ {\n    std::size_t n_;\n    std::vector<std::uint64_t> words_;\n    std::vector<std::size_t>\
    \ prefix_;\n\n    static std::uint64_t mask(std::size_t n) {\n        return n\
    \ == 64 ? ~std::uint64_t(0) : (std::uint64_t(1) << n) - 1;\n    }\n\npublic:\n\
    \    explicit StaticBitVector(const std::vector<bool>& bits)\n        : n_(bits.size()),\
    \ words_(n_ / 64 + (n_ % 64 != 0)), prefix_(words_.size() + 1) {\n        for\
    \ (std::size_t i = 0; i < n_; ++i)\n            if (bits[i]) words_[i / 64] |=\
    \ std::uint64_t(1) << (i % 64);\n        for (std::size_t i = 0; i < words_.size();\
    \ ++i)\n            prefix_[i + 1] = prefix_[i] + std::popcount(words_[i]);\n\
    \    }\n\n    std::size_t size() const { return n_; }\n    bool get(std::size_t\
    \ i) const { assert(i < n_); return (words_[i / 64] >> (i % 64)) & 1; }\n\n  \
    \  std::size_t rank(std::size_t r, bool bit = true) const {\n        assert(r\
    \ <= n_);\n        auto ones = prefix_[r / 64];\n        if (r % 64) ones += std::popcount(words_[r\
    \ / 64] & mask(r % 64));\n        return bit ? ones : r - ones;\n    }\n\n   \
    \ std::size_t select(std::size_t k, bool bit = true) const {\n        if (k >=\
    \ rank(n_, bit)) return n_;\n        auto before = [&](std::size_t b) {\n    \
    \        const auto pos = b < words_.size() ? b * 64 : n_;\n            return\
    \ bit ? prefix_[b] : pos - prefix_[b];\n        };\n        std::size_t lo = 0,\
    \ hi = words_.size();\n        while (hi - lo > 1) {\n            const auto m\
    \ = lo + (hi - lo) / 2;\n            if (before(m) <= k) lo = m; else hi = m;\n\
    \        }\n        auto w = bit ? words_[lo] : ~words_[lo] & mask(std::min<std::size_t>(64,\
    \ n_ - lo * 64));\n        for (k -= before(lo); k; --k) w &= w - 1;\n       \
    \ return lo * 64 + std::countr_zero(w);\n    }\n\n    std::size_t next(std::size_t\
    \ i, bool bit = true) const { return select(rank(i, bit), bit); }\n};\n\n} //\
    \ namespace eez::daily\n#line 8 \"daily/algorithm/SubarrayXorEndingIndex.hpp\"\
    \n#include <limits>\n#include <numeric>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <tuple>\n#include <utility>\n#line 16 \"daily/algorithm/SubarrayXorEndingIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nclass SubarrayXorEndingIndex {\npublic:\n    using\
    \ Key = std::uint64_t;\n    struct Witness {\n        Key value;\n        std::size_t\
    \ left, right;\n        friend bool operator==(const Witness&, const Witness&)\
    \ = default;\n    };\n    struct Summary {\n        std::uint64_t count = 0;\n\
    \        std::optional<Witness> minimum, maximum;\n        friend bool operator==(const\
    \ Summary&, const Summary&) = default;\n    };\n\nprivate:\n    using Range =\
    \ std::pair<std::size_t,std::size_t>;\n    struct Level { StaticBitVector bits;\
    \ std::size_t zeros; };\n    std::vector<Key> pref_;\n    std::vector<Level> levels_;\n\
    \    std::vector<std::size_t> ord_;  // stable within each equal prefix XOR\n\
    \    static constexpr auto high = std::numeric_limits<Key>::max();\n    static\
    \ Range starts(std::size_t r, std::size_t min_len, std::size_t max_len) {\n  \
    \      if (min_len > r) return {0,0};\n        return {r-std::min(r,max_len),r-min_len+1};\n\
    \    }\n    void validate(std::size_t r, std::size_t min_len, std::size_t max_len)\
    \ const {\n        if (r > size()) throw std::out_of_range(\"subarray xor end\"\
    );\n        if (!min_len || min_len > max_len) throw std::invalid_argument(\"\
    subarray xor lengths\");\n    }\n    struct Children { Range zero,one; };\n  \
    \  static Children children(const Level& level, Range range) {\n        const\
    \ auto [l,r] = range;\n        const auto a = level.bits.rank(l), b = level.bits.rank(r);\n\
    \        return {{l-a,r-b},{level.zeros+a,level.zeros+b}};\n    }\n    static\
    \ std::size_t length(Range a) { return a.second-a.first; }\n    std::size_t below(Range\
    \ a, Key mask, Key bound) const {\n        if (levels_.size() < 64 && (bound >>\
    \ levels_.size())) return length(a);\n        std::size_t count = 0, bit = levels_.size();\n\
    \        for (const auto& level : levels_) {\n            auto [z,o] = children(level,a);\n\
    \            --bit;\n            if ((mask >> bit)&1) std::swap(z,o);\n      \
    \      if ((bound >> bit)&1) { count += length(z); a = o; }\n            else\
    \ a = z;\n        }\n        return count;\n    }\n    Range ranks(Range a, Key\
    \ mask, Key lo, Key hi) const {\n        const auto low = below(a,mask,lo);\n\
    \        return {low,hi == high ? length(a) : below(a,mask,hi+1)};\n    }\n  \
    \  Witness select(Range a, std::size_t r, std::size_t k, bool descending) const\
    \ {\n        const auto key = pref_[r], mask = descending ? ~key : key;\n    \
    \    auto bit = levels_.size();\n        for (const auto& level : levels_) {\n\
    \            auto [z,o] = children(level,a);\n            if ((mask >> --bit)&1)\
    \ std::swap(z,o);\n            if (k < length(z)) a = z;\n            else { k\
    \ -= length(z); a = o; }\n        }\n        const auto l = ord_[a.first+k];\n\
    \        return {pref_[l]^key,l,r};\n    }\n\npublic:\n    explicit SubarrayXorEndingIndex(std::span<const\
    \ Key> a) {\n        if (a.size() > std::numeric_limits<std::uint32_t>::max()\
    \ ||\n            a.size() == std::numeric_limits<std::size_t>::max())\n     \
    \       throw std::length_error(\"subarray xor array size\");\n        pref_.resize(a.size()+1);\n\
    \        Key all = 0;\n        for (std::size_t i = 0; i < a.size(); ++i) {\n\
    \            pref_[i+1] = pref_[i]^a[i];\n            all |= pref_[i+1];\n   \
    \     }\n        ord_.resize(pref_.size());\n        std::iota(ord_.begin(),ord_.end(),std::size_t{0});\n\
    \        auto width = std::bit_width(all);\n        levels_.reserve(width);\n\
    \        std::vector<bool> bits(ord_.size());\n        std::vector<std::size_t>\
    \ next(ord_.size());\n        while (width != 0) {\n            --width;\n   \
    \         std::size_t zeros = 0;\n            for (std::size_t j = 0; j < ord_.size();\
    \ ++j) {\n                bits[j] = ((pref_[ord_[j]] >> width)&1) != 0;\n    \
    \            zeros += !bits[j];\n            }\n            levels_.push_back({StaticBitVector(bits),zeros});\n\
    \            std::size_t z = 0, o = zeros;\n            for (std::size_t j = 0;\
    \ j < ord_.size(); ++j) next[bits[j] ? o++ : z++] = ord_[j];\n            ord_.swap(next);\n\
    \        }\n    }\n    std::size_t size() const { return pref_.size()-1; }\n\n\
    \    // XOR rank among nonempty windows ending at r, ties by smaller left endpoint.\n\
    \    std::optional<Witness> kth_ending(std::size_t r, std::size_t min_len, std::size_t\
    \ max_len,\n                                      std::size_t k, bool descending\
    \ = false) const {\n        validate(r,min_len,max_len);\n        const auto a\
    \ = starts(r,min_len,max_len);\n        if (k >= length(a)) return std::nullopt;\n\
    \        return select(a,r,k,descending);\n    }\n    std::size_t count_ending(std::size_t\
    \ r, std::size_t min_len, std::size_t max_len,\n                             Key\
    \ lo = 0, Key hi = high) const {\n        validate(r,min_len,max_len);\n     \
    \   if (lo > hi) return 0;\n        return length(ranks(starts(r,min_len,max_len),pref_[r],lo,hi));\n\
    \    }\n    Summary summarize(std::size_t min_len, std::size_t max_len, Key lo\
    \ = 0, Key hi = high) const {\n        validate(0,min_len,max_len);\n        Summary\
    \ ans;\n        if (lo > hi || min_len > size()) return ans;\n        const auto\
    \ first = [](const Witness& x, const Witness& y) {\n            return std::tie(x.left,x.right)\
    \ < std::tie(y.left,y.right);\n        };\n        for (auto r = min_len; r <=\
    \ size(); ++r) {\n            const auto a = starts(r,min_len,max_len);\n    \
    \        const auto [l,h] = ranks(a,pref_[r],lo,hi);\n            if (l == h)\
    \ continue;\n            ans.count += h-l;\n            const auto mn = select(a,r,l,false),\
    \ mx = select(a,r,length(a)-h,true);\n            if (!ans.minimum || mn.value\
    \ < ans.minimum->value ||\n                (mn.value == ans.minimum->value &&\
    \ first(mn,*ans.minimum))) ans.minimum = mn;\n            if (!ans.maximum ||\
    \ mx.value > ans.maximum->value ||\n                (mx.value == ans.maximum->value\
    \ && first(mx,*ans.maximum))) ans.maximum = mx;\n        }\n        return ans;\n\
    \    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayXorEndingIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayXorEndingIndex.hpp.html\n\
    #include \"../data-structure/StaticBitVector.hpp\"\n#include <algorithm>\n#include\
    \ <bit>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass SubarrayXorEndingIndex\
    \ {\npublic:\n    using Key = std::uint64_t;\n    struct Witness {\n        Key\
    \ value;\n        std::size_t left, right;\n        friend bool operator==(const\
    \ Witness&, const Witness&) = default;\n    };\n    struct Summary {\n       \
    \ std::uint64_t count = 0;\n        std::optional<Witness> minimum, maximum;\n\
    \        friend bool operator==(const Summary&, const Summary&) = default;\n \
    \   };\n\nprivate:\n    using Range = std::pair<std::size_t,std::size_t>;\n  \
    \  struct Level { StaticBitVector bits; std::size_t zeros; };\n    std::vector<Key>\
    \ pref_;\n    std::vector<Level> levels_;\n    std::vector<std::size_t> ord_;\
    \  // stable within each equal prefix XOR\n    static constexpr auto high = std::numeric_limits<Key>::max();\n\
    \    static Range starts(std::size_t r, std::size_t min_len, std::size_t max_len)\
    \ {\n        if (min_len > r) return {0,0};\n        return {r-std::min(r,max_len),r-min_len+1};\n\
    \    }\n    void validate(std::size_t r, std::size_t min_len, std::size_t max_len)\
    \ const {\n        if (r > size()) throw std::out_of_range(\"subarray xor end\"\
    );\n        if (!min_len || min_len > max_len) throw std::invalid_argument(\"\
    subarray xor lengths\");\n    }\n    struct Children { Range zero,one; };\n  \
    \  static Children children(const Level& level, Range range) {\n        const\
    \ auto [l,r] = range;\n        const auto a = level.bits.rank(l), b = level.bits.rank(r);\n\
    \        return {{l-a,r-b},{level.zeros+a,level.zeros+b}};\n    }\n    static\
    \ std::size_t length(Range a) { return a.second-a.first; }\n    std::size_t below(Range\
    \ a, Key mask, Key bound) const {\n        if (levels_.size() < 64 && (bound >>\
    \ levels_.size())) return length(a);\n        std::size_t count = 0, bit = levels_.size();\n\
    \        for (const auto& level : levels_) {\n            auto [z,o] = children(level,a);\n\
    \            --bit;\n            if ((mask >> bit)&1) std::swap(z,o);\n      \
    \      if ((bound >> bit)&1) { count += length(z); a = o; }\n            else\
    \ a = z;\n        }\n        return count;\n    }\n    Range ranks(Range a, Key\
    \ mask, Key lo, Key hi) const {\n        const auto low = below(a,mask,lo);\n\
    \        return {low,hi == high ? length(a) : below(a,mask,hi+1)};\n    }\n  \
    \  Witness select(Range a, std::size_t r, std::size_t k, bool descending) const\
    \ {\n        const auto key = pref_[r], mask = descending ? ~key : key;\n    \
    \    auto bit = levels_.size();\n        for (const auto& level : levels_) {\n\
    \            auto [z,o] = children(level,a);\n            if ((mask >> --bit)&1)\
    \ std::swap(z,o);\n            if (k < length(z)) a = z;\n            else { k\
    \ -= length(z); a = o; }\n        }\n        const auto l = ord_[a.first+k];\n\
    \        return {pref_[l]^key,l,r};\n    }\n\npublic:\n    explicit SubarrayXorEndingIndex(std::span<const\
    \ Key> a) {\n        if (a.size() > std::numeric_limits<std::uint32_t>::max()\
    \ ||\n            a.size() == std::numeric_limits<std::size_t>::max())\n     \
    \       throw std::length_error(\"subarray xor array size\");\n        pref_.resize(a.size()+1);\n\
    \        Key all = 0;\n        for (std::size_t i = 0; i < a.size(); ++i) {\n\
    \            pref_[i+1] = pref_[i]^a[i];\n            all |= pref_[i+1];\n   \
    \     }\n        ord_.resize(pref_.size());\n        std::iota(ord_.begin(),ord_.end(),std::size_t{0});\n\
    \        auto width = std::bit_width(all);\n        levels_.reserve(width);\n\
    \        std::vector<bool> bits(ord_.size());\n        std::vector<std::size_t>\
    \ next(ord_.size());\n        while (width != 0) {\n            --width;\n   \
    \         std::size_t zeros = 0;\n            for (std::size_t j = 0; j < ord_.size();\
    \ ++j) {\n                bits[j] = ((pref_[ord_[j]] >> width)&1) != 0;\n    \
    \            zeros += !bits[j];\n            }\n            levels_.push_back({StaticBitVector(bits),zeros});\n\
    \            std::size_t z = 0, o = zeros;\n            for (std::size_t j = 0;\
    \ j < ord_.size(); ++j) next[bits[j] ? o++ : z++] = ord_[j];\n            ord_.swap(next);\n\
    \        }\n    }\n    std::size_t size() const { return pref_.size()-1; }\n\n\
    \    // XOR rank among nonempty windows ending at r, ties by smaller left endpoint.\n\
    \    std::optional<Witness> kth_ending(std::size_t r, std::size_t min_len, std::size_t\
    \ max_len,\n                                      std::size_t k, bool descending\
    \ = false) const {\n        validate(r,min_len,max_len);\n        const auto a\
    \ = starts(r,min_len,max_len);\n        if (k >= length(a)) return std::nullopt;\n\
    \        return select(a,r,k,descending);\n    }\n    std::size_t count_ending(std::size_t\
    \ r, std::size_t min_len, std::size_t max_len,\n                             Key\
    \ lo = 0, Key hi = high) const {\n        validate(r,min_len,max_len);\n     \
    \   if (lo > hi) return 0;\n        return length(ranks(starts(r,min_len,max_len),pref_[r],lo,hi));\n\
    \    }\n    Summary summarize(std::size_t min_len, std::size_t max_len, Key lo\
    \ = 0, Key hi = high) const {\n        validate(0,min_len,max_len);\n        Summary\
    \ ans;\n        if (lo > hi || min_len > size()) return ans;\n        const auto\
    \ first = [](const Witness& x, const Witness& y) {\n            return std::tie(x.left,x.right)\
    \ < std::tie(y.left,y.right);\n        };\n        for (auto r = min_len; r <=\
    \ size(); ++r) {\n            const auto a = starts(r,min_len,max_len);\n    \
    \        const auto [l,h] = ranks(a,pref_[r],lo,hi);\n            if (l == h)\
    \ continue;\n            ans.count += h-l;\n            const auto mn = select(a,r,l,false),\
    \ mx = select(a,r,length(a)-h,true);\n            if (!ans.minimum || mn.value\
    \ < ans.minimum->value ||\n                (mn.value == ans.minimum->value &&\
    \ first(mn,*ans.minimum))) ans.minimum = mn;\n            if (!ans.maximum ||\
    \ mx.value > ans.maximum->value ||\n                (mx.value == ans.maximum->value\
    \ && first(mx,*ans.maximum))) ans.maximum = mx;\n        }\n        return ans;\n\
    \    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/StaticBitVector.hpp
  isVerificationFile: false
  path: daily/algorithm/SubarrayXorEndingIndex.hpp
  requiredBy:
  - tests/daily_subarray_xor_ending_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubarrayXorEndingIndex.hpp
layout: document
title: "\u9577\u3055\u5236\u7D04\u4ED8\u304D\u9023\u7D9A\u533A\u9593\u306E XOR \u9806\
  \u4F4D"
---

符号なし整数列が与えられる。
右端 $r$ と長さの範囲が指定されたとき、連続区間 $[l,r)$ の XOR を値順に並べた第 $k$ 区間、
または XOR が指定範囲に入る区間の個数を求める。

右端を固定せず、全区間に対して個数や最小・最大の XOR を求めることもできる。

## API

- `SubarrayXorEndingIndex(a)`： `uint64_t` の静的な列から構築する。
- `size()`：元の列長。
- `kth_ending(r,min_len,max_len,k,descending)`：右端が $r$、長さが閉区間 `[min_len,max_len]` に入る候補のうち、 $0$ 始まり第 $k$ 区間の `{value,left,right}`。順位がなければ `nullopt`。
- `count_ending(r,min_len,max_len,lo,hi)`：同じ右端・長さ制約で、XOR が閉区間 $[lo,hi]$ に入る区間数。
- `summarize(min_len,max_len,lo,hi)`：すべての右端を対象に、長さ・XOR の両制約を満たす区間数 `count` と、その中の極値 `minimum`、`maximum`。該当なしの場合、両極値は `nullopt`。

順位は既定で XOR の昇順。 `descending=true` で降順。同じ XOR の区間は左端が小さい順。
全体の極値が同値なら、座標の組 $(l,r)$ が辞書順最小のものを返す。
XOR 値域を省略すると `uint64_t` 全域。

$N\le 2^{32}-1$。区間は非空なので `min_len` は $1$ 以上、 `max_len\ge min_len`。
右端 $r$ は $0$ から $N$。範囲外の右端や不正な長さ範囲は例外。
長さの上限が右端を越える分は無視し、XOR の範囲が逆なら空の結果を返す。

## 計算量

$W$ を累積 XOR に必要なビット数（$0\leq W\leq 64$）とする。累積値がすべて $0$ ならレベルを構築しません。
構築 $O((N+1)(W+1))$、一右端の順位・個数照会 $O(W+1)$。
全体集約は、最小長 $A$ に対し $O(1+\max(0,N-A+1)(W+1))$。XOR の値域が逆順なら、引数の検査後に定数時間で空の結果を返す。
領域は $O(N+1+W\lceil(N+1)/64\rceil)$ ワード。

$[l,r)$ の XOR を二つの累積値の XOR として扱う。
左端候補は連続した添字区間なので、ビットベクトルを積んだウェーブレット行列で
累積値と $r$ の累積値との XOR 順位を求められる。

[CSES Maximum Xor Subarray](https://cses.fi/problemset/task/1655/) は、
長さ・XOR の制約なしに全体の最大を求める場合に対応する。
