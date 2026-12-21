---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_range_add_value_order.cpp
    title: tests/daily_range_add_value_order.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RangeAddValueOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeAddValueOrder.hpp
  bundledCode: "#line 2 \"daily/data-structure/RangeAddValueOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeAddValueOrder.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass RangeAddValueOrder {\n    using U = std::uint64_t;\n    using I =\
    \ std::int64_t;\n    static constexpr U sign = U{1} << 63;\n    static constexpr\
    \ U umax = std::numeric_limits<U>::max();\n    struct Block {\n        std::vector<U>\
    \ keys, sorted;\n        U shift = 0;\n        void sort_keys() {\n          \
    \  std::copy(keys.begin(), keys.end(), sorted.begin());\n            std::sort(sorted.begin(),\
    \ sorted.end());\n        }\n        void push() {\n            for (auto& x :\
    \ keys) x += shift;\n            shift = 0;\n        }\n    };\n    std::size_t\
    \ n_, width_;\n    std::vector<Block> blocks_;\n\n    static U encode(I x) { return\
    \ static_cast<U>(x) + sign; }\n    static I decode(U x) {\n        return x <\
    \ sign ? std::numeric_limits<I>::min() + static_cast<I>(x)\n                 \
    \       : static_cast<I>(x - sign);\n    }\n    static std::size_t default_width(std::size_t\
    \ n) {\n        std::size_t s = 1;\n        while (s < n / s) ++s;\n        return\
    \ s;\n    }\n    void check(std::size_t l, std::size_t r) const {\n        if\
    \ (l > r || r > n_) throw std::out_of_range(\"RangeAddValueOrder range\");\n \
    \   }\n\n    // All actual updates were checked; the translated sorted keys keep\
    \ their order\n    // even when the cumulative (unsigned) block shift wraps around.\n\
    \    template<bool Inclusive>\n    static std::size_t bound(const Block& b, U\
    \ value) {\n        std::size_t lo = 0, hi = b.sorted.size();\n        while (lo\
    \ < hi) {\n            const auto m = lo + (hi - lo) / 2;\n            const U\
    \ x = b.sorted[m] + b.shift;\n            if (x < value || (Inclusive && x ==\
    \ value)) lo = m + 1;\n            else hi = m;\n        }\n        return lo;\n\
    \    }\n\n    template<bool Inclusive>\n    std::size_t count(std::size_t l, std::size_t\
    \ r, U value) const {\n        std::size_t answer = 0;\n        while (l < r)\
    \ {\n            const auto& b = blocks_[l / width_];\n            const auto\
    \ at = l % width_;\n            const auto len = std::min(r - l, b.keys.size()\
    \ - at);\n            if (at == 0 && len == b.keys.size()) answer += bound<Inclusive>(b,\
    \ value);\n            else for (std::size_t j = at; j < at + len; ++j) {\n  \
    \              const U x = b.keys[j] + b.shift;\n                answer += x <\
    \ value || (Inclusive && x == value);\n            }\n            l += len;\n\
    \        }\n        return answer;\n    }\n\npublic:\n    explicit RangeAddValueOrder(const\
    \ std::vector<I>& values, std::size_t block_size = 0)\n        : n_(values.size()),\
    \ width_(block_size ? block_size : default_width(n_)) {\n        for (std::size_t\
    \ l = 0; l < n_;) {\n            const auto len = std::min(n_ - l, width_);\n\
    \            auto& b = blocks_.emplace_back();\n            b.keys.reserve(len);\n\
    \            b.sorted.resize(len);\n            for (std::size_t j = 0; j < len;\
    \ ++j) b.keys.push_back(encode(values[l + j]));\n            b.sort_keys();\n\
    \            l += len;\n        }\n    }\n    std::size_t size() const { return\
    \ n_; }\n    I get(std::size_t i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    RangeAddValueOrder index\");\n        const auto& b = blocks_[i / width_];\n \
    \       return decode(b.keys[i % width_] + b.shift);\n    }\n\n    // If even\
    \ one value would overflow int64_t, leave the whole array unchanged.\n    void\
    \ add(std::size_t l, std::size_t r, I delta) {\n        check(l, r);\n       \
    \ if (delta == 0) return;\n        const U shift = static_cast<U>(delta);\n  \
    \      const auto fits = [delta, shift](U x) {\n            return delta > 0 ?\
    \ x <= umax - shift : x >= U{0} - shift;\n        };\n        for (auto i = l;\
    \ i < r;) {\n            const auto& b = blocks_[i / width_];\n            const\
    \ auto at = i % width_, len = std::min(r - i, b.keys.size() - at);\n         \
    \   if (at == 0 && len == b.keys.size()) {\n                if (!fits((delta >\
    \ 0 ? b.sorted.back() : b.sorted.front()) + b.shift))\n                    throw\
    \ std::overflow_error(\"RangeAddValueOrder overflow\");\n            } else {\n\
    \                for (std::size_t j = at; j < at + len; ++j)\n               \
    \     if (!fits(b.keys[j] + b.shift))\n                        throw std::overflow_error(\"\
    RangeAddValueOrder overflow\");\n            }\n            i += len;\n      \
    \  }\n        while (l < r) {\n            auto& b = blocks_[l / width_];\n  \
    \          const auto at = l % width_, len = std::min(r - l, b.keys.size() - at);\n\
    \            if (at == 0 && len == b.keys.size()) b.shift += shift;\n        \
    \    else {\n                b.push();\n                for (std::size_t j = at;\
    \ j < at + len; ++j) b.keys[j] += shift;\n                b.sort_keys();\n   \
    \         }\n            l += len;\n        }\n    }\n\n    std::size_t count_less(std::size_t\
    \ l, std::size_t r, I value) const {\n        check(l, r);\n        return count<false>(l,\
    \ r, encode(value));\n    }\n\n    std::size_t count_band(std::size_t l, std::size_t\
    \ r, I low, I high) const {\n        check(l, r);\n        if (low > high) return\
    \ 0;\n        return count<true>(l, r, encode(high)) - count<false>(l, r, encode(low));\n\
    \    }\n\n    std::optional<I> kth(std::size_t l, std::size_t r, std::size_t k)\
    \ const {\n        check(l, r);\n        if (k >= r - l) return std::nullopt;\n\
    \        U low = 0, high = umax;\n        while (low < high) {\n            const\
    \ U m = low + (high - low) / 2;\n            if (count<true>(l, r, m) > k) high\
    \ = m;\n            else low = m + 1;\n        }\n        return decode(low);\n\
    \    }\n\n    std::optional<std::size_t> first_in_band(std::size_t l, std::size_t\
    \ r, I low, I high) const {\n        check(l, r);\n        if (low > high) return\
    \ std::nullopt;\n        const U lo = encode(low), hi = encode(high);\n      \
    \  while (l < r) {\n            const auto& b = blocks_[l / width_];\n       \
    \     const auto at = l % width_, len = std::min(r - l, b.keys.size() - at);\n\
    \            if (at != 0 || len != b.keys.size() || bound<false>(b, lo) != bound<true>(b,\
    \ hi))\n                for (std::size_t j = at; j < at + len; ++j) {\n      \
    \              const U x = b.keys[j] + b.shift;\n                    if (lo <=\
    \ x && x <= hi) return l + (j - at);\n                }\n            l += len;\n\
    \        }\n        return std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeAddValueOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RangeAddValueOrder.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass RangeAddValueOrder {\n    using U = std::uint64_t;\n    using I =\
    \ std::int64_t;\n    static constexpr U sign = U{1} << 63;\n    static constexpr\
    \ U umax = std::numeric_limits<U>::max();\n    struct Block {\n        std::vector<U>\
    \ keys, sorted;\n        U shift = 0;\n        void sort_keys() {\n          \
    \  std::copy(keys.begin(), keys.end(), sorted.begin());\n            std::sort(sorted.begin(),\
    \ sorted.end());\n        }\n        void push() {\n            for (auto& x :\
    \ keys) x += shift;\n            shift = 0;\n        }\n    };\n    std::size_t\
    \ n_, width_;\n    std::vector<Block> blocks_;\n\n    static U encode(I x) { return\
    \ static_cast<U>(x) + sign; }\n    static I decode(U x) {\n        return x <\
    \ sign ? std::numeric_limits<I>::min() + static_cast<I>(x)\n                 \
    \       : static_cast<I>(x - sign);\n    }\n    static std::size_t default_width(std::size_t\
    \ n) {\n        std::size_t s = 1;\n        while (s < n / s) ++s;\n        return\
    \ s;\n    }\n    void check(std::size_t l, std::size_t r) const {\n        if\
    \ (l > r || r > n_) throw std::out_of_range(\"RangeAddValueOrder range\");\n \
    \   }\n\n    // All actual updates were checked; the translated sorted keys keep\
    \ their order\n    // even when the cumulative (unsigned) block shift wraps around.\n\
    \    template<bool Inclusive>\n    static std::size_t bound(const Block& b, U\
    \ value) {\n        std::size_t lo = 0, hi = b.sorted.size();\n        while (lo\
    \ < hi) {\n            const auto m = lo + (hi - lo) / 2;\n            const U\
    \ x = b.sorted[m] + b.shift;\n            if (x < value || (Inclusive && x ==\
    \ value)) lo = m + 1;\n            else hi = m;\n        }\n        return lo;\n\
    \    }\n\n    template<bool Inclusive>\n    std::size_t count(std::size_t l, std::size_t\
    \ r, U value) const {\n        std::size_t answer = 0;\n        while (l < r)\
    \ {\n            const auto& b = blocks_[l / width_];\n            const auto\
    \ at = l % width_;\n            const auto len = std::min(r - l, b.keys.size()\
    \ - at);\n            if (at == 0 && len == b.keys.size()) answer += bound<Inclusive>(b,\
    \ value);\n            else for (std::size_t j = at; j < at + len; ++j) {\n  \
    \              const U x = b.keys[j] + b.shift;\n                answer += x <\
    \ value || (Inclusive && x == value);\n            }\n            l += len;\n\
    \        }\n        return answer;\n    }\n\npublic:\n    explicit RangeAddValueOrder(const\
    \ std::vector<I>& values, std::size_t block_size = 0)\n        : n_(values.size()),\
    \ width_(block_size ? block_size : default_width(n_)) {\n        for (std::size_t\
    \ l = 0; l < n_;) {\n            const auto len = std::min(n_ - l, width_);\n\
    \            auto& b = blocks_.emplace_back();\n            b.keys.reserve(len);\n\
    \            b.sorted.resize(len);\n            for (std::size_t j = 0; j < len;\
    \ ++j) b.keys.push_back(encode(values[l + j]));\n            b.sort_keys();\n\
    \            l += len;\n        }\n    }\n    std::size_t size() const { return\
    \ n_; }\n    I get(std::size_t i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    RangeAddValueOrder index\");\n        const auto& b = blocks_[i / width_];\n \
    \       return decode(b.keys[i % width_] + b.shift);\n    }\n\n    // If even\
    \ one value would overflow int64_t, leave the whole array unchanged.\n    void\
    \ add(std::size_t l, std::size_t r, I delta) {\n        check(l, r);\n       \
    \ if (delta == 0) return;\n        const U shift = static_cast<U>(delta);\n  \
    \      const auto fits = [delta, shift](U x) {\n            return delta > 0 ?\
    \ x <= umax - shift : x >= U{0} - shift;\n        };\n        for (auto i = l;\
    \ i < r;) {\n            const auto& b = blocks_[i / width_];\n            const\
    \ auto at = i % width_, len = std::min(r - i, b.keys.size() - at);\n         \
    \   if (at == 0 && len == b.keys.size()) {\n                if (!fits((delta >\
    \ 0 ? b.sorted.back() : b.sorted.front()) + b.shift))\n                    throw\
    \ std::overflow_error(\"RangeAddValueOrder overflow\");\n            } else {\n\
    \                for (std::size_t j = at; j < at + len; ++j)\n               \
    \     if (!fits(b.keys[j] + b.shift))\n                        throw std::overflow_error(\"\
    RangeAddValueOrder overflow\");\n            }\n            i += len;\n      \
    \  }\n        while (l < r) {\n            auto& b = blocks_[l / width_];\n  \
    \          const auto at = l % width_, len = std::min(r - l, b.keys.size() - at);\n\
    \            if (at == 0 && len == b.keys.size()) b.shift += shift;\n        \
    \    else {\n                b.push();\n                for (std::size_t j = at;\
    \ j < at + len; ++j) b.keys[j] += shift;\n                b.sort_keys();\n   \
    \         }\n            l += len;\n        }\n    }\n\n    std::size_t count_less(std::size_t\
    \ l, std::size_t r, I value) const {\n        check(l, r);\n        return count<false>(l,\
    \ r, encode(value));\n    }\n\n    std::size_t count_band(std::size_t l, std::size_t\
    \ r, I low, I high) const {\n        check(l, r);\n        if (low > high) return\
    \ 0;\n        return count<true>(l, r, encode(high)) - count<false>(l, r, encode(low));\n\
    \    }\n\n    std::optional<I> kth(std::size_t l, std::size_t r, std::size_t k)\
    \ const {\n        check(l, r);\n        if (k >= r - l) return std::nullopt;\n\
    \        U low = 0, high = umax;\n        while (low < high) {\n            const\
    \ U m = low + (high - low) / 2;\n            if (count<true>(l, r, m) > k) high\
    \ = m;\n            else low = m + 1;\n        }\n        return decode(low);\n\
    \    }\n\n    std::optional<std::size_t> first_in_band(std::size_t l, std::size_t\
    \ r, I low, I high) const {\n        check(l, r);\n        if (low > high) return\
    \ std::nullopt;\n        const U lo = encode(low), hi = encode(high);\n      \
    \  while (l < r) {\n            const auto& b = blocks_[l / width_];\n       \
    \     const auto at = l % width_, len = std::min(r - l, b.keys.size() - at);\n\
    \            if (at != 0 || len != b.keys.size() || bound<false>(b, lo) != bound<true>(b,\
    \ hi))\n                for (std::size_t j = at; j < at + len; ++j) {\n      \
    \              const U x = b.keys[j] + b.shift;\n                    if (lo <=\
    \ x && x <= hi) return l + (j - at);\n                }\n            l += len;\n\
    \        }\n        return std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/RangeAddValueOrder.hpp
  requiredBy:
  - tests/daily_range_add_value_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/RangeAddValueOrder.hpp
