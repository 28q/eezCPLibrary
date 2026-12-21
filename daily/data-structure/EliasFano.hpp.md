---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/StaticBitVector.hpp
    title: "\u9759\u7684\u30D3\u30C3\u30C8\u5217\u306E rank / select"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rank_inversion_rectangle.cpp
    title: tests/daily_rank_inversion_rectangle.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/EliasFano.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/EliasFano.hpp
  bundledCode: "#line 2 \"daily/data-structure/EliasFano.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/EliasFano.hpp.html\n\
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
    \ namespace eez::daily\n#line 8 \"daily/data-structure/EliasFano.hpp\"\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#line 12 \"daily/data-structure/EliasFano.hpp\"\
    \n\nnamespace eez::daily {\n\nclass EliasFano {\n    using S = std::size_t;\n\
    \    using U = std::uint64_t;\n    S n_ = 0, width_ = 0;\n    U first_ = 0, last_\
    \ = 0, mask_ = 0;\n    std::vector<U> low_;\n    std::optional<StaticBitVector>\
    \ high_;\n\n    U low(S i) const {\n        if (!width_) return 0;\n        const\
    \ S bit = i * width_, p = bit / 64, shift = bit % 64;\n        U x = low_[p] >>\
    \ shift;\n        if (shift + width_ > 64) x |= low_[p+1] << (64-shift);\n   \
    \     return x & mask_;\n    }\n    S bound(U key,bool upper) const {\n      \
    \  if (!n_ || key < first_) return 0;\n        if (key > last_) return n_;\n \
    \       const U x = key-first_, suffix = x&mask_;\n        const S q = static_cast<S>(x>>width_);\n\
    \        S l = q ? high_->select(q-1,false)-(q-1) : 0;\n        S r = high_->select(q,false)-q;\n\
    \        while(l<r) {\n            const S m = l+(r-l)/2;\n            if (upper\
    \ ? low(m)<=suffix : low(m)<suffix) l=m+1;\n            else r=m;\n        }\n\
    \        return l;\n    }\n\npublic:\n    explicit EliasFano(const std::vector<U>&\
    \ values) : n_(values.size()) {\n        if (values.empty()) return;\n       \
    \ if (!std::is_sorted(values.begin(),values.end()))\n            throw std::invalid_argument(\"\
    EliasFano requires sorted input\");\n        first_=values.front(); last_=values.back();\n\
    \        const U ratio=(last_-first_)/n_;\n        if (ratio) width_=std::bit_width(ratio)-1;\n\
    \        mask_=(U(1)<<width_)-1;\n        const U largest=(last_-first_)>>width_;\n\
    \        if (largest >= std::numeric_limits<S>::max()-n_)\n            throw std::length_error(\"\
    EliasFano high bits\");\n        std::vector<bool> h(n_+static_cast<S>(largest)+1);\n\
    \        if (width_ && n_>std::numeric_limits<S>::max()/width_)\n            throw\
    \ std::length_error(\"EliasFano low bits\");\n        const S count=n_*width_;\n\
    \        low_.resize(count/64+(count%64!=0));\n        for (S i=0;i<n_;++i) {\n\
    \            const U x=values[i]-first_;\n            h[static_cast<S>(x>>width_)+i]=true;\n\
    \            if (width_) {\n                const S bit=i*width_, p=bit/64, shift=bit%64;\n\
    \                low_[p]|=(x&mask_)<<shift;\n                if (shift+width_>64)\
    \ low_[p+1]|=(x&mask_)>>(64-shift);\n            }\n        }\n        high_.emplace(h);\n\
    \    }\n    S size() const { return n_; }\n    U at(S i) const {\n        if(i>=n_)throw\
    \ std::out_of_range(\"EliasFano index\");\n        const U high=static_cast<U>(high_->select(i)-i);\n\
    \        return first_+((high<<width_)|low(i));\n    }\n    S lower_bound(U key)\
    \ const { return bound(key,false); }\n    S upper_bound(U key) const { return\
    \ bound(key,true); }\n    S count(U key) const { return upper_bound(key)-lower_bound(key);\
    \ }\n    std::optional<U> predecessor(U key) const {\n        const auto i=upper_bound(key);return\
    \ i ? std::optional<U>{at(i-1)} : std::nullopt;\n    }\n    std::optional<U> successor(U\
    \ key) const {\n        const auto i=lower_bound(key);return i<n_ ? std::optional<U>{at(i)}\
    \ : std::nullopt;\n    }\n    S packed_low_bits() const { return n_*width_; }\n\
    \    S unary_high_bits() const { return high_ ? high_->size() : 0; }\n};\n\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/EliasFano.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/EliasFano.hpp.html\n\
    #include \"StaticBitVector.hpp\"\n#include <algorithm>\n#include <bit>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nclass EliasFano\
    \ {\n    using S = std::size_t;\n    using U = std::uint64_t;\n    S n_ = 0, width_\
    \ = 0;\n    U first_ = 0, last_ = 0, mask_ = 0;\n    std::vector<U> low_;\n  \
    \  std::optional<StaticBitVector> high_;\n\n    U low(S i) const {\n        if\
    \ (!width_) return 0;\n        const S bit = i * width_, p = bit / 64, shift =\
    \ bit % 64;\n        U x = low_[p] >> shift;\n        if (shift + width_ > 64)\
    \ x |= low_[p+1] << (64-shift);\n        return x & mask_;\n    }\n    S bound(U\
    \ key,bool upper) const {\n        if (!n_ || key < first_) return 0;\n      \
    \  if (key > last_) return n_;\n        const U x = key-first_, suffix = x&mask_;\n\
    \        const S q = static_cast<S>(x>>width_);\n        S l = q ? high_->select(q-1,false)-(q-1)\
    \ : 0;\n        S r = high_->select(q,false)-q;\n        while(l<r) {\n      \
    \      const S m = l+(r-l)/2;\n            if (upper ? low(m)<=suffix : low(m)<suffix)\
    \ l=m+1;\n            else r=m;\n        }\n        return l;\n    }\n\npublic:\n\
    \    explicit EliasFano(const std::vector<U>& values) : n_(values.size()) {\n\
    \        if (values.empty()) return;\n        if (!std::is_sorted(values.begin(),values.end()))\n\
    \            throw std::invalid_argument(\"EliasFano requires sorted input\");\n\
    \        first_=values.front(); last_=values.back();\n        const U ratio=(last_-first_)/n_;\n\
    \        if (ratio) width_=std::bit_width(ratio)-1;\n        mask_=(U(1)<<width_)-1;\n\
    \        const U largest=(last_-first_)>>width_;\n        if (largest >= std::numeric_limits<S>::max()-n_)\n\
    \            throw std::length_error(\"EliasFano high bits\");\n        std::vector<bool>\
    \ h(n_+static_cast<S>(largest)+1);\n        if (width_ && n_>std::numeric_limits<S>::max()/width_)\n\
    \            throw std::length_error(\"EliasFano low bits\");\n        const S\
    \ count=n_*width_;\n        low_.resize(count/64+(count%64!=0));\n        for\
    \ (S i=0;i<n_;++i) {\n            const U x=values[i]-first_;\n            h[static_cast<S>(x>>width_)+i]=true;\n\
    \            if (width_) {\n                const S bit=i*width_, p=bit/64, shift=bit%64;\n\
    \                low_[p]|=(x&mask_)<<shift;\n                if (shift+width_>64)\
    \ low_[p+1]|=(x&mask_)>>(64-shift);\n            }\n        }\n        high_.emplace(h);\n\
    \    }\n    S size() const { return n_; }\n    U at(S i) const {\n        if(i>=n_)throw\
    \ std::out_of_range(\"EliasFano index\");\n        const U high=static_cast<U>(high_->select(i)-i);\n\
    \        return first_+((high<<width_)|low(i));\n    }\n    S lower_bound(U key)\
    \ const { return bound(key,false); }\n    S upper_bound(U key) const { return\
    \ bound(key,true); }\n    S count(U key) const { return upper_bound(key)-lower_bound(key);\
    \ }\n    std::optional<U> predecessor(U key) const {\n        const auto i=upper_bound(key);return\
    \ i ? std::optional<U>{at(i-1)} : std::nullopt;\n    }\n    std::optional<U> successor(U\
    \ key) const {\n        const auto i=lower_bound(key);return i<n_ ? std::optional<U>{at(i)}\
    \ : std::nullopt;\n    }\n    S packed_low_bits() const { return n_*width_; }\n\
    \    S unary_high_bits() const { return high_ ? high_->size() : 0; }\n};\n\n}\
    \ // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/StaticBitVector.hpp
  isVerificationFile: false
  path: daily/data-structure/EliasFano.hpp
  requiredBy:
  - tests/daily_rank_inversion_rectangle.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/EliasFano.hpp
layout: document
title: "Elias\u2013Fano \u306B\u3088\u308B\u5358\u8ABF\u6574\u6570\u5217\u306E\u5727\
  \u7E2E\u3068\u63A2\u7D22"
---

非減少な符号なし64ビット整数列に対し、値を圧縮して保持し、指定位置の値・下限・上限・前後の値を求める。

## API

- `EliasFano(values)`：非減少な `uint64_t` 列を構築する。符号なし64ビットの全域・空列・重複に対応。非減少でない入力は `std::invalid_argument`。入力はコピーせず圧縮表現へ変換するので、構築後に元の列の保持は不要。`size()` は要素数。
- `at(i)`：0 始まりの添字の値。範囲外は `std::out_of_range`。`lower_bound(x)` / `upper_bound(x)`：$x$ 以上の最初の位置 / $x$ より大きい最初の位置。該当しなければ `size()`。
- `count(x)`：$x$ と同じ値の個数。`predecessor(x)` / `successor(x)`：それぞれ $x$ 以下の最大／$x$ 以上の最小。なければ `nullopt`。
- `packed_low_bits()` / `unary_high_bits()`：ディレクトリ・ワードへの丸めを除く論理ビット数の内訳。実メモリ量とは異なる。空列では両方 0。

## 計算量

要素数 $N>0$、値幅 $U=\max A-\min A$。構築 $O(N)$、取得・照会 $O(\log N)$（$N=1$ では定数時間）。取得は上位ビット列の `select` を1回使う。値による境界探索は上位バケットを `select` で特定し、そのバケット内の下位ビットだけを二分探索する。`select` 自体も64ビットワードの累積個数を二分探索するので、値の取得は最悪定数時間ではない。空列や列全体の値域外の境界探索は定数時間。
非空列では、下位のビット幅を $\ell=\lfloor \log_2\max(1,\lfloor U/N\rfloor)\rfloor$ として、論理長は下位が $N\ell$ ビット、上位が $N+\lfloor U/2^\ell\rfloor+1$ ビット。ビット列とディレクトリの合計は $O(N\log(2+U/N))$ ビット（固定64ビット環境）。
