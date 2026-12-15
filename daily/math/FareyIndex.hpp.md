---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: verify/custom/farey_index.cpp
    title: verify/custom/farey_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://github.com/28q/eezCPLibrary
  bundledCode: "#line 2 \"daily/math/FareyIndex.hpp\"\n// eez CP Library: https://github.com/28q/eezCPLibrary\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass FareyIndex {\npublic:\n    using U = std::uint64_t;\n    using Wide\
    \ = __uint128_t;\n    struct Fraction {\n        U numerator, denominator;\n \
    \       friend bool operator==(Fraction, Fraction) = default;\n    };\n\nprivate:\n\
    \    using I = __int128_t;\n    U n_, size_ = 0;\n    std::vector<std::int32_t>\
    \ mu_;\n\n    // Sum floor((a*i+b)/m) for i in [0,n). Only n is initially bounded\
    \ by the index.\n    static Wide floor_sum(U n, U m, U a, U b) {\n        Wide\
    \ sum = 0;\n        for (;;) {\n            if (a >= m) { sum += Wide(n) * (n\
    \ - 1) / 2 * (a / m); a %= m; }\n            if (b >= m) { sum += Wide(n) * (b\
    \ / m); b %= m; }\n            const Wide top = Wide(a) * n + b;\n           \
    \ if (top < m) return sum;\n            n = static_cast<U>(top / m);\n       \
    \     b = static_cast<U>(top % m);\n            std::swap(a, m);\n        }\n\
    \    }\n\n    U rank_sum(U p, U q) const {\n        I sum = 1; // 0/1.\n     \
    \   for (U l = 1, r; l <= n_; l = r + 1) {\n            const U blocks = n_ /\
    \ l;\n            r = n_ / blocks;\n            const I weight = I(mu_[r]) - mu_[l\
    \ - 1];\n            if (weight) sum += weight * I(floor_sum(blocks, q, p, p));\n\
    \        }\n        return static_cast<U>(sum);\n    }\n\npublic:\n    explicit\
    \ FareyIndex(U n, std::size_t max_denominator = 4'000'000) : n_(n) {\n       \
    \ if (!n) throw std::invalid_argument(\"Farey denominator bound must be positive\"\
    );\n        if (n > max_denominator || n > static_cast<U>(std::numeric_limits<std::int32_t>::max())\
    \ ||\n            n >= mu_.max_size())\n            throw std::length_error(\"\
    Farey sieve budget exceeded\");\n        mu_.resize(n + 1);\n        mu_[1] =\
    \ 1;\n        std::vector<bool> composite(n + 1);\n        std::vector<std::uint32_t>\
    \ primes;\n        for (U i = 2; i <= n; ++i) {\n            if (!composite[i])\
    \ { primes.push_back(static_cast<std::uint32_t>(i)); mu_[i] = -1; }\n        \
    \    for (U p : primes) {\n                if (p * i > n) break;\n           \
    \     composite[p * i] = true;\n                if (i % p == 0) break;\n     \
    \           mu_[p * i] = -mu_[i];\n            }\n        }\n        for (U i\
    \ = 1; i <= n; ++i) mu_[i] += mu_[i - 1];\n        size_ = rank_sum(1, 1);\n \
    \   }\n\n    U size() const { return size_; }\n\n    U count_leq(U p, U q) const\
    \ {\n        if (!q) throw std::invalid_argument(\"Farey rank needs a nonzero\
    \ denominator\");\n        if (!p) return 1;\n        return p >= q ? size_ :\
    \ rank_sum(p, q);\n    }\n\n    Fraction kth(U k) const {\n        if (k >= size_)\
    \ throw std::out_of_range(\"Farey rank outside sequence\");\n        Fraction\
    \ low{0,1}, high{1,1};\n        if (!k) return low;\n        if (k + 1 == size_)\
    \ return high;\n        for (;;) {\n            const auto move = [](Fraction\
    \ a, Fraction b, U steps) {\n                return Fraction{a.numerator + steps\
    \ * b.numerator, a.denominator + steps * b.denominator};\n            };\n   \
    \         const auto rank = [&](Fraction f) { return count_leq(f.numerator, f.denominator)\
    \ - 1; };\n            if (low.denominator + high.denominator > n_)\n        \
    \        throw std::logic_error(\"no Farey fraction between adjacent bounds\"\
    );\n            const Fraction mid = move(low, high, 1);\n            const U\
    \ at = rank(mid);\n            if (at == k) return mid;\n            const bool\
    \ upward = at < k;\n            auto& base = upward ? low : high;\n          \
    \  const Fraction other = upward ? high : low;\n            const U cap = (n_\
    \ - base.denominator) / other.denominator;\n            const auto same_side =\
    \ [&](U r) { return upward ? r < k : r > k; };\n            U good = 1, stop =\
    \ cap + 1;\n            while (good < cap) {\n                const U j = std::min(cap,\
    \ 2 * good);\n                const Fraction f = move(base, other, j);\n     \
    \           const U r = rank(f);\n                if (r == k) return f;\n    \
    \            if (!same_side(r)) { stop = j; break; }\n                good = j;\n\
    \            }\n            while (stop - good > 1) {\n                const U\
    \ j = good + (stop - good) / 2;\n                const Fraction f = move(base,\
    \ other, j);\n                const U r = rank(f);\n                if (r == k)\
    \ return f;\n                if (same_side(r)) good = j;\n                else\
    \ stop = j;\n            }\n            base = move(base, other, good);\n    \
    \    }\n    }\n\n    Wide primitive_rectangle(U width, U height) const {\n   \
    \     const U limit = std::min(width, height);\n        if (limit > n_) throw\
    \ std::out_of_range(\"primitive rectangle exceeds Farey sieve\");\n        I sum\
    \ = 0;\n        for (U l = 1, r; l <= limit; l = r + 1) {\n            const U\
    \ w = width / l, h = height / l;\n            r = std::min(width / w, height /\
    \ h);\n            sum += (I(mu_[r]) - mu_[l - 1]) * w * h;\n        }\n     \
    \   return static_cast<Wide>(sum);\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once\n// eez CP Library: https://github.com/28q/eezCPLibrary\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nclass FareyIndex {\npublic:\n    using U = std::uint64_t;\n    using Wide =\
    \ __uint128_t;\n    struct Fraction {\n        U numerator, denominator;\n   \
    \     friend bool operator==(Fraction, Fraction) = default;\n    };\n\nprivate:\n\
    \    using I = __int128_t;\n    U n_, size_ = 0;\n    std::vector<std::int32_t>\
    \ mu_;\n\n    // Sum floor((a*i+b)/m) for i in [0,n). Only n is initially bounded\
    \ by the index.\n    static Wide floor_sum(U n, U m, U a, U b) {\n        Wide\
    \ sum = 0;\n        for (;;) {\n            if (a >= m) { sum += Wide(n) * (n\
    \ - 1) / 2 * (a / m); a %= m; }\n            if (b >= m) { sum += Wide(n) * (b\
    \ / m); b %= m; }\n            const Wide top = Wide(a) * n + b;\n           \
    \ if (top < m) return sum;\n            n = static_cast<U>(top / m);\n       \
    \     b = static_cast<U>(top % m);\n            std::swap(a, m);\n        }\n\
    \    }\n\n    U rank_sum(U p, U q) const {\n        I sum = 1; // 0/1.\n     \
    \   for (U l = 1, r; l <= n_; l = r + 1) {\n            const U blocks = n_ /\
    \ l;\n            r = n_ / blocks;\n            const I weight = I(mu_[r]) - mu_[l\
    \ - 1];\n            if (weight) sum += weight * I(floor_sum(blocks, q, p, p));\n\
    \        }\n        return static_cast<U>(sum);\n    }\n\npublic:\n    explicit\
    \ FareyIndex(U n, std::size_t max_denominator = 4'000'000) : n_(n) {\n       \
    \ if (!n) throw std::invalid_argument(\"Farey denominator bound must be positive\"\
    );\n        if (n > max_denominator || n > static_cast<U>(std::numeric_limits<std::int32_t>::max())\
    \ ||\n            n >= mu_.max_size())\n            throw std::length_error(\"\
    Farey sieve budget exceeded\");\n        mu_.resize(n + 1);\n        mu_[1] =\
    \ 1;\n        std::vector<bool> composite(n + 1);\n        std::vector<std::uint32_t>\
    \ primes;\n        for (U i = 2; i <= n; ++i) {\n            if (!composite[i])\
    \ { primes.push_back(static_cast<std::uint32_t>(i)); mu_[i] = -1; }\n        \
    \    for (U p : primes) {\n                if (p * i > n) break;\n           \
    \     composite[p * i] = true;\n                if (i % p == 0) break;\n     \
    \           mu_[p * i] = -mu_[i];\n            }\n        }\n        for (U i\
    \ = 1; i <= n; ++i) mu_[i] += mu_[i - 1];\n        size_ = rank_sum(1, 1);\n \
    \   }\n\n    U size() const { return size_; }\n\n    U count_leq(U p, U q) const\
    \ {\n        if (!q) throw std::invalid_argument(\"Farey rank needs a nonzero\
    \ denominator\");\n        if (!p) return 1;\n        return p >= q ? size_ :\
    \ rank_sum(p, q);\n    }\n\n    Fraction kth(U k) const {\n        if (k >= size_)\
    \ throw std::out_of_range(\"Farey rank outside sequence\");\n        Fraction\
    \ low{0,1}, high{1,1};\n        if (!k) return low;\n        if (k + 1 == size_)\
    \ return high;\n        for (;;) {\n            const auto move = [](Fraction\
    \ a, Fraction b, U steps) {\n                return Fraction{a.numerator + steps\
    \ * b.numerator, a.denominator + steps * b.denominator};\n            };\n   \
    \         const auto rank = [&](Fraction f) { return count_leq(f.numerator, f.denominator)\
    \ - 1; };\n            if (low.denominator + high.denominator > n_)\n        \
    \        throw std::logic_error(\"no Farey fraction between adjacent bounds\"\
    );\n            const Fraction mid = move(low, high, 1);\n            const U\
    \ at = rank(mid);\n            if (at == k) return mid;\n            const bool\
    \ upward = at < k;\n            auto& base = upward ? low : high;\n          \
    \  const Fraction other = upward ? high : low;\n            const U cap = (n_\
    \ - base.denominator) / other.denominator;\n            const auto same_side =\
    \ [&](U r) { return upward ? r < k : r > k; };\n            U good = 1, stop =\
    \ cap + 1;\n            while (good < cap) {\n                const U j = std::min(cap,\
    \ 2 * good);\n                const Fraction f = move(base, other, j);\n     \
    \           const U r = rank(f);\n                if (r == k) return f;\n    \
    \            if (!same_side(r)) { stop = j; break; }\n                good = j;\n\
    \            }\n            while (stop - good > 1) {\n                const U\
    \ j = good + (stop - good) / 2;\n                const Fraction f = move(base,\
    \ other, j);\n                const U r = rank(f);\n                if (r == k)\
    \ return f;\n                if (same_side(r)) good = j;\n                else\
    \ stop = j;\n            }\n            base = move(base, other, good);\n    \
    \    }\n    }\n\n    Wide primitive_rectangle(U width, U height) const {\n   \
    \     const U limit = std::min(width, height);\n        if (limit > n_) throw\
    \ std::out_of_range(\"primitive rectangle exceeds Farey sieve\");\n        I sum\
    \ = 0;\n        for (U l = 1, r; l <= limit; l = r + 1) {\n            const U\
    \ w = width / l, h = height / l;\n            r = std::min(width / w, height /\
    \ h);\n            sum += (I(mu_[r]) - mu_[l - 1]) * w * h;\n        }\n     \
    \   return static_cast<Wide>(sum);\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/FareyIndex.hpp
  requiredBy:
  - verify/custom/farey_index.cpp
  timestamp: '2026-12-16 03:01:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/FareyIndex.hpp