layout: document
title: "\u533A\u9593\u52A0\u7B97\u3064\u304D\u306E\u5024\u57DF\u500B\u6570\u30FB\u9806\
  \u4F4D"
---

符号付き整数列と、区間に同じ値を加える操作が与えられる。
任意の添字区間について、指定値域に入る要素の個数、昇順の第 $k$ 値、
指定値域に入る最小の添字を求める。

値の重複はその個数だけ数える。操作は事前に登録しなくてよい。
例えば、元の列の一点が変化すると、累積和列では接尾区間への加算になる。
累積和の値を探すことで、負の要素があっても条件を満たす分割位置を照会できる。

## API

- `RangeAddValueOrder(values,block_size=0)`： `std::vector<std::int64_t>` から構築する。
  `block_size=0` は自動。元の配列は内部にコピーされ、構築後の元配列の変更は結果に影響しない。
- `add(l,r,d)`：添字区間 $[l,r)$ の各要素に $d$ を加える。
  一要素でも `int64_t` を超える場合は `overflow_error` を送出し、配列を全く変更しない。
- `count_less(l,r,x)`： $[l,r)$ 内の、 $x$ 未満の要素の個数。
- `count_band(l,r,lo,hi)`： $[l,r)$ 内の、値域 $[\mathrm{lo},\mathrm{hi}]$ に入る要素の個数。
- `kth(l,r,k)`： $[l,r)$ 内の値を重複込みで昇順に並べた、 $0$ 始まり第 $k$ 値。範囲外なら `nullopt`。
- `first_in_band(l,r,lo,hi)`： $[l,r)$ 内の値域に入る最小の添字。なければ `nullopt`。
- `get(i)`、 `size()`：第 $i$ 要素および配列長。

上下逆の値域、空の添字区間に含まれる要素はない。逆順・範囲外の添字区間や点は `std::out_of_range`。値域が逆・加算量が $0$ でも、添字区間は先に検査する。
添字区間は半開、値域は閉区間。 `INT64_MIN` と `INT64_MAX` を端に指定できる。

## 計算量

構築時のブロック幅を $S$、ブロック数を $M=\lceil N/S\rceil$ とする。実際の幅より短い末尾ブロックも、その全体を照会・更新すれば一つの完全なブロックとして扱う。既定では $S$ は $\sqrt{N}$ 程度。

- 構築 $O(N\log(S+1))$、領域 $O(N)$。
- 加算 $O(M+S\log(S+1))$。
- 個数・最初の添字 $O(M\log(S+1)+S)$。
- 第 $k$ 値は、個数照会を最大64回行う。単に加算・集計だけなら Fenwick 木や遅延セグメント木を使う方が適している。
- 一点参照 $O(1)$。

ブロック全体の加算では並び順が変わらないため、差分だけを記録する。
一部だけ変わるブロックは、差分を反映してから並べ直す。加算の可否は全対象ブロックで先に検査する。空区間、または加算量 $0$ の更新は定数時間。
