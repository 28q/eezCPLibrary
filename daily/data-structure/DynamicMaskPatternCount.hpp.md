---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dynamic_mask_pattern_count.cpp
    title: tests/daily_dynamic_mask_pattern_count.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicMaskPatternCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicMaskPatternCount.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicMaskPatternCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicMaskPatternCount.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass DynamicMaskPatternCount {\n\
    \    using Mask = std::uint32_t;\n    using U = std::uint64_t;\npublic:\n    explicit\
    \ DynamicMaskPatternCount(unsigned bits, std::span<const U> frequencies = {})\n\
    \        : bits_(bits), low_bits_(bits/2) {\n        if (bits > 22) throw std::invalid_argument(\"\
    DynamicMaskPatternCount width\");\n        const Mask n = Mask{1} << bits_;\n\
    \        all_ = n-1;\n        low_ = (Mask{1} << low_bits_)-1;\n        high_\
    \ = all_^low_;\n        if (!frequencies.empty() && frequencies.size() != n)\n\
    \            throw std::invalid_argument(\"DynamicMaskPatternCount frequencies\"\
    );\n        for (const U f : frequencies) {\n            if (f > std::numeric_limits<U>::max()-total_)\n\
    \                throw std::overflow_error(\"DynamicMaskPatternCount total\");\n\
    \            total_ += f;\n        }\n        exact_.resize(n);\n        if (!frequencies.empty())\
    \ std::copy(frequencies.begin(),frequencies.end(),exact_.begin());\n        subsets_\
    \ = supersets_ = exact_;\n        if (!total_) return;\n        for (unsigned\
    \ bit = 0; bit < bits_; ++bit) {\n            const Mask b = Mask{1} << bit;\n\
    \            for (Mask i = 0; i < n; i += 2*b)\n                for (Mask mask\
    \ = i; mask < i+b; ++mask) {\n                    if (bit < low_bits_) subsets_[mask+b]\
    \ += subsets_[mask];\n                    else supersets_[mask] += supersets_[mask+b];\n\
    \                }\n        }\n    }\n\n    unsigned bits() const { return bits_;\
    \ }\n    Mask universe_mask() const { return all_; }\n    U size() const { return\
    \ total_; }\n    U frequency(Mask mask) const { check(mask); return exact_[mask];\
    \ }\n\n    void insert(Mask mask,U copies = 1) {\n        check(mask);\n     \
    \   if (copies > std::numeric_limits<U>::max()-total_)\n            throw std::overflow_error(\"\
    DynamicMaskPatternCount total\");\n        if (copies) shift(mask,copies,true);\n\
    \    }\n    bool erase(Mask mask,U copies = 1) {\n        check(mask);\n     \
    \   if (copies > exact_[mask]) return false;\n        if (copies) shift(mask,copies,false);\n\
    \        return true;\n    }\n\n    // Count x with required subset of x and x\
    \ subset of allowed.\n    U count(Mask required,Mask allowed) const {\n      \
    \  check(required); check(allowed);\n        return count_pattern(required,allowed);\n\
    \    }\n\n    U count_subsets(Mask bound) const { return count(0,bound); }\n \
    \   U count_supersets(Mask bound) const { return count(bound,all_); }\n    U count_intersection(Mask\
    \ fixed,Mask value) const {\n        check(fixed); check(value);\n        if (value\
    \ & ~fixed) return 0;\n        return count_pattern(value,all_^(fixed^value));\n\
    \    }\n\n    std::optional<Mask> kth(Mask required,Mask allowed,U rank) const\
    \ {\n        check(required); check(allowed);\n        if (rank >= count_pattern(required,allowed))\
    \ return std::nullopt;\n        for (unsigned bit = bits_; bit != 0;) {\n    \
    \        const Mask b = Mask{1} << --bit;\n            if ((required & b) || !(allowed\
    \ & b)) continue;\n            const U zeros = count_pattern(required,allowed^b);\n\
    \            if (rank < zeros) allowed ^= b;\n            else { rank -= zeros;\
    \ required |= b; }\n        }\n        return required;\n    }\n\nprivate:\n \
    \   unsigned bits_, low_bits_;\n    Mask all_ = 0, low_ = 0, high_ = 0;\n    U\
    \ total_ = 0;\n    std::vector<U> exact_, subsets_, supersets_;\n\n    void check(Mask\
    \ x) const {\n        if (x > all_) throw std::out_of_range(\"DynamicMaskPatternCount\
    \ mask\");\n    }\n\n    template<class F>\n    static void submasks(Mask mask,F\
    \ op) {\n        Mask s = mask;\n        while (true) {\n            op(s);\n\
    \            if (!s) break;\n            s = (s-1)&mask;\n        }\n    }\n\n\
    \    void shift(Mask x,U amount,bool adding) {\n        // When deleting, all\
    \ affected cells contain at least amount copies.\n        const U delta = adding\
    \ ? amount : U{0}-amount;\n        total_ += delta;\n        exact_[x] += delta;\n\
    \        submasks(low_ & ~x,[&](Mask m) { subsets_[x|m] += delta; });\n      \
    \  submasks(high_ & x,[&](Mask m) { supersets_[x^m] += delta; });\n    }\n\n \
    \   U count_pattern(Mask required,Mask allowed) const {\n        if (required\
    \ & ~allowed) return 0;\n        const Mask free = required^allowed;\n       \
    \ if (!free) return exact_[required];\n        const Mask free_low = free&low_,\
    \ free_high = free&high_;\n        const Mask required_low = required&low_;\n\
    \        const Mask forbidden_high = (all_^allowed)&high_;\n        const int\
    \ direct = std::popcount(free),\n            via_subsets = std::popcount(free_high)+std::popcount(required_low),\n\
    \            via_supersets = std::popcount(free_low)+std::popcount(forbidden_high);\n\
    \        U result = 0;\n        // The signed inclusion-exclusion sum is evaluated\
    \ modulo 2^64.\n        // Its final mathematical value is a nonnegative multiplicity\
    \ <= UINT64_MAX.\n        if (direct <= std::min(via_subsets,via_supersets)) {\n\
    \            submasks(free,[&](Mask m) { result += exact_[required|m]; });\n \
    \       } else if (via_subsets <= via_supersets) {\n            submasks(required_low,[&](Mask\
    \ removed) {\n                U term = 0;\n                const Mask bound =\
    \ (allowed&low_)^removed;\n                submasks(free_high,[&](Mask m) { term\
    \ += subsets_[(required&high_)|m|bound]; });\n                if (std::popcount(removed)%2)\
    \ result -= term;\n                else result += term;\n            });\n   \
    \     } else {\n            submasks(forbidden_high,[&](Mask added) {\n      \
    \          U term = 0;\n                const Mask bound = (required&high_)|added;\n\
    \                submasks(free_low,[&](Mask m) { term += supersets_[(required&low_)|m|bound];\
    \ });\n                if (std::popcount(added)%2) result -= term;\n         \
    \       else result += term;\n            });\n        }\n        return result;\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicMaskPatternCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicMaskPatternCount.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass DynamicMaskPatternCount {\n\
    \    using Mask = std::uint32_t;\n    using U = std::uint64_t;\npublic:\n    explicit\
    \ DynamicMaskPatternCount(unsigned bits, std::span<const U> frequencies = {})\n\
    \        : bits_(bits), low_bits_(bits/2) {\n        if (bits > 22) throw std::invalid_argument(\"\
    DynamicMaskPatternCount width\");\n        const Mask n = Mask{1} << bits_;\n\
    \        all_ = n-1;\n        low_ = (Mask{1} << low_bits_)-1;\n        high_\
    \ = all_^low_;\n        if (!frequencies.empty() && frequencies.size() != n)\n\
    \            throw std::invalid_argument(\"DynamicMaskPatternCount frequencies\"\
    );\n        for (const U f : frequencies) {\n            if (f > std::numeric_limits<U>::max()-total_)\n\
    \                throw std::overflow_error(\"DynamicMaskPatternCount total\");\n\
    \            total_ += f;\n        }\n        exact_.resize(n);\n        if (!frequencies.empty())\
    \ std::copy(frequencies.begin(),frequencies.end(),exact_.begin());\n        subsets_\
    \ = supersets_ = exact_;\n        if (!total_) return;\n        for (unsigned\
    \ bit = 0; bit < bits_; ++bit) {\n            const Mask b = Mask{1} << bit;\n\
    \            for (Mask i = 0; i < n; i += 2*b)\n                for (Mask mask\
    \ = i; mask < i+b; ++mask) {\n                    if (bit < low_bits_) subsets_[mask+b]\
    \ += subsets_[mask];\n                    else supersets_[mask] += supersets_[mask+b];\n\
    \                }\n        }\n    }\n\n    unsigned bits() const { return bits_;\
    \ }\n    Mask universe_mask() const { return all_; }\n    U size() const { return\
    \ total_; }\n    U frequency(Mask mask) const { check(mask); return exact_[mask];\
    \ }\n\n    void insert(Mask mask,U copies = 1) {\n        check(mask);\n     \
    \   if (copies > std::numeric_limits<U>::max()-total_)\n            throw std::overflow_error(\"\
    DynamicMaskPatternCount total\");\n        if (copies) shift(mask,copies,true);\n\
    \    }\n    bool erase(Mask mask,U copies = 1) {\n        check(mask);\n     \
    \   if (copies > exact_[mask]) return false;\n        if (copies) shift(mask,copies,false);\n\
    \        return true;\n    }\n\n    // Count x with required subset of x and x\
    \ subset of allowed.\n    U count(Mask required,Mask allowed) const {\n      \
    \  check(required); check(allowed);\n        return count_pattern(required,allowed);\n\
    \    }\n\n    U count_subsets(Mask bound) const { return count(0,bound); }\n \
    \   U count_supersets(Mask bound) const { return count(bound,all_); }\n    U count_intersection(Mask\
    \ fixed,Mask value) const {\n        check(fixed); check(value);\n        if (value\
    \ & ~fixed) return 0;\n        return count_pattern(value,all_^(fixed^value));\n\
    \    }\n\n    std::optional<Mask> kth(Mask required,Mask allowed,U rank) const\
    \ {\n        check(required); check(allowed);\n        if (rank >= count_pattern(required,allowed))\
    \ return std::nullopt;\n        for (unsigned bit = bits_; bit != 0;) {\n    \
    \        const Mask b = Mask{1} << --bit;\n            if ((required & b) || !(allowed\
    \ & b)) continue;\n            const U zeros = count_pattern(required,allowed^b);\n\
    \            if (rank < zeros) allowed ^= b;\n            else { rank -= zeros;\
    \ required |= b; }\n        }\n        return required;\n    }\n\nprivate:\n \
    \   unsigned bits_, low_bits_;\n    Mask all_ = 0, low_ = 0, high_ = 0;\n    U\
    \ total_ = 0;\n    std::vector<U> exact_, subsets_, supersets_;\n\n    void check(Mask\
    \ x) const {\n        if (x > all_) throw std::out_of_range(\"DynamicMaskPatternCount\
    \ mask\");\n    }\n\n    template<class F>\n    static void submasks(Mask mask,F\
    \ op) {\n        Mask s = mask;\n        while (true) {\n            op(s);\n\
    \            if (!s) break;\n            s = (s-1)&mask;\n        }\n    }\n\n\
    \    void shift(Mask x,U amount,bool adding) {\n        // When deleting, all\
    \ affected cells contain at least amount copies.\n        const U delta = adding\
    \ ? amount : U{0}-amount;\n        total_ += delta;\n        exact_[x] += delta;\n\
    \        submasks(low_ & ~x,[&](Mask m) { subsets_[x|m] += delta; });\n      \
    \  submasks(high_ & x,[&](Mask m) { supersets_[x^m] += delta; });\n    }\n\n \
    \   U count_pattern(Mask required,Mask allowed) const {\n        if (required\
    \ & ~allowed) return 0;\n        const Mask free = required^allowed;\n       \
    \ if (!free) return exact_[required];\n        const Mask free_low = free&low_,\
    \ free_high = free&high_;\n        const Mask required_low = required&low_;\n\
    \        const Mask forbidden_high = (all_^allowed)&high_;\n        const int\
    \ direct = std::popcount(free),\n            via_subsets = std::popcount(free_high)+std::popcount(required_low),\n\
    \            via_supersets = std::popcount(free_low)+std::popcount(forbidden_high);\n\
    \        U result = 0;\n        // The signed inclusion-exclusion sum is evaluated\
    \ modulo 2^64.\n        // Its final mathematical value is a nonnegative multiplicity\
    \ <= UINT64_MAX.\n        if (direct <= std::min(via_subsets,via_supersets)) {\n\
    \            submasks(free,[&](Mask m) { result += exact_[required|m]; });\n \
    \       } else if (via_subsets <= via_supersets) {\n            submasks(required_low,[&](Mask\
    \ removed) {\n                U term = 0;\n                const Mask bound =\
    \ (allowed&low_)^removed;\n                submasks(free_high,[&](Mask m) { term\
    \ += subsets_[(required&high_)|m|bound]; });\n                if (std::popcount(removed)%2)\
    \ result -= term;\n                else result += term;\n            });\n   \
    \     } else {\n            submasks(forbidden_high,[&](Mask added) {\n      \
    \          U term = 0;\n                const Mask bound = (required&high_)|added;\n\
    \                submasks(free_low,[&](Mask m) { term += supersets_[(required&low_)|m|bound];\
    \ });\n                if (std::popcount(added)%2) result -= term;\n         \
    \       else result += term;\n            });\n        }\n        return result;\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DynamicMaskPatternCount.hpp
  requiredBy:
  - tests/daily_dynamic_mask_pattern_count.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicMaskPatternCount.hpp
layout: document
title: "\u52D5\u7684\u306A\u30D3\u30C3\u30C8\u30DE\u30B9\u30AF\u591A\u91CD\u96C6\u5408\
  \u306E\u6761\u4EF6\u4ED8\u304D\u500B\u6570\u30FB\u9806\u4F4D"
---

$W$ ビット整数の多重集合と、値の追加・削除が与えられる。
各ビットを必須の $1$、必須の $0$、自由のいずれかに指定し、
条件を満たす要素の個数と、昇順の第 $k$ 値を求める。

例えば、あるマスクの部分マスク・上位マスクの個数や、ビット AND の結果が指定値に等しい要素数を求められる。
数えるのは現在の多重集合の要素であり、要素を複数選ぶ部分集合の数ではない。

## API

- `DynamicMaskPatternCount(W,frequencies={})`： $0\le W\le22$。初期個数表を省略すると空。渡す場合は長さ $2^W$ で、値順に並べる。
- `insert(x,copies=1)`：値 $x$ を追加。総数が `uint64_t` を超える場合は `overflow_error` を送出し、変更しない。
- `erase(x,copies=1)`：指定個数を削除。足りない場合は変更せず `false`。
- `frequency(x)`、 `size()`：指定値の個数と全要素数。 `bits()`、 `universe_mask()`：ビット幅とその全 $1$ マスク。
- `count(required,allowed)`： $\mathrm{required}\subseteq x\subseteq\mathrm{allowed}$ を満たす要素数。
  マスクを集合とみなす。必須ビットが許容されていなければ $0$。
- `count_subsets(x)`、 `count_supersets(x)`： $x$ の部分マスク・上位マスクの要素数。
- `count_intersection(fixed,value)`： $x\mathbin{\&}\mathrm{fixed}=\mathrm{value}$ を満たす要素数。
- `kth(required,allowed,k)`：同条件の値を重複込みで昇順に並べた $0$ 始まり第 $k$ 値。範囲外なら `nullopt`。

マスクの型は `uint32_t` で、 $W$ ビット幅を超えるマスクは使用できない。計数は `uint64_t`。

## 計算量

- 空での構築 $O(2^W)$、初期個数表からの構築 $O((W+1)2^W)$。
- 追加・削除の最悪 $O(2^{\lceil W/2\rceil})$、条件付き個数の最悪 $O(2^{\lfloor W/2\rfloor})$。
- 第 $k$ 値 $O((W+1)2^{\lfloor W/2\rfloor})$。一点の個数・全要素数は $O(1)$。
- 領域 $O(2^W)$。個数表を3個保持するため、幅22で約96 MiBを使う。

ビットを二分し、下位側の部分マスク集計と上位側の上位マスク集計を持つ。
照会では、自由ビットの全列挙・二つの集計表を使った包除から列挙数が最も少ない方法を選ぶ。
更新がなければ、通常の全幅 SOS DP の方が多数の部分マスク・上位マスク照会に適している。

## Verify

[CSES SOS Bit Problem](https://cses.fi/problemset/task/1654/) の三種類の個数は、
部分マスク数、上位マスク数、総数から非交差の個数を引いた値に対応する。