layout: document
title: "Farey \u6570\u5217\u306E\u9806\u4F4D\u30FB\u9078\u629E\u3068\u539F\u59CB\u683C\
  \u5B50\u70B9\u306E\u500B\u6570"
---

分母が N 以下の既約分数を [0,1] 内で昇順に並べた Farey 数列を、分数を列挙せずに照会します。
同じ Möbius 関数の表で、正の整数座標の長方形内にある互いに素な組も数えられます。

## API

`eez::daily::FareyIndex(N, max_denominator=4'000'000)` で構築します。
N は1以上で、予算と符号付き32ビット整数の上限以内である必要があります。
N=0 は `std::invalid_argument`、上限を超える場合は `std::length_error` です。

- `size()`：Farey 数列の長さ。0/1 と 1/1 をともに含みます。
- `count_leq(p,q)`：p/q 以下の要素数。p, q は `uint64_t` で、約分は不要です。
  q=0 は `std::invalid_argument`、p≥q なら全要素を数えます。
- `kth(k)`：0-index の第 k 要素を既約分数 `{numerator, denominator}` で返します。
  k が範囲外なら `std::out_of_range` です。
- `primitive_rectangle(width,height)`：`1<=x<=width, 1<=y<=height` で
  `gcd(x,y)=1` の組を `__uint128_t` で数えます。
  幅か高さが0なら0です。幅・高さの小さい方が N を超える場合は `std::out_of_range` です。

```cpp
#include "daily/math/FareyIndex.hpp"
#include <cassert>

int main() {
    const eez::daily::FareyIndex index(5);
    assert(index.size() == 11);
    assert(index.count_leq(1, 2) == 6);
    const auto f = index.kth(1);
    assert(f.numerator == 1 && f.denominator == 5);
    assert(index.primitive_rectangle(3, 4) == 9);
}
```

## アルゴリズムと計算量

前処理は線形篩で Möbius 関数の累積和を作り、時間・メモリは O(N) です。
順位は Möbius 反転で共通因子を除き、`floor(N/d)` が同じ区間をまとめます。
各区間の床関数の和は Euclid 型の floor sum で厳密に計算します。
順位照会は O(√N·log(q+1)) 時間です。

選択では Stern–Brocot の隣接分数で目標を挟み、指数探索と二分探索で同方向への移動をまとめます。
移動回数の積は連分数の分母以下なので、順位照会の総回数は O(log(N+1))、
時間は O(√N·log²(N+1)) です。
長方形は2つの商を同時にまとめるため、時間は `O(min(N, sqrt(width)+sqrt(height)))` です。
どちらも128ビット整数拡張を使い、浮動小数点は使いません。

検証は自作の正確な既約分数列と gcd の全探索です。
