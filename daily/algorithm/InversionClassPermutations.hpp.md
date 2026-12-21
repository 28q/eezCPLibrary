---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_inversion_class_permutations.cpp
    title: tests/daily_inversion_class_permutations.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/InversionClassPermutations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InversionClassPermutations.hpp
  bundledCode: "#line 2 \"daily/algorithm/InversionClassPermutations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/InversionClassPermutations.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass InversionClassPermutations {\npublic:\n    using Rank = std::uint64_t;\n\
    \nprivate:\n    struct Wide { Rank hi = 0, lo = 0; };\n    static Wide add(Wide\
    \ a, Wide b) {\n        const auto lo = a.lo+b.lo;\n        return {a.hi+b.hi+(lo<a.lo),lo};\n\
    \    }\n    static Wide subtract(Wide a, Wide b) {\n        return {a.hi-b.hi-(a.lo<b.lo),a.lo-b.lo};\n\
    \    }\n    static Wide cap(Wide a) { return a.hi ? Wide{1,0} : a; }\n    std::size_t\
    \ n_, target_ = 0;\n    bool mirror_ = false;\n    std::vector<std::vector<Wide>>\
    \ prefix_;\n\n    static Rank max_inversions(std::size_t n) {\n        return\
    \ n ? Rank(n)*(n-1)/2 : 0;\n    }\n    // Count t-inversion orders on m+1 values\
    \ whose first Lehmer digit is in [l,r).\n    Wide digits(std::size_t m, std::size_t\
    \ t, std::size_t l, std::size_t r) const {\n        if (l >= r || l > t) return\
    \ {};\n        const auto& pref = prefix_[m];\n        const auto low = t >= r\
    \ ? t-r+1 : 0;\n        const auto high = std::min(t-l+1,pref.size()-1);\n   \
    \     return low < high ? subtract(pref[high],pref[low]) : Wide{};\n    }\n  \
    \  Wide first_digits(std::size_t m, std::size_t t, std::size_t k) const {\n  \
    \      return mirror_ ? digits(m,t,m+1-k,m+1) : digits(m,t,0,k);\n    }\n    class\
    \ Available {\n        std::vector<std::size_t> bit_;\n        static std::size_t\
    \ lowbit(std::size_t x) { return x&(0-x); }\n    public:\n        explicit Available(std::size_t\
    \ n) : bit_(n+1) {\n            for (std::size_t i = 1; i <= n; ++i) bit_[i] =\
    \ lowbit(i);\n        }\n        std::size_t less(std::size_t x) const {\n   \
    \         std::size_t v = 0;\n            for (; x; x -= lowbit(x)) v += bit_[x];\n\
    \            return v;\n        }\n        void erase(std::size_t x) {\n     \
    \       for (auto i = x+1; i < bit_.size();) {\n                --bit_[i];\n \
    \               const auto step = lowbit(i);\n                if (step >= bit_.size()-i)\
    \ break;\n                i += step;\n            }\n        }\n        std::size_t\
    \ kth(std::size_t k) const {\n            std::size_t x = 0;\n            for\
    \ (auto d = std::bit_floor(bit_.size()-1); d; d /= 2) {\n                if (d\
    \ >= bit_.size()-x) continue;\n                const auto y = x+d;\n         \
    \       if (bit_[y] <= k) { x = y; k -= bit_[y]; }\n            }\n          \
    \  return x;\n        }\n    };\n\npublic:\n    explicit InversionClassPermutations(std::size_t\
    \ n, Rank inversions) : n_(n) {\n        if (n > std::numeric_limits<std::uint32_t>::max()\
    \ ||\n            n == std::numeric_limits<std::size_t>::max())\n            throw\
    \ std::length_error(\"inversion-class permutation size\");\n        const auto\
    \ total = max_inversions(n);\n        if (inversions > total) throw std::invalid_argument(\"\
    inversion count out of range\");\n        mirror_ = inversions > total-inversions;\n\
    \        const auto target = mirror_ ? total-inversions : inversions;\n      \
    \  if (target > std::numeric_limits<std::size_t>::max()-2)\n            throw\
    \ std::length_error(\"inversion-class degree\");\n        target_ = static_cast<std::size_t>(target);\n\
    \        prefix_.reserve(n+1);\n        prefix_.push_back({Wide{},Wide{0,1}});\n\
    \        for (std::size_t m = 1; m <= n; ++m) {\n            const auto degree\
    \ = static_cast<std::size_t>(std::min(Rank(target_),max_inversions(m)));\n   \
    \         std::vector<Wide> prefix(degree+2);\n            for (std::size_t t\
    \ = 0; t <= degree; ++t)\n                prefix[t+1] = add(prefix[t],cap(digits(m-1,t,0,m)));\n\
    \            prefix_.push_back(std::move(prefix));\n        }\n    }\n\n    std::size_t\
    \ size() const { return n_; }\n    // nullopt means at least 2^64 permutations,\
    \ not zero.\n    std::optional<Rank> count() const {\n        const auto& p =\
    \ prefix_.back();\n        const auto n = subtract(p[target_+1],p[target_]);\n\
    \        if (n.hi) return std::nullopt;\n        return n.lo;\n    }\n\n    std::optional<std::vector<std::size_t>>\
    \ kth(Rank k) const {\n        if (const auto c = count(); c && k >= *c) return\
    \ std::nullopt;\n        Available available(n_);\n        std::vector<std::size_t>\
    \ a;\n        a.reserve(n_);\n        auto remaining = target_;\n        for (auto\
    \ len = n_; len; --len) {\n            std::size_t lo = 1, hi = len;\n       \
    \     while (lo < hi) {\n                const auto mid = std::midpoint(lo,hi);\n\
    \                const auto f = first_digits(len-1,remaining,mid);\n         \
    \       if (f.hi || f.lo > k) hi = mid;\n                else lo = mid+1;\n  \
    \          }\n            k -= first_digits(len-1,remaining,lo-1).lo;\n      \
    \      const auto d = mirror_ ? len-lo : lo-1;\n            const auto v = available.kth(d);\n\
    \            available.erase(v);\n            a.push_back(mirror_ ? n_-1-v : v);\n\
    \            remaining -= d;\n        }\n        return a;\n    }\n\n    // Invalid\
    \ permutations (including wrong inversion class) throw.\n    // A valid permutation\
    \ whose lexicographic rank is at least 2^64 returns nullopt.\n    std::optional<Rank>\
    \ rank(std::span<const std::size_t> p) const {\n        if (p.size() != n_) throw\
    \ std::invalid_argument(\"permutation length\");\n        Available available(n_);\n\
    \        Wide ans;\n        auto remaining = target_, len = n_;\n        for (auto\
    \ x : p) {\n            if (x >= n_) throw std::invalid_argument(\"permutation\
    \ value\");\n            const auto v = mirror_ ? n_-1-x : x, d = available.less(v);\n\
    \            if (available.less(v+1) == d) throw std::invalid_argument(\"repeated\
    \ permutation value\");\n            if (d > remaining || remaining-d > max_inversions(len-1))\n\
    \                throw std::invalid_argument(\"wrong inversion class\");\n   \
    \         ans = cap(add(ans,first_digits(len-1,remaining,mirror_ ? len-1-d : d)));\n\
    \            available.erase(v);\n            remaining -= d;\n            --len;\n\
    \        }\n        if (ans.hi) return std::nullopt;\n        return ans.lo;\n\
    \    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InversionClassPermutations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/InversionClassPermutations.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass InversionClassPermutations {\npublic:\n    using Rank = std::uint64_t;\n\
    \nprivate:\n    struct Wide { Rank hi = 0, lo = 0; };\n    static Wide add(Wide\
    \ a, Wide b) {\n        const auto lo = a.lo+b.lo;\n        return {a.hi+b.hi+(lo<a.lo),lo};\n\
    \    }\n    static Wide subtract(Wide a, Wide b) {\n        return {a.hi-b.hi-(a.lo<b.lo),a.lo-b.lo};\n\
    \    }\n    static Wide cap(Wide a) { return a.hi ? Wide{1,0} : a; }\n    std::size_t\
    \ n_, target_ = 0;\n    bool mirror_ = false;\n    std::vector<std::vector<Wide>>\
    \ prefix_;\n\n    static Rank max_inversions(std::size_t n) {\n        return\
    \ n ? Rank(n)*(n-1)/2 : 0;\n    }\n    // Count t-inversion orders on m+1 values\
    \ whose first Lehmer digit is in [l,r).\n    Wide digits(std::size_t m, std::size_t\
    \ t, std::size_t l, std::size_t r) const {\n        if (l >= r || l > t) return\
    \ {};\n        const auto& pref = prefix_[m];\n        const auto low = t >= r\
    \ ? t-r+1 : 0;\n        const auto high = std::min(t-l+1,pref.size()-1);\n   \
    \     return low < high ? subtract(pref[high],pref[low]) : Wide{};\n    }\n  \
    \  Wide first_digits(std::size_t m, std::size_t t, std::size_t k) const {\n  \
    \      return mirror_ ? digits(m,t,m+1-k,m+1) : digits(m,t,0,k);\n    }\n    class\
    \ Available {\n        std::vector<std::size_t> bit_;\n        static std::size_t\
    \ lowbit(std::size_t x) { return x&(0-x); }\n    public:\n        explicit Available(std::size_t\
    \ n) : bit_(n+1) {\n            for (std::size_t i = 1; i <= n; ++i) bit_[i] =\
    \ lowbit(i);\n        }\n        std::size_t less(std::size_t x) const {\n   \
    \         std::size_t v = 0;\n            for (; x; x -= lowbit(x)) v += bit_[x];\n\
    \            return v;\n        }\n        void erase(std::size_t x) {\n     \
    \       for (auto i = x+1; i < bit_.size();) {\n                --bit_[i];\n \
    \               const auto step = lowbit(i);\n                if (step >= bit_.size()-i)\
    \ break;\n                i += step;\n            }\n        }\n        std::size_t\
    \ kth(std::size_t k) const {\n            std::size_t x = 0;\n            for\
    \ (auto d = std::bit_floor(bit_.size()-1); d; d /= 2) {\n                if (d\
    \ >= bit_.size()-x) continue;\n                const auto y = x+d;\n         \
    \       if (bit_[y] <= k) { x = y; k -= bit_[y]; }\n            }\n          \
    \  return x;\n        }\n    };\n\npublic:\n    explicit InversionClassPermutations(std::size_t\
    \ n, Rank inversions) : n_(n) {\n        if (n > std::numeric_limits<std::uint32_t>::max()\
    \ ||\n            n == std::numeric_limits<std::size_t>::max())\n            throw\
    \ std::length_error(\"inversion-class permutation size\");\n        const auto\
    \ total = max_inversions(n);\n        if (inversions > total) throw std::invalid_argument(\"\
    inversion count out of range\");\n        mirror_ = inversions > total-inversions;\n\
    \        const auto target = mirror_ ? total-inversions : inversions;\n      \
    \  if (target > std::numeric_limits<std::size_t>::max()-2)\n            throw\
    \ std::length_error(\"inversion-class degree\");\n        target_ = static_cast<std::size_t>(target);\n\
    \        prefix_.reserve(n+1);\n        prefix_.push_back({Wide{},Wide{0,1}});\n\
    \        for (std::size_t m = 1; m <= n; ++m) {\n            const auto degree\
    \ = static_cast<std::size_t>(std::min(Rank(target_),max_inversions(m)));\n   \
    \         std::vector<Wide> prefix(degree+2);\n            for (std::size_t t\
    \ = 0; t <= degree; ++t)\n                prefix[t+1] = add(prefix[t],cap(digits(m-1,t,0,m)));\n\
    \            prefix_.push_back(std::move(prefix));\n        }\n    }\n\n    std::size_t\
    \ size() const { return n_; }\n    // nullopt means at least 2^64 permutations,\
    \ not zero.\n    std::optional<Rank> count() const {\n        const auto& p =\
    \ prefix_.back();\n        const auto n = subtract(p[target_+1],p[target_]);\n\
    \        if (n.hi) return std::nullopt;\n        return n.lo;\n    }\n\n    std::optional<std::vector<std::size_t>>\
    \ kth(Rank k) const {\n        if (const auto c = count(); c && k >= *c) return\
    \ std::nullopt;\n        Available available(n_);\n        std::vector<std::size_t>\
    \ a;\n        a.reserve(n_);\n        auto remaining = target_;\n        for (auto\
    \ len = n_; len; --len) {\n            std::size_t lo = 1, hi = len;\n       \
    \     while (lo < hi) {\n                const auto mid = std::midpoint(lo,hi);\n\
    \                const auto f = first_digits(len-1,remaining,mid);\n         \
    \       if (f.hi || f.lo > k) hi = mid;\n                else lo = mid+1;\n  \
    \          }\n            k -= first_digits(len-1,remaining,lo-1).lo;\n      \
    \      const auto d = mirror_ ? len-lo : lo-1;\n            const auto v = available.kth(d);\n\
    \            available.erase(v);\n            a.push_back(mirror_ ? n_-1-v : v);\n\
    \            remaining -= d;\n        }\n        return a;\n    }\n\n    // Invalid\
    \ permutations (including wrong inversion class) throw.\n    // A valid permutation\
    \ whose lexicographic rank is at least 2^64 returns nullopt.\n    std::optional<Rank>\
    \ rank(std::span<const std::size_t> p) const {\n        if (p.size() != n_) throw\
    \ std::invalid_argument(\"permutation length\");\n        Available available(n_);\n\
    \        Wide ans;\n        auto remaining = target_, len = n_;\n        for (auto\
    \ x : p) {\n            if (x >= n_) throw std::invalid_argument(\"permutation\
    \ value\");\n            const auto v = mirror_ ? n_-1-x : x, d = available.less(v);\n\
    \            if (available.less(v+1) == d) throw std::invalid_argument(\"repeated\
    \ permutation value\");\n            if (d > remaining || remaining-d > max_inversions(len-1))\n\
    \                throw std::invalid_argument(\"wrong inversion class\");\n   \
    \         ans = cap(add(ans,first_digits(len-1,remaining,mirror_ ? len-1-d : d)));\n\
    \            available.erase(v);\n            remaining -= d;\n            --len;\n\
    \        }\n        if (ans.hi) return std::nullopt;\n        return ans.lo;\n\
    \    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/InversionClassPermutations.hpp
  requiredBy:
  - tests/daily_inversion_class_permutations.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/InversionClassPermutations.hpp
layout: document
title: "\u8EE2\u5012\u6570\u3092\u56FA\u5B9A\u3057\u305F\u9806\u5217\u306E\u500B\u6570\
  \u30FB\u8F9E\u66F8\u9806\u9806\u4F4D"
---

長さ $N$ と転倒数 $K$ が与えられる。
整数 $0,1,\dots,N-1$ の順列のうち、転倒数がちょうど $K$ になるものを考える。

この順列の個数、辞書順の第 $k$ 順列、または与えられた順列の辞書順順位を求める。

## API

- `InversionClassPermutations(n,inversions)`：対象の順列長・転倒数を指定する。
- `size()`：順列の長さ。
- `count()`：順列の個数。 $2^{64}$ 以上なら `nullopt`。
- `kth(k)`： $0$ 始まりの辞書順第 $k$ 順列。該当順位がなければ `nullopt`。総数が $2^{64}$ 以上でも、すべての `uint64_t` 順位を利用できる。
- `rank(p)`：順列の $0$ 始まりの辞書順順位。順位が $2^{64}$ 以上なら `nullopt`。

$0\le K\le N(N-1)/2$、 $N\le 2^{32}-1$。実用上は DP 表がメモリに収まること。
転倒数 $K$ が範囲外なら `std::invalid_argument`。不正な値・重複・長さや転倒数の不一致も `rank` で同じ例外になります。正しい順列の順位が表現範囲外の場合だけ `nullopt`。
$N=0$ では、空順列がちょうど一つ存在する。

## 計算量

$S=\min(K,N(N-1)/2-K)$、
$M=\sum_{m=0}^N(1+\min(S,m(m-1)/2))$ とする。
構築・領域は $O(M)$、総数の取得は $O(1)$。
順位と復元は各 $O(N\log N)$。 $N\le1$ の場合は定数時間。

## 仕組み

残り $m$ 個の値のうち、現在の先頭に小さい方から $d$ 番目の値を選ぶと、後ろとの転倒対が $d$ 個増える。
残りの転倒数ごとの個数を DP し、先頭候補の範囲に対応する個数を累積和で求める。
各転倒数の DP 値は $2^{64}$ で打ち切る一方、累積和はそれらの和を広い整数で保持する。
こうすると累積和の差を取っても、差の対象になる候補の個数が $2^{64}$ 未満なら正確に得られます。

$K$ が最大転倒数に近い場合は、値 $x$ を $N-1-x$ に置き換えた順列で転倒数を減らす。
この変換で辞書順も逆になるため、候補の探索順を反転する。
